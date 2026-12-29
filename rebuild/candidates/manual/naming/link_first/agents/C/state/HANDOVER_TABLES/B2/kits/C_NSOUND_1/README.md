# C_NSOUND_1: one name each for the lock of the sound library and for its assert hook

Account C kit (second builder machine). 201 changed rows and one row with a changed test only, no changed header, no new row. Built with `respell_batch.py prep / build` at afc43a4078, gated at 44431cb827.

**On top: what needs reading**

- **Only names change, in every row.** All 201 objects were compared with those of HEAD: 201 of 201 differ only in symbol names, 2 of them in nothing at all. Every section, every relocation, every symbol's place and type is equal. No function changes a byte.
- **Tests: 157 rows keep a test that holds only a copy of the function.** Such a test neither links nor includes the source of its row, so it is no evidence for the row, and this README does not call it any. The list is `MODEL_TESTS.tsv`. Of the other rows, 7 have a test that links the object of the row and 37 one that includes its source. The names in the tests are respelled where they stood; all tests compile and pass. C's main session allowed this for this kit because nothing but names changes.
- **0x0143BB14, the lock, is `g_soundSystemLock` everywhere.** It stood under four spellings: `g_lock_0143bb14` (twice, with two types), `g_settingsLock` and `g_AudioProfileSection_0143bb14`. The new name is descriptive and has its line: the functions of `CSoundSystem`, `CSoundPlayer`, `CSoundEventManager` and `PKCDeferredBank` take this lock; the other lock of the library, 0x0143BAFC, is landed as `g_soundLock`. The library has no symbols in the three PDB files. Its type is the landed `PKCCriticalSection`; three rows that had a type of their own take it too.
- **0x0143BB2C, the assert hook, is `g_pfnAssertHook` everywhere,** the spelling of 120 landed sources and of three shared headers (`engine/CString.h`, `libpk/PKCAutoDelete.h`, `libpk/PKCFrallocStatic.h`). This name is descriptive as well and gets its line in this kit; it had none at HEAD. It stood under `g_pfnErrorReport`, `g_pfnLogSink` and `g_pfnLogSink_0143bb2c` too. It takes `const char*`: in 0x00C191B0, 0x00C328B0 and 0x00C35510 the string class of the row holds `char*` now, not `void*`.
- **0x00C29EC0 and 0x00C29F70 declare the lock and do not use it;** the declaration has the one name now.
- **0x0122ADE0,** the function that destroys the lock at exit, is a thin row of the initializer 0x01224B20; its label and its comment name the lock. 0x01224B20 has a `// Leaf:` line with the compiler's name `_$E1` now.
- **One more row comes with its test alone: 0x012115BA,** the unwind row of 0x00C11860. Its source stays; its test defines the lock and includes the source of 0x00C11860, so without the new name it would not link.
- **One call name stays for C_NSOUND_3:** 0x00C120A0 calls `CSoundEvent::IsActive` 0x00C20840 without `const`.
- **Clean portable C++.** Nothing is added: no assembler, no `volatile`, no pragma, no inlining keyword. Flags as at HEAD.
- **Used copies that differ from their home:** 1 at HEAD, 1 now, 0 new: `Remove` of `PKCTRRedblackMap` 0x00C1B7D0 in 0x00C1A370, as at HEAD. A later kit (C_NSOUND_4) edits that row.

## 1. What changes, and why

**Problem.** Two globals of the sound library had several names: the lock had four spellings (two of them one name with two types) and the assert hook had four, so a link would have needed several definitions of one variable.

**Change.** Section "On top".

## 2. Evidence

- **Compared with Fable.exe alone, HEAD left aside** (`logs/retail.tsv`, the 214 built objects): every row's own function has Fable.exe's bytes. In 212 rows every call and every data reference goes where it goes in Fable.exe; in 2 a callee has a name without a known address (section 3).
- Checks before the gate, with the kit applied at afc43a4078: pre-check PASS; step 4: 459 of 459 rows; step 4c: 2,943 references, 0 BAD, 62 calls whose name is not that of the home (`logs/standin_calls.txt`; the kit changes the names of the two globals only, so all 62 are as at HEAD and stay open work); step 4d: 214 rows, 0 differ; step 6b: exit code 0, 0 clashes, 3 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Tests, `logs/kit_tests.log`: 214 rows, 0 not PASS.
- The prepared texts of the order were changed by hand in 6 rows; two more rows were added (0x00C29EC0, 0x00C29F70). In 8 tests the script had respelled only the first of two uses in a line; they are mended.

## 3. Not checked, and open work

- **Two callees have a name that stands for no address yet, as at HEAD.** 0x00C48640 calls `~CDecoderBase_00c48640`; in Fable.exe that call goes to 0x00C48220. 0x00C48860 calls `~CMessage_00c48860`; in Fable.exe that is 0x00C48740, landed as `~SDecoderMessage`. C_NSOUND_2 cures both.
- The 157 tests of `MODEL_TESTS.tsv` do not test their rows.
- The names `g_soundSystemLock` and `g_pfnAssertHook` are not proven.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?Remove@PKCTRRedblackMap@@QAEJPBK@Z` | 0x00C1B7D0 | 1: 0x00C1A370 | 0x00C1A370 |

## Landing
- Queue subject: `land: one name each for the lock of the sound library and for its assert hook (C_NSOUND_1)`
- Body: `The lock at 0143bb14 and the assert hook at 0143bb2c had four spellings each. Every user takes one name now. 201 rows change, names only: all objects are equal to the old ones but for symbol names.`
