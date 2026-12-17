# PLAN5 agent A: state, round 22 (2026-12-17)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Round 21 note: PAUSE_STATE_round21.md (older: _round20 .. _round2).
Worktree wt_p4a22 removed at handback. To resume: fetch; `git -C /home/user/FableDecomp worktree add --detach $S/wt_pNEW origin/FullDecomp`; sed wt_p4a22 -> wt_pNEW on gate22.sh,
vft2/env22.sh, r11b2/proof.py and r11b5/proof.py W= lines, and the cmpall.sh env lines (e3t e3f e3g e3p e3q cm b2k b6k c722).
The gate leaves the kit applied, so reset after it (`git checkout -q -- .`, clean rebuild/*, ghidra_out, remove the pending kit dir).
NEVER restage while a gate's changes are still applied: head_sha1 goes wrong (B2A run 2).

## Round 22 kits
- P4A_C7I (7 moves; handed over, queued). C7 lane: $S/p4a/c722 (table2b / callmatch tiers in t2_c7.tsv / cm_c7.tsv).
- P4A_B2A (5 moves; queued at daed270430). B2 lane: $S/p4a/b2k. FINDINGS for 0x006A75D0: $S/p4a/b2k/FINDINGS.md (ruling: leave open).
- P4A_B6A (5 moves: 00798dd0 007509d0 0046944c 00760870 00640320; gated 091ee18f60 run 2; handed over). Lane $S/p4a/b6k.
  006a81f0 dropped (6b: landed 0x00744FB0 emits a pick-any copy of the new spelling); FINDINGS in the kit.

## Lessons
- 3b census runs only with TABLE_CHANGES replace/delete; it text-greps `Class::member` in src + tests, so callee self rows,
  tests and comments show up: list them in RESIDUAL_OK.tsv up front.
- B6a self respell: SELF_SYMBOLS via rows.tsv old != new; empty TABLE_CHANGES when the binder already binds the PDB spelling.
- Check the S1_SIG4 pending kit's LEFT.tsv for round-2 readings before picking B6a rows (0042dae0 / 00477964: orphan/6b traps;
  007c8660: nested enum not in engine/CTCSpecialAbilities.h).

## Next items
1. More B6a, small first: 00813c50 (null test of a reference: risky), 0069ac90 ($$CB CDefPointer), 00843840, 0070a3e0,
   00712c20, 0063e950 (nested CWorldMap::CThingFilterBase); many template GetPBest/GetAll rows (unit work).
2. B2 skips stand (see SendMessage of B2A). C7: 36 tier-B rows in t2_c7.tsv not yet kitted beyond C7I.
3. E3 LEFT (see round 21 note). T3: 0x0040EFB0 / 0x00464D23 / 0x005CC6C0. D4 waits for assign/a/PILOT_D4.tsv.
