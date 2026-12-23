# B_RESIZE_1 (14 rows)
**What.** Vector resize and erase members of three element types, sort chain of the particle vector parameters. Rows: rows.txt. New names: HAND.tsv.
**State.** edits proven one by one in a trial tree (row by row, objects kept). Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests on record (trial tree): 14 of 14 rows PASS, none failing.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** Compare base texts, checks, build, gate.
**Waits for.** engine/C3DGroup2.h: K3_5 adds an opt-in too; the second to land rebases.
**Waiting for it.** None known.
**Agreements and claims.** None.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x00475E92 (resize, 66 v 62 bytes) and the CMapInfo group were dropped; texts in ../plans/DRAFT_B7_LOOSE/.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
