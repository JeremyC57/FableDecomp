# B_OWN_4 (8 rows)
**What.** ~CGraphicFrame 0x0041C150 and CGraphicFrame::ReleaseData 0x0041C700. Rows: rows.txt. New names: HAND.tsv.
**State.** edits proven one by one in a trial tree (row by row, objects kept). Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on an older base, not again on this commit.
Tests on record (trial tree): 8 of 8 rows PASS, none failing.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** 1. Compare engine/CGraphicFrame.h (changed on FullDecomp since f25bd056b6; the patch still applies) and 0x00B2D330. 2. Build, pre-check, gate.
**Waits for.** B_HOTNAMES_1 (0x00B2D330).
**Waiting for it.** K3_10 (home 0x0041C090).
**Agreements and claims.** A accepted both names, basis one-source:tu-order; the README must say that both bodies are equal and only the order tells them apart. MAY list has 0x0041C090 0x0041C150 0x0041C700.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x00471C79 and 0x00471C9A went to B6.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
