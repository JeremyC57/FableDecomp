# The GetPItem wave: saved for later

The owner decided on 2027-01-01 (told by the coordinator) to save this work for later, because no code calls the copies it renames. Nothing of it has landed. Do not start it again without a new order.

## What it is

0x00A01B50 is `CBaseIntelligentPointer::GetPItem`, a member of the base class. 483 rows have a local class that declares a second `GetPItem` in the derived `CIntelligentPointer<T>`. The PDBs call that member `Get`. The objects then hold an unused 5-byte copy with the wrong name, and two wrong lines stand in the table at 0x00A01B50 (`?GetPItem@?$CIntelligentPointer@VCThing@@@@..`, `..@VCThingAICreature@@@@..`). The cure: the local classes go, the rows read engine/CIntelligentPointer.h, calls on the derived pointer say `Get()`. No own function changes a byte. The last kit of the wave deletes the two table lines; nothing is booked.

## The plan (approved by the coordinator)

| Part | Rows | List | State |
|---|---|---|---|
| C_GETPITEM_1 | 100 | PART1.txt | built, checks not finished (below) |
| C_GETPITEM_2 | 96 | PART2.txt | inputs ready, not built |
| C_GETPITEM_3 | 97 | PART3.txt | patch ready; 00449f90 and 00911d90 must start from the texts of C_ONE_LEFT3 |
| C_GETPITEM_4 | 89 | PART4.txt | patch ready; engine/CIntelligentPointer.h gains the switch FABLE_RETAIL_CINTELLIGENTPOINTER_SETPOINTER_T (claim it first, 404 headers name this header) |
| C_GETPITEM_5 | 115 | PART5.txt | by hand, probably two kits; deletes the two table lines |

- Parts 1 to 3 change only the unused copy `GetPItem` (renamed or gone). Part 4 also renames `SetPItem` to `SetPointer(T*)`, private (`AAE`) as in FableWin.pdb and Ego_d.pdb. 9 of its rows gain an unused SetPointer copy; all 58 SetPointer copies are the same 5-byte jump to CBaseIntelligentPointer::SetPItem.
- thin_rows.txt: 14 rows that include a row of the wave, with that row. The 11 of parts 1 and 4 were compiled and are equal.
- HAND_ROWS.tsv: the 28 rows that do not compile with the shared header (first error), the 11 that compile and differ, the 12 moved out of parts 1 to 4, the 61 hand rows, and the 9 rows of part 4, each with its reason. For 39 of the first 40 (28 + 11 + 008df680) the form "local class stays, its member is called Get" compiles equal (inputs/HAND40_rename_only.patch). That form keeps a local class, so the coordinator has to allow it.
- Some of the 61 hand rows are other pointer classes with a made-up accessor name: 00541230 and 00541390 (NUISystem ChildPointer), 00856ea0 (counted ability pointer).
- The 45 headers with the word GetPItem were read by their matching lines: none declares it on a derived class.
- `?Get@?$CIntelligentPointer@VCThingPhysicalSwitch@@..` (00842e80, part 2) is new to the tree and has no home: none of the 85 free-standing jumps to 0x00A01B50 stands beside a named function of that class.

## State of C_GETPITEM_1

- Built on 1f2f251a93: 100 rows proven, 0 left, 0 moves. The folder is codex_review/kits/C_GETPITEM_1 in the coordinator's scratchpad. Its README.md is still the builder's.
- Passed: 3d (rc 0), 6b (0 clashes), 7b per unit (gained 0), copies (logs/copies_C_GETPITEM_1.txt: 91 renamed, 4 gone, 5 had none, no other function changes).
- Stopped during the strict step on the order to save. Not done: strict over all rows, tests in the gate's form, call targets, pkgate, class tables, pre-check, README, ship dry run.

## How to go on

1. Move a clean worktree to the head. Look whether a file of the part changed since 1f2f251a93 (`git diff --name-only 1f2f251a93 HEAD`). If none did, `git apply` the patch in inputs/. If one did, make its text again with tools/gw.py (mode h) and tools/wv.py.
2. Measure rows without a census entry (tools/census7.sh).
3. Build without a kit line: an empty kit table with the header line, and inputs/C_GETPITEM_N.MODEL.tsv as --model (tools/mkw.py makes all inputs, tools/build.sh runs the builder).
4. tools/afterT.sh runs the checks, tools/wcopies.py reads the copies, tools/rdw.py writes the README from the logs (written, never run).
5. The builds of 58 and 100 rows took about 7 minutes each.

## Files

inputs/: patches of parts 1 to 4 (row texts and edited tests, part 4 with the header), MODEL tables, lists of the changed tests (8, 18, 23, 22; all passed in the trial). logs/: the trials (422 rows with the shared header and the new switch; 30 of parts 1 to 3 without it; 40 in the rename-only form), build and check logs. tools/: the scripts as they were; they take their paths from the lane file ED7.env. GETPITEM_WAVE.tsv: the first survey of 557 files.
