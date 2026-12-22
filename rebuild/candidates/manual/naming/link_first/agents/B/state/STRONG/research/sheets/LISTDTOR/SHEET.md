# LISTDTOR: ~list or ~_List_base for 006153C0 / 00616840, 00936910 / 00936A20, 006F09D0 / 006F1970
SETTLED (second reading, 2026-12-22). Both symbols are real, at two addresses: the 62-byte body is `std::_List_base<T>::~_List_base`, the 5-byte jump to it is `std::list<T>::~list`. Retail's callers call the body, so they name ~_List_base.
## Why B7's compile does not speak for ~list
- The draft of 005FBD90 (and SR11's recipe) defines FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST. That header device puts the clear + free code into ~list and leaves ~_List_base empty (stlport/fable_containers.h). B7's object shows it: ??1?$_List_base<CThingMarker*> 1 byte, ??1?$list<CThingMarker*> 62 bytes (k33x/g/005fbd90/out). The call can name nothing but ~list. The device's own comment says "bytes only".
- The inline_depth(1) trial used the same device, so its 266 bytes say nothing about ~_List_base either. My earlier proposal of that pragma is withdrawn.
## Proofs
1. Place. In all three groups _List_base's constructor stands directly before the body (006153A0, 009368F0, 006F09B0) and in two groups list's constructor directly before the jump (00616820, 00936A00); before 006F1970 stands another list member, 006F18F0. One object writes a class's constructor and destructor together, base and list apart.
2. The jump and the body are two COMDATs, so they have two names. Only list derives from _List_base with an empty destructor (STLport 4.6 `~list() { }`); a base cannot jump to the class derived from it.
3. All callers in retail: 006153C0 one (005FBD90), 00936910 two (00936C70), 006F09D0 five, plus ~CCreatureInteraction 008631A0, a jump. The three jumps have none. Over the whole exe 80 list bodies have such a jump, 84 jumps in all: only 008631A0, which is another class's destructor, is ever called. If callers named ~list, the calls would go to the jumps.
4. Landed compiles on the default header form, without pragma or budget flag, call ~_List_base and match: 0078FD60, 00795300, 007C36A0 (all to 006F09D0), 0078D250, 008591E0, 009482A0. Settled pairs of the same kind: 0042ABCA / 0042B6D2, 005931F5 / 00593A08, 004AB490 / 004AC050.
## Names
- 006153C0 ??1?$_List_base@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@QAE@XZ (T from its caller's GetAllLeafThings<CThingMarker, ..> 00617860)
- 00936910 ??1?$_List_base@PAVCThingDeadCreature@@V?$allocator@PAVCThingDeadCreature@@@std@@@std@@QAE@XZ (T from 00936C70)
- 006F09D0 is right already. The jumps 00616840, 00936A20, 006F1970 have no landed row; if landed they are ~list.
## Rows to edit (4; drafts/<address>.cpp, NOT compiled)
- 006153C0, 00936910: explicit instantiation in the form of landed 006F09D0 (strong -> pick-any). Tests: take the form of 006F09D0's test.
- 005FBD90: B7's source without FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST. One inline layer more than before, so sweep /d2inlT again (60 to 100, then the default). Wanted: expanded at the normal exit, `call 006153C0` at the early return. It lands after or in place of B_STRONG_33's version, which binds ~list<CThingMarker*>.
- 00936C70: FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE for _DTOR_IN_LIST, local ~list specialisation out. Both retail exits call.
If 005FBD90 does not match on any budget: FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE would call at both exits and is wrong here. Then leave the row's bytes on the old device and tell main; the name of 006153C0 does not depend on it.
## Other landed bodies misnamed by the same rule (others.tsv: every place)
004DB5BB, 0053C9BC, 0090B7D0, 009C6730, 009C67D0, 00A16CB0 are ~_List_base, landed as ~list. A kit of its own: 004DB5BB alone has 8 wrong binders.
## Settled: do not decide again
- 005FD1D0 also defines the stand-in ??1?$list@PAVCThing@@@@; 19 landed rows define ?SortTreeRecursively_00436900@@..., this kit removes one.
- Two full bodies without a jump (004B8940 / 004B96F0) are not decided by this rule.
## Read or inferred
- Read: retail bytes, all call sites, header, B7's object listing. Inferred: that 005FBD90 splits the calls on the default form.

STATUS: READY TO TRY (compile 005FBD90 with the budget sweep, 00936C70, the two homes; then comdat_cmp of the callers' copies)
NOTE from main, 2026-12-22: B_STRONG_33 (in A's landing queue) binds 005fbd90 to 006153c0 as ~list; this kit lands after it and corrects that binding.
NOTE (SR23, 2026-12-22): B_STRONG_33 HAS LANDED (7207becf6f). The row 005fbd90 now has the source this draft was made from; draft and landed file differ only in the intended lines (header comment, FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST). None of the four rows is on A's list.
By the 14:45 rule only the homes must change: 006153c0 can land alone. 005fbd90 and 00936c70 are respells; if the budget sweep fails, leave them and land the homes.
CHECKED AT 5af3fec296
