# PLAN4 agent A: state, round 11 (2026-12-16; paused between kits at handback)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round10.md .. _round2.
Worktree wt_p4a11 removed at handback. To resume: fetch, `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a12 origin/FullDecomp`, then
`sed s/wt_p4a11/wt_p4a12/` on gate11.sh -> gate12.sh, vft2/env11.sh -> env12.sh, and in c7a/f1a/c7h/home/f1b/f1v cmpall.sh (env11 -> env12).
f1v/cmpall.sh reads HEAD sources from /home/user/FableDecomp (shared checkout, read only): switch it to the worktree if the shared tree lags.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_C7H | 4580dc146a | PASS run 4 at 7e167ba37f | 6 (5 split_unknown -> agree_pdb; 0x009E4AE0 -> agree_unverified, R6b) | pushed; reported to main |
| P4A_F1C | a127e72e68 | PASS run 3 at 44cc653b39 | 10 (9 agree_unverified -> agree_pdb; 0x006AF700 split_unknown -> split_fixable) | pushed; reported to main |

Tools: c7h/stage.py and f1v/stage.py (f1b/stage.py with NEW changed; f1v adds cfg/leafeq_extra.tsv for a binder with several callee remaps).
Lessons: (1) step 2 checks a `// Flags:` line against the catalog for every owner (0x004AEAA0 had none). (2) An owner can ride unchanged
(0x004D43B9, F1-H1 condition 2). (3) A base-line respell with the self left a stand-in moves the self to split_fixable (0x006AF700).
(4) The orphan cache does not list every object (0x004D43B9 not cached): compile the class's rows to census a vftable emitter.

## Open questions for the coordinator
- 0x00759900 is in F1C as agree_pdb on tier C (no object-order placement) plus the RTTI vftable 0x0126996C slot 3. Accept, or drop
  the ConstructFromParams unit (both rows plus the base line) to T3?
- Strikes for F1B T3 lines 3223, 3224, 3225, 3231 and 3234, which F1C closes.

## Next (in order)
1. 0x007F77C0 (CTCActivationReceptorBase.h) under the F1-H1 override test. It may ride with a later kit; F1C did not open it.
2. The F1B T3 unit 0x008CFF60 + 0x008D4740 + 0x00704A80. The other F1B T3 lines (0x00A91180 / 0x00A92740 cascades, 0x005D9430 CDefPointer port,
   0x0055D4D0 CTCBase retail, 0x007234C0 sar/shr, 0x00965F30, 0x00948D40 identity) need their own routes.
3. The C7H / F1C T3 residues: 0x00857F30 (base ctor self plus binder 0x0066A690) and 0x006AF700 (CTCPhysicsBase.h opt-in, 1371 includers: claim first).
4. Then the next PLAN4 A-lane family per KIT_QUEUE.
