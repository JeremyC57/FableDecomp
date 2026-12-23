# RS1: class tables of the script classes

**Counts.** 6,501 slot lines = 6,158 closed by script + 311 by hand + 32 open. 683 tables = 599 + 74 + 10.
Edits: 1,911 row patches (`auto_patch`, a method I added: one proven source patch per row), 124 names (`auto_respell`), 3 new shared headers (`auto_header`), 120 hand edits. 1,867 of the patches (5,868 lines) lie in 0x00CD0000-0x00F3FFFF; 14 of those are held by B.

**Coverage** (rows, best first): 10 = 12 %, 100 = 48 %, 200 = 54 %, 500 = 66 %, 1,000 = 82 %, 1,911 = 95 %. Order: GROUPS.tsv. The three RESLOT groups (161 rows) alone close 43 %.

**Cause.** Rows model the derived class locally and leave out its overrides (INSERT), or model CScriptThing and CScriptGameResourceObject* with placeholder slots (RESLOT; now two slot-list headers).

**How to apply** (repo root, stands alone): `python3 <RS1>/tools/apply_edits.py list | G00_HEADERS | GROUP | ADDRESS [--check] [--names-later]`. It leaves a row alone, with the reason, when the file has changed, or headers or names are missing.

**What must come first**
1. Tool change: `respell_batch.py build` reverts a row in which no name pair is respelt; that is nearly every patch here. `tools/respell_batch_model.diff` adds `--model PROVEN.tsv`. It parses and applies; it has NOT been run on a kit. Coordinator to test and land it.
2. G00_HEADERS as a kit of its own (`build` stops on new files). G00_NAMES before the rows that list them (`names_first`). Account C needs 4 names outside its range: 007e7400 007e7430 007e7440 007e7460.
3. `??0CPredicateBase@NScript@@QAE@XZ` (no address known) changes in 70 rows: one no-home booking per kit.

**Checked**
- Every patched row, and the 8 rows that include one, compiled with the lane's cl in a tree of FullDecomp da71157d with all patches in: own function equal to Fable.exe, tables as listed (34 rows keep some table lines open: `tables_left`). All patches apply on 316acd3188, where neither these rows nor the engine headers differ.
- 20 random lines read by hand in Fable.exe: 20 held (`tools/HAND20.txt`).
- 26 deliberate mistakes: 26 found (`tools/MISTAKES.txt`). In 9 the row still passes and only its table lines stay open, so read `tables_left`, not the verdict alone.

**Not checked**
- The landing gate (land_check, pk_all, vtgate2) and the tests were not run.
- Added or changed function copies without a known address (88 rows) were not compared with anything.
- The tree had the patches but not the 124 new names; the names rest on PDB names and slot positions (34 on one PDB set or a rule), not on a compile.
- 4 rows whose constructor copy already differed from retail and changes again went to hand.

**Pitfalls**
- Take destructors as the patch has them: declared or implicit changes bytes. NOVTABLE likewise (00ef5b80 and 00ef6ec0 go without).
- `typedef long E...` became `enum`: bare numbers need casts (done).
- B holds 14 rows and 26 names (FOR_OTHERS.tsv) and has overlapping SCRIPT_SLOTS kits.
- My other tools use fixed scratch paths; only `apply_edits.py` and the diff are portable.
- Extra, outside the counts: 114 shared-header classes lack overrides (HEADERS_LACKING.tsv).

**Questions of principle, with my proposal**
1. Slot-list headers inside row-local models until each row is ported: accept as an interim step.
2. NOVTABLE on CPredicateBase in rows where retail stores no base table: accept where proven.
3. Ten CIsThingConscious rows gain a differing destructor copy when the table is right: leave open until ported.
4. Destructor-only views (HAND_DTOR_VIEW, 37 lines): leave until the row is ported.
