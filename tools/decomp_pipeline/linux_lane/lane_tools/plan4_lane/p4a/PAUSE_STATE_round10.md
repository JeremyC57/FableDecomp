# PLAN4 agent A: state, round 10 (2026-12-16; paused between kits for context)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round9.md .. _round2.
Worktree wt_p4a10 removed at handback. To resume: fetch, `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a11 origin/FullDecomp`, then
`sed s/wt_p4a10/wt_p4a11/` on gate10.sh -> gate11.sh, vft2/env10.sh -> env11.sh, and in c7a/f1a/c7h/home/f1b cmpall.sh (source env10 -> env11),
c7/*.py, f1a/edit.py, f1b/binders.py, f1b/bytgt.py.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_HOME1 | 1f101c8cbf | PASS run 1 at 9d77c40483 | 1 (0x00413230 rtti_identified -> agree_pdb); 3 ctor rows vtgate2 BAD -> OK (truth fix) | LANDED 492f3f53e8 |
| P4A_F1B | 8f5fa9756a | PASS run 3 at 1f101c8cbf | 23 (22 agree_unverified -> agree_pdb, 0x00A10720 -> agree_descriptive) | pushed; reported to main |

Lessons (F1B): (1) a binder-witnessed self respell needs a TABLE_CHANGES replace per line, and 3b's TEXT census flags every `Class::member`
in other sources / tests: write RESIDUAL_OK per symbol after proving each hit is a comment, another overload or a standalone test (f1b/cfg/
residual_ok.tsv generator inline in the transcript: grep the undname'd Class::member, assert no src/compiled include). (2) Check new selves
for existing strong definers in other rows (0x008D4740 defines the CGameScriptThing private ctor). (3) A base-call respell cascades into
every other binder of the base line (0x006AF700 / 0x00759900). (4) An owner whose vtgate2 verdict improves needs VT_ACCEPT + logs/vt_*.expected.
(5) A virtual added to a row-local model with a double member pads the vptr to 8 (NEQ); CTCBase as a real base needs engine/CTCBase.h's
retail branch.

## Next (in order)
1. P4A_C7H under C7-H1. Probed rows (c7h/new, cmpall EQ at 2b948622ee; re-probe at the tip): 0x007EDB80, 0x007DFF90, 0x009E4AE0 (move
   UNMEASURED, R6b), 0x009F16F0 (+ the CGameEventPackageSet.h guarded opt-in, c7h/hdr). Needs >= 5 moves: open 0x00B4A670 (unopened) or
   0x00BAA6A0 (generated "do not edit" variant of CEnginePrimitiveManagerRepeatedZSprites.h: if it blocks, drop with a T3 line). Carry the four
   deferred-header T3 lines (CDataOutputStream.h, CTCActivationReceptorBase.h, CNavQuadTree.h, CLandscapeBackgroundTreeNode.h; wording in
   PAUSE_STATE_round9.md). If C7H cannot reach 5: tell the coordinator and fold its rows into the next kit.
2. F1's 5 shared-header vptr rows (0x0075D8F0, 0x00661FC0, 0x007E8460, 0x0077B0D0, 0x007D8140): header claim question to the coordinator first.
3. F1B's T3 units, if a ruling wants them: 0x008BFA60/AC0/B20 + 0x00906050 + base ctor 0x00857F30 (one unit); 0x00723570 + 0x00759900 +
   0x006AF700 table line; 0x008CFF60 + 0x008D4740 + 0x00704A80.

## Open questions for the coordinator
- nf290 (T3 line naming 0x009387C0) looks stale: the self has had its PDB EMovementType spelling since S2_STX, and engine/EMovementType.h
  exists (F1B uses it in 0x0090FDB0). Strike or reword?
