# PLAN4 agent A: state at handback, round 3 (2026-12-16)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Round 2's state: PAUSE_STATE_round2.md.
Worktree: round 3 used **$S/wt_p4a3**, because another session's `worktree remove` took `wt_p4a` at 13:18. It is removed at handback.
`$S/p4a/gate.sh` now points at wt_p4a3: recreate it with `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a3 origin/FullDecomp`.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_E3A | 3aa30bb58b (README fix 355fe8e09f) | PASS on 229dc7cce7 (run 4) | 14 (all to agree_pdb) | coordinator landing it (started 14:38) |
| P4A_VFT2 | no kit | pre-screen only | 0 | VFT route done for scope drops (6, then 0); 18 + 1 on T3 family lines via E3A's T3_ADD |

- for_B.tsv gained 2 lines: the 3 TransferableVector vftables (P4B_STL2) and 0x01241D68 (2.5f datum).
- Open with the coordinator:
  - T3 strikes for alias1 / nf318 / nf321 of 0x006FECA0 / 0x006FF810, after the landing; nf321 0x006FECA0 was a `held` line, strike or pull;
  - softening the anonymous-namespace T3 wording;
  - the c32book one-line catalog-block gap (FINDINGS).

## Exact next step: P4A_E3B (coordinator, round 3)
- The next E3 classes by line count, 40 addresses at most. Leave out the CScriptThing family (MsgWho*, CreateExperienceOrb,
  ClearThingBestEnemyTarget) until its model is settled.
- Carry 0x00899C90 GetPlayerCreatureCombatMultiplier: ported and byte-EQ, lane source `$S/p4a/e3/new/*_00899c90.cpp`. Write its flags by
  hand and cite them in the README: c32book `flags` cannot read its one-line `Address = ...; Module = ...` catalog block. Check first
  whether that is still the only row blocked.
- CPhysicsForceModelBase (0x00850410): fold it only if 0x00850330's selection fix fits in one round in the same kit. 0x00850330
  defines ~CPhysicsCollisionPointsObject explicitly, NODUPLICATES; retail 0x00850280 / 0x00850330 / 0x00850410 are one TU. Options:
  a thin row, or HOME_FIX_NEXT.txt. Otherwise it stays on its T3 line.
  - Lane source `$S/p4a/vft2/new/00850410.cpp`: without STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE, so the list clear copy is 111 B and EQ.
  - Fixed test `$S/p4a/vft2/new/00850410_test.cpp`: a subclass, with the base vptr read in the collision-ctor stub. It PASSed linked with the row.
- Pool: `$S/p4a/e3/screen0.tsv`, the screen of the 141 untried addresses (address, class, selves, method, slots, header, PDB candidates).
  Remove the 12 pilot addresses closed in E3A and the 8 on T3. Candidates in line order:
  - CIEngine 0x00B232D0 / 0x00B23610 (two `?M@C` rows 0x00B23380 / 0x00B23390 need slot-index naming);
  - CEnvironment x3;
  - CMemoryAllocatorFixedSize x2;
  - CGroundNavigatorExternalInterface x2;
  - CEngineSimulationManager x2;
  - CAIStateGroup_TavernServer x2;
  - C3DMeshFileX* chunks (2 each);
  - then the singletons.
  - The `?M@C<addr>` rows read "no PDB" only because the screen had no method name. Resolve them by slot index against the header's virtual order.

## Route that worked (E3)
- Per row, only the self moves:
  - define the class header's opt-in (for example FABLE_RETAIL_<CLASS>_CLASS, CGAMESCRIPTTHING + _VIRTUALS + NSCRIPT);
  - delete the row-local `...Retail` struct or `...Methods` subclass;
  - rename `X::` in the definition;
  - write the full mangled `// Leaf:`;
  - keep the row's other local models (list the row in HDR_AS_HEAD.txt).
- Base calls go through the header class. If the binder's old callee spelling is a table line, carry a TABLE_CHANGES replace and a LEAFEQ map line.
- Same-TU register reuse is a sign of one TU: the callee's body must stay in the TU, so the callee row becomes an Option S thin row (0x007002A0).
- Tools in `$S/p4a/e3/`:
  - `screen0.py`;
  - `cmpall.sh LIST`, with lines `addr old_leaf new_leaf`: compiles HEAD and lane, compares the leaf COMDAT, runs vtgate2;
  - `gen_rm.py`, the generator example.
- Tools in `$S/p4a/vft2/`:
  - `cc.py ADDR SRC OBJ`, with catalog flags;
  - `cmpc.py`, COMDAT compare or symbol list;
  - `rdis.py`, retail disassembly;
  - `odis.py`, object COMDAT disassembly;
  - `slots.py` / `screen.py`, vftable slot owners;
  - `env.sh`.
- Kit assembly: copy P4A_E3A's control files. Dry run: `$S/p4a/dry/dry_check.sh KD OUT` with DRYREC. Gate: `$S/p4a/gate.sh KIT OUT`.

## Lessons (round 3)
- Before gating, diff the symbols each new object defines against HEAD's object, and grep the gained ones in self_symbols.tsv and the
  census. The CPhysicsForceModelBase fold cost 2 gate runs: a gained NEQ STLport copy, then a strong home of an implicit dtor.
- A compile plus vtgate2 pre-screen is not enough for a ctor port that pulls in member classes with destructors.
- Tests: an abstract class needs a test-only subclass. VC7.1 has no `__thiscall` function-pointer typedef (C4234 is an error under the
  test's /W3); call slots through a probe copy whose vptr is the captured table.
- The catalog has 57 one-line blocks that c32book `flags` / catalog_block cannot read.
- cl can hang on a header combination (CEventHitBy with NEntityEvents BASE_ORIGINAL_PASS26 + the CEventHitBase opt-in): 150 s and 500 s timeouts.
- Disk is tight (7 to 11 GB free); remove run directories when done.
