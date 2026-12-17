# PLAN5 agent A: state, round 16 (2026-12-17; handback, no kit passed)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round15.md .. _round2.
The worktree wt_p4a16 is removed at handback. To resume:
1. Fetch, then `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a17 origin/FullDecomp`.
2. Run `sed s/wt_p4a16/wt_p4a17/g` on gate16.sh -> gate17.sh, vft2/env16.sh -> env17.sh, and W= in r11b2/proof.py and r11b5/proof.py.
3. Stage only on a CLEAN tree (`git checkout -- . ; git clean -fdq rebuild/ ghidra_out/` in the worktree after every gate).
4. Gate in the background (nohup ... &, then poll the log). Dry run: `bash mix16/dry.sh KIT OUTDIR` from the worktree, with the kit copied in.

## Round 16 result: P4A_MIX16 NOT passed (kit dir $S/p4a/mix16, nothing at kits/)
Gates: g1 (4597114755) 3b residuals + 3d orphans; g2 stopped for the coordinator's 756330e53e delta; g3 (756330e53e) pk NEQ 2;
g4 (756330e53e) CHAIN_STOP strongdef (S2_CST-2): landed objects already define five of the new CPersistTraits selves.
Current staged set (mix16/new, 21 owners, 9 moves): 00905fd0 Reset unit (10 binders + 00668d90 note), 004715ab (coordinator's missed
TR1 binder -> 00454cfa), selves 00405940 0044b890 004cbc70 004cbd50 004e959d 004ea2bb 005d8185, binders 00619130 004ec85a.
README draft: mix16/README.head.md (still lists the 9-move set; edit before use). cfg/: DECISIONS, EXPECTED_MOVES, tables (5 deletes),
residual_ok (3), t3 (1), desc (empty). Helpers: gencfg.py (run from the worktree), stage.py, cmp.sh (leafeq per row), edtr/ed.py.

### Blockers found (each is the next step)
- **strongdef (g4):** new selves are strong out-of-line defs; landed definers of the same PDB spelling:
  00405940 v 008008b0 (pickany); 0044b890 v 004c84b0 (strong), 00521620 00524290 00524ec0 0057f9e9 (pickany);
  004cbc70 v 004c84b0, 004ca390 (strong); 004cbd50 v 004c84b0 (strong); 005d8185 v 0040f970, 005d8978 (pickany).
  Clean: 004e959d, 004ea2bb. Fix route: CPersistTraits unit-wide (respell / declaration-only the landed definers, or make the selves
  identical pick-any copies). Without them the kit is 4 moves (00905fd0, 00454cfa, 004e959d, 004ea2bb): under five, so not gated alone.
- **0045228f unit** (held in mix16/held/unit_0045228f: 007e1e30 + 00463bff 00458d6f 004e5d08 + desc.tsv): step 5 counts 007e1e30's inline
  Transfer<CDefString> copy (pickany 60 vs 55, unreached) as gained: HEAD's copy under the stand-in name grades NOADDR after the table
  delete. Declaration-only fails LEAFEQ (leaf inlines it); 00675e20's copy is not comdat_cmp IDENTICAL. Gate blind spot, sent to coordinator.
- **0040efb0 + 00464d23** (held in mix16/held/unit_0040efb0): 00464d23 needs its noinline out-of-line TransferBinaryIn body (decl-only fails
  LEAFEQ); respelt it is a strong NEQ copy of 0040efb0's name.
- **005cc6c0** (held): old self still defined by 0057f78f, 006c78f0, 00755a30 (inline local TransferOut(..., const long*) const).
- Held self respells (LEAFEQ PASS, binders not in kit): 007e3820, 007e3930, 0040fe60, 00452335, 004b85d0 (mix16/held/).
- decisions_check COVERAGE artifact: 00905fd0 (51) and 00454cfa (1) "missing" rows already bind the decided spelling.

## Next (work order, unchanged otherwise)
- Resolve the strongdef set above (CPersistTraits unit), then gate MIX16 (base must be the then tip; 004715ab edit is in mix16/new).
- 0x004792CF (STLport list Transfer<T>), C7/C10, E1 thin rows, E3, F1, B2/B6a. 0x0054E4F0 waits on agent B. D4 waits for PILOT_D4.tsv.
