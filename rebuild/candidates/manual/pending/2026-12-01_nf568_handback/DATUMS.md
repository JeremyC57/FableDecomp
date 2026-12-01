# NF568 datums
- Start: HEAD 5c6c15eccf (relaunch). Census and drafts read at 5c6c15eccf / 2d04a754c2 (NF566 R1 / R2 landed while the first marker was up).
- U1 orig/ copies taken at 2d04a754c2 (after "HEAD moved"), re-compared at 9e5f3ba28b (HP36 u1): all 26 rows and tests unchanged.
- U1 gates (vland pair, strict pair, objgate, pk, AAV census objects) re-run in full at 9e5f3ba28b (after HP36), then once more after the
  Leaf-line edits (same HEAD).
- Tracker bases: the coordinator's lhp36/post_trk after.json for reading; the dry run takes its own same-tree base (work/trkb).
- HEAD 6a897337fb (HP37 u2 + u3, agree_pdb 32,652): U1 orig/ re-compared, all 26 rows and tests unchanged; the two changed headers
  (CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h, CAIStateGroup_EnemyCreatureBase.h) and their four includers are outside the
  include closure of every U1 / C2 / C3 / C4 row (152 headers walked). HP37's rows (00905fd0 00909ba0 009064b0 00908a20 00908b50
  008bfc40 008bfca0 008bfd00 008bfd60 00979260 0097aae0) are outside the U1 census; the reloc_bindings diff 9e5f3ba28b -> 6a897337fb
  (13 lines) names no U1 symbol or target; the text census of PAV PlayAnimation declarers is unchanged (26 U1 rows + 0x0056A980 float
  overload + 0x00842570 / 0x008425E0, the CAnimationEntry* overloads, other addresses). The U1 compile gates therefore stand; the
  sandboxes (work/rsroot, work/trk: oracles + build_candidates.ps1) were re-copied at 6a897337fb; layout, name gate, vtdef, definer link
  and tracker dry run ran at 6a897337fb. T3 line numbers re-read at 6a897337fb (23 of 30 shifted by one; same tag / address set).
- C2 / C3 / C4 orig/ copies taken at 6a897337fb (identical to the C1 copies taken at 9e5f3ba28b).
- HEAD 4595ddac5e (HP37 u4 + u5, agree_pdb 32,659; an intermediate landing of the BankStateBlock headers came first): U1 / C2 / C3 / C4
  orig/ rows and tests re-compared, all unchanged; CDriveManager.h / C*BankStateBlock.h are outside every batch's include closure; the
  reloc_bindings diff (CDriveManager / BankStateBlock Helper lines) names no row or target of mine. Sandboxes re-copied. U1's gates and
  C2's compile gates stand; C2's link, tracker dry runs and C3 / C4 ran at 4595ddac5e.
- HEAD 90331a5f27 (NF569 P1 / P2, agree_pdb 32,663; final): all four batches' orig/ rows and tests unchanged; no header changed; the
  reloc_bindings diff (CGameTimeManager / CheckedDelete lines) names nothing of mine. Sandboxes re-copied. C4's final text (v4) was graded
  in full here; the four tracker dry runs (U1, C2, C3, C4, own same-tree base) were re-run here and read exactly EXPECTED_MOVES.tsv;
  T3_PULL.tsv line numbers re-read here (31 of 45 renumbered; every line re-checked to point at its tag / address); census greps re-run.
