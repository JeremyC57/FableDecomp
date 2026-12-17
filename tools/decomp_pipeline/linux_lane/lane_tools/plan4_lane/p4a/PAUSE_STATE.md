# PLAN5 agent A: state, round 19 (2026-12-17; handback)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round18.md .. _round2.
Worktree wt_p4a19 was removed at handback. To resume: fetch; `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a20 origin/FullDecomp`;
`sed s/wt_p4a19/wt_p4a20/g` gate19.sh -> gate20.sh, vft2/env19.sh -> env20.sh, and the W= lines in r11b2/proof.py and r11b5/proof.py.
The gate leaves the kit applied: run `git checkout -- .` before staging. The kit must sit at pending/2026-12-15_plan3/<KIT> in the worktree for the gate.

## Round 19 kits (both handed to main, gated on 1a35b27ec0)
- P4A_E1_1 PASS (g4): 5 moves (008b8820 008fe62d 009e2b20 009ffb80 00b9c6f0 rtti_identified -> agree_pdb), E1 thin rows.
  T3_ADD lines: 007e3820/007e3930, 004b85d0, 0045228f (rulings); 00b8b600/00bb1df0 (vtgate2); 0054e4f0 (its global CCountedPointer
  ReleaseData 0x00429160 / ShareData 0x0053CEAE copies are NEQ: agent B's header bodies first). FINDINGS.md holds the E1 breakdown.
- P4A_E3_1 PASS (g3): 10 moves (004df477 004df47b 006b7310 006b7330 006b7340 00987ee0 00a19b00 00b38810 00b38820 00bb18d0).
  T3_ADD: 009d50f0 (pick-any definers 00be8e60 / 00bfbd80).

## Lane tools (round 19)
- E1: $S/p4a/e1t: elig.tsv (290 rows, emitter from plan3/out/E1_EMITTER_GRADES.tsv), elig_e.tsv (the ??_E targets screened as ??_G),
  scrall/all.json (the merged screen at 1a35b27ec0), member.tsv, tools/ (the e1r2 tools; member13 reads pending_rows_real.tsv;
  maptgt has the RELOC_SHAPE fix), vt/ (vtgate2 per parent). Only 7 CLEAN+map_ok rows exist; the rest need emitter ports (coordinator: not this round).
- E3: $S/p4a/e3t: E3.tsv (assign copy), scr0.tsv (header / declaration screen), new/ (the landed kit sources), new2/ (00739a50, 008e4540: the
  compile timed out at 150 s under load; rerun cmpall2.sh list4.txt when the box is quiet), build.py ROWS KIT (self-respell kit builder:
  FILES, OWNERS, SELF_SYMBOLS, RENAMED, LEAFEQ, DECISIONS, EXPECTED_MOVES), cmpall.sh LIST ("addr old new": cc + cmpc + vtgate2).

## Next items
1. E3 continues (82 records that are not t3, 10 landed, 1 T3):
   - the CIEngine unit, 00b23380 / 00b23390 (EQ, sources in e3t/new) plus 00b232d0 Initialise: it needs `bool Initialise();` (IAE,
     0x0099A350) in engine/CInitBaseClass.h under a new guarded opt-in. Ask main for the header claim. One kit.
   - 00739a50 / 008e4540: re-measure.
   - forwarders 00900216 / 009ff580 / 00a17590 / 00a39dc0 (tail jumps: name the target from reloc_bindings);
   - 00a5ee40 / 00a632f0 (the opaque State needs fields), and the rest of scr0.tsv rows marked H/D.
2. Then F1, C7 (includes 008b85d0, a ctor PAV->AAV in the unit of 008b8820), B2 / B6a. D4 waits for assign/a/PILOT_D4.tsv.
3. 0x0040FE60 / 0x00452335 not attempted (pick-any home route + copy census); 0x0040EFB0 / 0x00464D23 / 0x005CC6C0 stay T3.

## Open questions
- None pending. 0x0054E4F0 moved to lane A (1a35b27ec0); it is T3 in P4A_E1_1 until CCountedPointer.h's bodies match retail.
