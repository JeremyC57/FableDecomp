# PLAN5 agent A: state, round 21 (2026-12-17; handback)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round20.md .. _round2.
Worktree wt_p4a21 removed at handback. To resume: fetch; `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a22 origin/FullDecomp`;
sed s/wt_p4a21/wt_p4a22/g on gate21.sh -> gate22.sh, vft2/env21.sh -> env22.sh, W= lines of r11b2/proof.py, r11b5/proof.py, and the env line
of e3t/e3f/e3g/e3p/e3q/cm cmpall.sh. The gate leaves the kit applied: `git checkout -- .` after.

## Round 21 kits (all handed to main, committed + queued)
- P4A_E3_4 (9 moves, 1d35af831a), P4A_E3_5 (6 moves, gated fc3ef41861), P4A_CM1 (1 move: 006ebdd0 -> agree_pdb with binders
  00890ba0 / 0092b3e0 / 006ed510; gated d7291dd596 g4).

## Coordinator rules (round 21)
- BUDGET: a kit needs >= 5 moves; bundle small units with F1 / C7 rows.
- 0x00B21630 / 0x00B06060 / 0x008ED2B0 rulings: already landed in P4A_MIX15 (0635e0d9b6); nothing left (assign records are stale).

## Lessons (gate, new this round)
- Census cache stale for a row changed since the last census refresh -> build.py "cache miss": run
  `FABLE_ROOT=$W FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_OVERRIDE=$S/census/ovr.json CENSUS_TAG=p4a python3 $S/census/drv.py 0 1 <addrfile>`
  (source $S/wine/env.sh, export S) then rm -rf $S/census/work/wp4a0.
- Strict leaf needs a full mangled `// Leaf:` (a short name fails LEAF_MISMATCH). Local-model rows: HDR_AS_HEAD.txt.
- engine/CDefPointer.h hangs cl without FABLE_RETAIL_DEF_CLASS_BASE (+ FABLE_RETAIL_CINTELLIGENTPOINTER) defined first.
- An opt-in block above inline FABLE_RETAIL_ASSERT shifts __LINE__ (4b fails): place it at the end of the class.

## Next items
1. F1, C7, B2 / B6a by unit size, bundled to >= 5 moves.
2. E3 LEFT (costly): Def Transfer/Copy 00453178 004de0bd 00456244 00463bdb 004de772 004e39a2 (def-class opt-ins, 0x00431061 binder);
   Morph Update 00b9e570 00bd2b70 00bd2d50 (MorphInfo callees; 0x00BEBE90 no PDB name); chunk CreateNewInstance/ReadFromFile rows;
   CGameScriptInterface rows (shared); allocator rows; 0085baf0 00a5ee40 00a632f0 009ff8b0 00aa49d0 (shared A,C);
   008ec210 00900216 00a39dc0 00a17590 008b6520 0085b8a0.
3. Riders not taken: F2d 0x0042A5F3 0x0042A665 0x0045095D (MeshBase), 0x00731BF0 (CTCSpotLight).
4. 0x0040EFB0 / 0x00464D23 / 0x005CC6C0 stay T3. D4 waits for assign/a/PILOT_D4.tsv.

## Open questions
- None pending.
