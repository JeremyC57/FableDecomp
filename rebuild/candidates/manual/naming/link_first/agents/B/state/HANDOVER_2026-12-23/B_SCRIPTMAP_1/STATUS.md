# B_SCRIPTMAP_1 (11 rows)
**What.** The two maps of CScriptBase. Rows: rows.txt. New names: HAND.tsv.
**State.** edits proven one by one in a trial tree (row by row, objects kept). Eleven tests rewritten. Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests: NO record kept for this kit; treat its row tests as not run.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** Compare base texts, checks, build, gate.
**Waits for.** B_FASTCOMPARE_1 (shares three rows; check that it has landed).
**Waiting for it.** None known.
**Agreements and claims.** None.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** None beyond the README.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
