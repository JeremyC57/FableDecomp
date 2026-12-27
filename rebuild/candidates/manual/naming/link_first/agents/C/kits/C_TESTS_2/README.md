# C_TESTS_2: CInfectedBalverine::Main uses the shared classes, and nine tests link their rows, 10 rows

Account C link-first kit: one script row that waited for the class of its script handle, and the nine tests that C_TESTS_1 left open. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

10 rows: one source file and nine tests. One function takes another name; no called name changes. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_TESTS_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00E02950 | `void CInfectedBalverine::Main(void)` | `void NScript::CQ_TraderEscortScript::CInfectedBalverine::Main(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Why.** 0x00E02950 is right in its own row, but it wrote its classes out by hand, about a thousand lines of placeholder slots. The nine tests came with C_TESTS_1, whose README names them as open: they test a copy of the text. The kit has 10 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0126008C | `CScriptGameResourceObjectBase` | 2 | - | - | 2 | 0 | 0x00E02950 |
| 0x0127094C | `CScriptGameResourceObjectScriptedThingBase` | 30 | 6 | 6 | 30 | 0 | 0x00E02950 |

**Renamed homes.** One home changes its name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00E02950 | `?Main@CInfectedBalverine@@QAEXXZ` | `?Main@CInfectedBalverine@CQ_TraderEscortScript@NScript@@EAEXXZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00E02950 | CCountedPointerWords CEntityScriptBase CHeroLogBook CHeroLogBookEntry CInfectedBalverine CIsThingAlive CPredicateBase CQ_TraderEscortScript CScriptGameResourceObjectScriptedThingBase CScriptThing CScriptThingImpl GameCalls | none |

**CInfectedBalverine::Main (0x00E02950).** The name is `?Main@CInfectedBalverine@CQ_TraderEscortScript@NScript@@EAEXXZ` (Ego_r.pdb, FableWin.pdb); it was `?Main@CInfectedBalverine@@QAEXXZ`. The called functions and the data keep their names.
  - Fable.exe expands the destructor of the predicate `CIsThingAlive` in this function and calls `~CScriptThing` (0x004AA840) there. The row gets the same code from the plain text: the destructor of the predicate is an empty inline function and `~CScriptThing` is only declared. That needs no switch and no pragma.
  - The object's copy of the deleting destructor of `CIsThingAlive` is equal to its home 0x00CDF160 (45 bytes).
  - The object's copy of `~CIsThingAlive` has 25 bytes and calls `~CScriptThing`; the home 0x00E241B0 has 84 bytes with that destructor expanded. Nothing in the object uses this copy, and HEAD's object has the same 25 bytes. The home stands before 0x00E02950 in the link order (`order_link.py`, read by the coordinator), so a link takes the home.

**Nine tests link their row.** The six tests of the larger functions work on raw memory, write the inputs at the offsets of Fable.exe and compare the whole object afterwards. The functions that a row calls are stubs of the test. Each test was also run against a copy of its row with one error, and all nine failed as they should:

| Row | What the test checks | The error it was tried with |
|---|---|---|
| 0x005EC0F0 `CTCTavernGame::EnterGame` | the order of the calls; the state and the state before; the bet above and within the hero's money; the last bet from the def; the counters; a pending quit, which runs LeaveGame and leaves the state; the def's references | the bet is compared with the money the other way round |
| 0x007D7520 constructor of CTCTavernGameCardPairs | the base constructor runs first with the same owner; slot 0 of the class table; the target time is the score of the last prize; the other three members; the def's references | LastFramePointerMoved is not written |
| 0x007D7FD0 `CTCTavernGameSpotTheAddition::EnterGame` | the order of the calls; the camera name; the pointer piece and its position; the references of both defs | CurrentTime is not written |
| 0x008EF390 `CTCTavernGameCoinBase::EnterGame` | the base function first; three pieces of the arrow model in Arrow, Arrow1 and Arrow2; the def's references | the third piece goes to Arrow1 |
| 0x008F1720 `CTCTavernGameCardBase::EndRound` | the base function runs; the highlight of the highlighted card goes, with none there is no call; the list of cards is empty and keeps its memory; both card pointers are 0 | SelectedCard is not written |
| 0x008C3A70 `IsToEvadeAllHits` | the answer is true for three fillings of the object, which is not touched | the answer is false |
| 0x008C3A80 `IsToUseRotationInAnimation` | the answer is false, the same way | the answer is true |
| 0x008C3A90 `IsToCauseRecoil` | the answer is false, the same way | the answer is true |
| 0x004AA360 `CPersistTraits<double>::TransferBinaryIn` | six integers as doubles; chunk pointer, position and bytes left; the call of the overflow function with 3 bytes left; the last allowed position and the first one behind it | the integer is read without a sign |

**Tests.** The nine tests of the table above change. The test of 0x00E02950 is as at HEAD.

**Comments.** The head comment of 0x00E02950 names the shared classes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. The source texts of the nine test rows are those of HEAD.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00E02950.
- Slot names against the homes: all 100 slots of the 5 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0) in 0x00E02950: 25 bytes at HEAD and 25 now, the same; the home has 84

## 3. Open work

- The test of 0x00E02950 stays a model of the function that does not link the row. The function calls fifteen outside functions, the script interface and the slots of three classes; a test that links it needs a stub for each of them and is not written yet.
- The tests of 0x005EC0F0, 0x007D7FD0 and 0x008EF390 run `GetSubDef`, and 0x005EC0F0 and 0x008F1720 the component search, as the row's object holds them, not from their homes.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 10.
- Behaviour tests (`logs/kit_tests.log`): 10 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 10 rows pass, 0 stop.
- Call targets (step 4c): C_TESTS_2: 84 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_TESTS_2: 10 rows read, 5 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 10 row objects, 0 clashes; 1 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_TESTS_2 renamed homes 1 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 1 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 335 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on b12f0e5a76 (`logs/land_check.log`).

## Landing

- Queue subject: land: CInfectedBalverine::Main (0x00E02950) uses the shared classes, and nine behaviour tests link their rows instead of a copy of the text (10 rows)
- Body: 0x00E02950 had local models of CScriptThing, the script interface, the script handle and its script classes; every class comes from its shared header now and the function has its PDB name. The tests of nine landed rows held a copy of the function text and said nothing about the row; they link the object of the row now. The texts of these nine rows do not change.
