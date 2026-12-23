# RS1: class tables of the script classes

**Counts.** 6,501 slot lines = 6,006 closed by script + 462 by hand + 33 open. 683 tables = 598 + 75 + 10.
Edits: 1,890 row patches (`auto_patch`, a method I added: one proven patch per row), 124 names (`auto_respell`), 3 new shared headers (`auto_header`), 121 by hand. In 0x00CD0000-0x00F3FFFF: 1,847 patches, 5,716 lines.
**Coverage** (rows, best first): 10 = 12 %, 100 = 46 %, 200 = 52 %, 500 = 64 %, 1,000 = 80 %, 1,890 = 92 %. Order: GROUPS.tsv. The two RESLOT groups (142 rows) close 41 %.
**Cause.** Rows model the derived class locally and leave out its overrides (INSERT), or model CScriptThing and CScriptGameResourceObject* with placeholder slots (RESLOT; now two slot-list headers).

## How C builds a kit
`RS1` = this folder. Worktree root, lane env sourced, `FABLE_ROOT` and `W` = the worktree; the census cache must hold the rows (HEAD text).
1. Done, on FullDecomp since 1cb99597ff: `tools/respell_batch_model.diff`. Do NOT apply `tools/land_check_two_emitters.diff`: the owner has not decided it, and the rows of ON_HOLD.tsv stay out of kits until then. Check with `python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/test_model_flag.py`.
2. Once, before any RESLOT row: `python3 $RS1/tools/apply_edits.py G00_HEADERS`, landed as a kit of its own (`build` stops on new files). I did not build that kit.
3. `KIT.tsv` with its header line, plus the lines of names respelt in the same kit; empty otherwise. `D=rebuild/candidates/manual/pending/<day>/<KIT>`; `N=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch`
4. `python3 $N/respell_batch.py prep KIT.tsv $D` (clean tree)
5. `python3 $RS1/tools/apply_edits.py G04_INSERT_01` (groups or addresses; `list` shows them; rows whose names are missing are left alone and named; `--names-later` if the kit respells those too). C1's SCRIPTDTOR edit goes in here.
6. `python3 $N/respell_batch.py build KIT.tsv $D --kit-id <KIT> --model $RS1/MODEL.tsv`. Rows that only C1 edits must be added to the MODEL file. LEFT.tsv names refused rows.
7. `bash $RS1/tools/step6.sh $D write`: gate step 6 (class tables) on the build's objects. It writes VT_GONE.tsv, VT_ACCEPT.tsv, T3_ADD.tsv and the expected logs. A row marked STOP leaves the kit.
8. `git checkout -- rebuild/src`, then `LAND_PRE=1 bash $D/land_check.sh <run folder>`; it must end with `KIT_<KIT>_PRECHECK_PASS`.

**Pilot** (base 2baf76d759; `tools/pilot/`). Kit 1: 00CF88C0 and 00CFBDD0 (INSERT), 00E5F6B0 (RESLOT). Kit 2: 00CF88C0, 00E82950, 00CFD6C0 (the last two PREDICATE). All build and pass step 6 and the pre-check.
Without `--model` all five rows tried were reverted. Mistakes: a destructor that changes the own function (00CE0260) is refused by `build`; an extra slot (00CE6C80) passes `build` and is refused by step 6. So step 7 is not optional.

## C1's destructor edit and my patches (DTORS.tsv: row, class, destructor)
- 908 of my rows are also in C1's SCRIPTDTOR. My patch KEEPS the declaration C1 deletes in all 908, and ADDS none that C1 deletes. It adds 47 others, in FILL and RESLOT rows: leave those.
- Both edits together, compiled: 908 of 908 keep the own function and the right tables.
- C1 first, then mine: 901 apply, 7 do not (finished texts in `combined/`): 00CDEB40 00CE1A00 00D2F6B0 00E00690 00E68F70 00E90750 00EC53C0. Not tried with C1's other groups.

## Checked
- All patched rows, and 8 rows that include one, compiled in a tree with all patches: own function equal to Fable.exe, tables as listed (`tables_left`: 8 rows).
- Gate step 6 on every row, with the 124 names assumed landed: 1,793 pass, 97 pass with a VT_ACCEPT record (EXTRA_RULES, 0x00B3ACD0). Three of those (00854500 00854540 00D7F460) have two such copies; the rule speaks of one: coordinator to confirm.
- 19 rows stop there (better, not right). They count as hand; their patches are in `start_for_hand/`.
- 20 random lines read in Fable.exe: 20 held. 26 deliberate mistakes: 26 found.

## Not checked
- The full gate (steps 3d to 7b, except step 6 as above) and the row tests. The 124 names were not compiled; 34 rest on one PDB set or a rule.
- 86 rows (RESLOT, PREDICATE) gain a 1-byte `??1CPredicateBase`, equal to the landed copy of 00D04AE0. Step 5 refuses it until `land_check_two_emitters.diff` is in. That change was tested by comparing the copies, not by running the gate.

## Pitfalls
- FILL and PREDICATE: take destructors and NOVTABLE as the patch has them.
- B released its slot rows. It still holds 6 patch rows in C's range (group G09: 00D1E3E0 00D823A0 00E2A900 00E3E720 00EE2DB0 00EFF930) and 12 names at 0088EA50-008D1440.
- C needs 4 names outside its range: 007E7400 007E7430 007E7440 007E7460.
- Extra, outside the counts: HEADERS_LACKING.tsv (114 shared-header classes that lack overrides).

## Settled as interim steps (coordinator, 2026-12-23)
Slot-list headers inside row-local models until a row is ported; NOVTABLE on CPredicateBase where proven; the ten CIsThingConscious rows stay open until ported; destructor-only views stay until ported.
