# SHOPSTRINGS: the seven file-local shop strings of the trade unit
Nothing was compiled. `extern` alone does NOT work for either row: the tests link the real row object and can never define the strings.

## Homes (one landed dynamic-initializer row per string; its object defines the variable)
| string | variable | initializer row (home) | atexit row |
|---|---|---|---|
| BUY_SUBTITLE | 013b8b64 | 0121a952 | 01228f2f |
| SELL_SUBTITLE | 013b8b68 | 0121a96f | 01228f39 |
| WANTED_SUBTITLE | 013b8b6c | 0121a98c | 01228f43 |
| WEAPONS_SUBTITLE | 013b8b70 | 0121a9a9 | 01228f4d |
| CLOTHES_SUBTITLE | 013b8b74 | 0121a9c6 | 01228f57 |
| ITEMS_SUBTITLE | 013b8b78 | 0121a9e3 | 01228f61 |
| CATEGORY_CHILD_SELL_LIST_STRING | 013b8b94 | 0121aaae | 01228fa7 |
All seven atexit rows exist, but still call their object `g_AutoTinyThunkObject_<addr>` instead of the string.

## Spelling
- `namespace { extern CCharString WEAPONS_SUBTITLE; }`, as the landed 005A04F7. Its object holds an undefined ?WEAPONS_SUBTITLE@?A0x<hash of its own file>@@3VCCharString@@A: equal to the home's name once the hash is blanked.
- Not `static` (a static cannot be declared without a definition), and not a plain global extern (no ?A0x: another name).

## What disappears from an object that no longer defines them
Per string: the initializer and its atexit function (`_$E..`), the .CRT$XCU entry, 4 bytes of data and (unless used elsewhere) the literal. The rows' own functions refer to the strings by relocation either way.

## Why `extern` alone fails
- verify_and_land.behaviour_of links the test object alone, then row object + test object, without /FORCE. Both tests need the row object.
- An undefined ?A0x name carries the hash of the row's file, so no other file can define it: LINK_FAIL. Including the row in the test is no way out: both tests define their own CCharString.
- 92 landed rows use a one-line `namespace { extern ...; }`: none has a test that links the row (all are models). 005B01FE's test says why.
- In the full link the seven strings ARE reachable, through account A's hash alias, once each has one definition.

## Proposal
1. 005A94BD (draft src/005a94bd.cpp, test src/005a94bd_test.cpp): it uses the strings ONLY inside its own copy of ConstructNormalShopList (home 005A04F7, called at 005A996F). Drop that copy, with the helpers only it uses (GetMenuBranchFromDefIndex, operator==) and the seven definitions. No extern is needed. The callee is a public member, so the test can define it: the draft test has a stub that checks both lists, and drops the assertions on the copy's inside.
   Result: BUY, SELL, WANTED and CATEGORY_CHILD_SELL_LIST_STRING have one definition each (9 of the 33 ambiguous names).
   Uncertain: whether OpenInventory keeps its bytes when the callee's body is not visible. ConstructSpecialShopList is already declared only in the same function.
2. 005AC10E: leave it. It uses WEAPONS / CLOTHES / ITEMS in its own retail body, and its linked test (8192 scenarios) needs a definition. The other 24 names keep two candidates (005AC10E and the home) and need A's pick by address.
   Only if the coordinator accepts a model test instead: src/005ac10e.EXTERN_ONLY_TEST_WILL_NOT_LINK.cpp.

## If 005A94BD differs
Keep it as it is; the pick by address settles its 9 names too.

## Tests that link these rows
Only their own two tests. No other row or test includes either file.

## Read or inferred
- Read: both rows, both tests, the seven initializer rows, the harness, the cached symbol lists of both rows and of 005A04F7, retail 005A94BD around the call.
- Inferred: the bytes after the edit, and that the draft test passes.

STATUS: READY TO TRY (005A94BD with its test); 005AC10E DO NOT EDIT
