# Plan 3 kit N1_IDA: six callers of CCamera::GetFOV and CTCPerceiveThing::IsPlayerLineOfSight bind them by their PDB names

Staged and gated; nothing landed. PLAN3 N1 round 3, item 1 (the K06 identity kits with rulings): 0x00744830 and 0x00A0BEB0. At both
addresses the self is right and the binders named the byte-identical or offset-neighbour function. Each binder now names the function its
retail call reaches.
- 6 landed rows change (sources and tests), in place on the local models they already carry (all 6 are HDR_AS_HEAD; no model added, no
  header touched). Proof: OBJEQ_RENAME 6 / 6 (one map line each).
- No self changes. `reloc_bindings.tsv`: 2 deletes (every binder of the old spelling at that target is respelt; the PDB spellings are
  already in the table).
- Tracker: 2 moves split_pdb_multi -> agree_pdb (0x00744830, 0x00A0BEB0) == EXPECTED_MOVES.
- Step 3c: self_symbols multi stays at 1,032 (no self changes); widened or new 0.
- Gated on origin/FullDecomp e95e63482d (`logs/GATED_AT.txt`); the run ends with `KIT_N1_IDA_GATES_PASS`.

| target | binders (was -> now) | evidence for the target's name |
|---|---|---|
| 0x00744830 `?IsPlayerLineOfSight@CTCPerceiveThing@@QBE_NXZ` | 0x0090F290 CAIStateGroup_MinionHasInformation::CreatureWantsPlayersAttention, 0x009357F0 CAIStateGroup_MinionFaceHero::Update: `IsPlayerExtendedLineOfSight` -> `IsPlayerLineOfSight` | retail 0x00744830 tests `[edi+0x2D]`, 0x00744870 (self IsPlayerExtendedLineOfSight) tests +0x2E = Ego_r CTCPerceiveThing +45 LineOfSight / +46 ExtendedLineOfSight; Ego_r tc_perceive_thing.obj procs 21 / 22 (0x007572F0 / 0x00757330) and FableWin procs 33 / 34 in that order; FableWin's CreatureWantsPlayersAttention and MinionFaceHero::Update both call `?IsPlayerLineOfSight@CTCPerceiveThing@@QBE_NXZ` |
| 0x00A0BEB0 `?GetFOV@CCamera@@QBEMXZ` | 0x0087BBF0 NCameraModes::CScriptedControl::OnDie, 0x0087BA30 CScriptedControl::GetDefaultFOV, 0x00487180 CPlayer::GetFreeCamera, 0x0075E3F0 CTCCameraPointScriptedSpline::EditUpdateResetSelected: `GetHorizontalFOV` -> `GetFOV` | retail 0x00A0BE80 +0x28 / BE90 +0x2C / BEA0 +0x30 / BEB0 +0x2C = Ego_r lib_camera.obj procs 2-5 GetFOVFlags / GetHorizontalFOV / GetVerticalFOV / GetFOV (FableWin procs 11 / 13 keep the same order); BE90 and BEB0 are identical, so the order decides (the ruled order-only case, with unique-bodied neighbours +0x28 / +0x30 on both sides); FableWin's OnDie, GetDefaultFOV, GetFreeCamera and EditUpdateResetSelected all call `?GetFOV@CCamera@@QBEMXZ` |

**The losing names have their own retail addresses.** `IsPlayerExtendedLineOfSight` is 0x00744870 (landed self) and
`GetHorizontalFOV` is 0x00A0BE90 (landed self, binders 0x00487570 and 0x00B314E0 untouched). Neither is a forwarder: FableWin's
IsPlayerExtendedLineOfSight calls IsThingExtendedLineOfSight and GetHorizontalFOV reads +0x2C itself, so no binder is right by inlining.

The binder set is the object census (census cache at e95e63482d), not the table witnesses: `reloc_bindings.tsv` lists one witness per
pair, and the census found the four FOV binders and the two line-of-sight binders. Residual census after the kit: 0.

## Rows at or above 0x00840000
0x0087BA30, 0x0087BBF0, 0x0090F290, 0x009357F0. The identity family is N1's cross-range family, and 0x0087BBF0 / 0x0090F290 are the
named identity binders. None is in a pending S2_* kit: 0x009357F0 was in S2_SW1, which has landed (3579aad300), and the kit is built
on that text.

## Route
`respell_batch.py prep/build` (`KIT.tsv`), with hand edits of the declaration and call in each row's own local model, the matching test
stubs, and the callee comments. File names are unchanged.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 11 sources / tests, 0 gained warnings (6 rows HDR_AS_HEAD) |
| 3c one name, one address | 1,032 -> 1,032, widened or new 0 |
| residual census | 0 |
| regrade | 6 / 6 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 object with a vftable, OK |
| 6b | 0 clashes, 0 new selves |
| rename equality | OBJEQ_RENAME PASS 6 / 6 |
| owner link (7b) | 0 LNK2005 gained |
| tracker | 2 moves == EXPECTED_MOVES |

## T3
No T3 line is struck or added. The six rows keep their local CCamera / CTCPerceiveThing models (HDR_AS_HEAD at HEAD); porting them
onto `engine/CCamera.h` / `engine/CTCPerceiveThing.h` is header-port work.

## Landing
Independent of the other pending kits (no shared file).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_IDA \
      "land: six callers of CCamera::GetFOV and CTCPerceiveThing::IsPlayerLineOfSight bind them by their PDB names instead of the neighbouring getters (PLAN3 kit N1_IDA)" \
      "PLAN3 N1 N1_IDA: 6 binder respells in place, OBJEQ_RENAME 6 / 6, 2 table deletes, 2 tracker moves to agree_pdb."
