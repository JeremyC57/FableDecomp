# C_NAVSOUND_1: navigator, steering, sound and micro-thread classes with their whole class tables (7 tables)

Account C kit (second builder machine): the last rows of the list of wrong class tables. 15 rows, 6 changed headers of `engine/`, no new header. Built with `respell_batch.py prep / build` at 51c1225f21, gated at a7156b8ee1.

**On top: what needs reading**

- **0x00A21F50's object called `~CSBCCorridor`, a destructor that no landed row defines and that has no address of its own in Fable.exe.** The call stood in its copy of the deleting destructor 0x00A22330, which is slot 0 of the class table 0x0129CCB0. A link would miss the name. Ego_r.pdb and FableWin.pdb mark this destructor as the compiler's, so the class declares none now, and 0x00A22330 expands it, as in Fable.exe.
- **One home goes from strong to pick-any: the deleting destructor 0x00AAC7D0,** which was a function written by hand; now it comes with the class table 0x0129E674.
- **0x00AAB810, the constructor of `CActiveSoundInfo`, keeps its strong home.** `CSoundEmitterLH::GetActiveSampleInfo` 0x00AAC5E0 expands it; Fable.exe has no call of 0x00AAB810 and no pointer to it. The order of the functions in Fable.exe allows it inside the class and outside it (account A tried 48 forms with the compiler: `COORDINATION_LOG.md`, 27 December, 14:23 UTC), so the place is not proven. Outside the class the home can stay strong, which is why it is written there, at the top of the file of 0x00AAC5E0, behind a switch of `CActiveSoundInfo.h` that only declares it there. VC7.1 expands it from there too, and 0x00AAC5E0 keeps its bytes.
- **Five thin rows (`OPTION_S.tsv`), all new.** Two stand on landed rows that this kit does not change: 0x009937B0 on 0x00991880 and 0x00A19D00 on 0x00A20870. 0x00A22330 stands on 0x00A21F50, 0x00AAB810 and 0x00AAC7D0 on 0x00AAC5E0.
- **Four rows joined after the first build: 0x00AACB10, 0x00AACB50, 0x00AACDA0 and 0x00AACEF0,** STLport's functions for `CActiveSoundInfo`. Gate step 6b found them: their objects had a copy of the deleting destructor 0x00AAC7D0 that differs from its home. The only change of source in each is the class:
  - 0x00AACB10, `__uninitialized_copy`: local class with `virtual ~CActiveSoundInfo()`, now `engine/CActiveSoundInfo.h`.
  - 0x00AACB50, `__uninitialized_fill_n`: local class with `virtual ~CActiveSoundInfo()`, now the header.
  - 0x00AACDA0, `_M_insert_overflow`: local class with `virtual ~CActiveSoundInfo()`, now the header.
  - 0x00AACEF0, `push_back`: local class with `virtual ~CActiveSoundInfo()`, now the header.
- **Two names of the sound module are descriptive or the compiler's own.** 0x00AAB810 is listed as descriptive with its new argument types. 0x00AAC7D0 is slot 0 of the table of `CActiveSoundInfo`, a class in the RTTI of Fable.exe; the compiler has only one name for that function. Looked for in Ego_r.pdb, FableWin.pdb and Ego_d.pdb: none of them has the sound module.
- **0x00AAC5E0 uses `engine/CSoundEmitterLH.h` now.** It had its own copy of the class, with one of the 25 virtual functions.
- **0x009D88D0 has a scaffolding function.** The compiler writes `~MicroThreadDetails` only where something calls it. The function is marked in the source and never runs.

## 1. What changes, and why

**Problem.** These rows had local classes that listed only one of the virtual functions, or invented one. The compiler then writes a class table that is too short or has a wrong function, and a link may take it for the right one. A table counts as right when the names of all its slots fit and no copy that it uses differs from its home; in this kit both hold for all seven.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows whose object had it wrong | Slots |
|---|---|---|---|
| 0x0129A574 | `CASoundManager` | 0x00991910, 0x009937B0 | 54 |
| 0x0129B928 | `MicroThread::MicroThreadInfo` | 0x009D88D0 | 3 |
| 0x0129CC1C | `CSB` | 0x00A19D00, 0x00A22330 | 5 |
| 0x0129CCB0 | `CSBCCorridor` | 0x00A21F50: the names fitted, but its copy of slot 0 differed | 5 |
| 0x0129D4A4 | `CNavigatorBase` | 0x00A47110 | 20 |
| 0x0129DEBC | `CSBAgents` | 0x00A873C0 | 5 |
| 0x0129E674 | `CActiveSoundInfo` | 0x00AAB810 | 1 |

- **Changed headers, each by switches that are off by default:** `CASoundManager.h` (the settings that the constructor copies, with their types), `CSBAgents.h` and `CSBCCorridor.h` (the constructors), `CWall.h` (`CWall` for the second of them too), `MicroThread_MicroThreadInfo.h` (`MicroThreadDetails`), `CActiveSoundInfo.h` (the constructor declared only).
- **Descriptive members.** The names of the settings in `CASoundManager` (`Setting04`, `Setting08`, `Setting0C`, `Scale`, ...) are those of the landed `CSoundManagerInit.h`, from which the constructor copies them; no PDB has them.
- **Names.**
  - 0x00A22330 is `??_GCSBCCorridor@@UAEPAXI@Z` in all three PDBs; it had a made-up class name.
  - 0x00A873C0 is `CSBAgents::CSBAgents(const std::vector<const CSteeringAgent*>&, const CSteeringAgent*)` in all three PDBs; it had `void*` arguments.
  - 0x00AAB810 and 0x00AAC7D0: see the top.
  - No landed row outside the kit uses one of the old names.
- **Rows of resting kits:** 0x00991910 (C_COUNTEDPTR), 0x00AAB810 (C_ENGNAMES_3), 0x00AAC7D0 (C_ENGNAMES_1) and 0x00A873C0 (R4_NAMES) are taken into this kit. C_ENGNAMES_1 has the same name for 0x00AAC7D0.

**Records.** `VT_GONE.tsv`: 0x00A22330 no longer writes the table of the invented class `CSB_Derived_00a22330`; it writes `CSBCCorridor`'s. `CATALOG_EDITS.tsv` also gives 0x00B2E340, a row outside this kit, its real class `CCountedPointer<CGraphicBankStateBlock>` (it had `CCountedPointer_00b2de90`); `ORACLE_EDITS.tsv`, `LABELS.tsv` and `MANIFEST_RELABEL.tsv` say the same; the row's `Leaf` line and FableWin.pdb have the name. No source changes for it. C_GRAPHBANK_1 removed the last false name that a caller had for it.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 14 OK, 1 BETTER.
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 15 objects, 0 names with another letter.
- Copies: every copy in the fifteen objects was read against its home in Fable.exe (`stagecheck.sh`, `pk_all.py`): none differs, used or unused. The objects also have an unused 5-byte copy of `~CActiveSoundInfo`, a jump to `~CBaseClass` that VC7.1 writes by itself; Fable.exe has no such function and nothing refers to it. On the trial objects 48 functions that have a home call what Fable.exe calls.
- Slot 0 of every table in the objects has a home row under its real name (`vtgate2.py` prints no HOME_NAME line). None of the 15 rows is planned for a name change by account A's editors (`edplan.py`: 0 pairs).
- Header readers with the switches off: 339 rows can reach one of the six headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at 51c1225f21: pre-check PASS; step 4: 15 of 15 rows; step 4c: 41 references, 0 BAD; step 4d: 15 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 15 rows, 0 not PASS. Each of the 15 rows has a new test that links the row's own object. The tests that the last four rows had at HEAD tested a model and not the row.
  - The constructors are compared word by word, with memory that is not zero before.
  - 0x00A22330 runs with two walls in the list: the walls and the end node are freed.
  - 0x00A19D00: C++ has no name for a deleting destructor, so the test lets the linker export it.
  - **The first full gate stopped at the tests of 0x00A21F50 and 0x00A22330 (13 of 15).** The bytes of all 15 rows were right. The same two tests had passed in the pre-check a minute before, and passed in some 770 more runs of the same programs. What made them fail in the gate was not found. What is known: they asked `_msize` of blocks that were already freed, which C does not define, and so did the test of 0x009D88D0.
  - These three tests have their own `free` now. It notes the block and leaves the memory alone, and the test asks how often each block was freed. Nothing is asked of a freed block any more. Each of the three programs, linked from the final objects and the final test files, was run 300 times with three busy loops beside it: 0 failures.
  - All 15 tests were run once more with every freed block filled with 0xDD: all pass, so none of them reads freed memory.
  - 14 deliberate errors in 10 rows, each in a copy of a row: all 14 tests failed. For the new `free`: copies of 0x00A21F50 and 0x009D88D0 that leave the blocks, and copies that free them twice; the three tests failed with each. The rows made by the compiler have none.
  - The call of the missing destructor is no behaviour that a test can show: HEAD's object does not link without that name.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.
- 0x00A7AF60 and 0x00B2D330 are left out: their class tables are right, and their only differing copies are unused. Their homes stand before the rows in `link_order.txt` (rows on lines 36554 and 39156), so a link takes the homes.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: navigator, steering, sound and micro-thread classes with their whole class tables (C_NAVSOUND_1)`
- Body: `15 rows of the navigator, steering, sound and micro-thread classes had local classes, and the class tables in their objects were short or had an invented function. They use the shared headers now. One object no longer calls a destructor that no row defines. Three functions get their real names. No row's own function changes a byte.`
