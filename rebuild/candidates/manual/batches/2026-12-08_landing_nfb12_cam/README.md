# Landing nfb12_cam (2026-12-08): account B's acctB_b12b14 (CGameCameraManager / NCameraModes names)

Agent NFB12 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB12.md`), coordinator account A. Agent README: AGENT_README.md (the per-row table).

## Rows (10 A rows; B's 0x0069A2A0 is not edited)
- **0x0069A990 / 0x0069B790:** they now call `?UpdateTransitions@CGameCameraManager@@AAEXXZ`, B's self of 0x0069A2A0. The RefreshMode / UpdateMode
  stand-in lines are deleted.
- **0x0069E3D0 / 0x0069E460 / 0x0069E5D0:** selves are SwitchIntoScriptedControl / SwitchIntoTrackMode / SwitchIntoFixedPointMode (FableWin, one PDB),
  on 0x0069A2A0's header set. The descriptive lines for 0x0069E460 / 0x0069E5D0 are removed.
- **0x0069E730:** `??_GCDead@NCameraModes@@UAEPAXI@Z` (Ego_r + FableWin).
- **0x0087B6F0:** `?OnInitLeaf@CFixedDolly@NCameraModes@@UAEXXZ`.
- **0x0087BD20:** `?UpdateDesiredPos@CDead@NCameraModes@@UAEXAAVC3DVector@@@Z`.
- **0x0069DF80 / 0x0056E330:** the CTrack / CSnapToPoint ctors now carry their PDB signatures.
- **Grades:** 9 RELOCATION_MATCH and 1 MATCH (0x0087BD20).
  - Strict now passes for 6 rows (0 at HEAD).
  - The other three non-MATCH rows stay HEADER_POLICY, as at HEAD.
- **Headers:** none changed. The rows use existing macros only.

## Tables and queues
- **TABLE_CHANGES:** 9 deletes and 1 add (UpdateTransitions).
- **HAND_TABLE_CHANGES:** 2 rewitness lines (Destroy_0056c0f0 -> 0x00636E90; g_CameraModeDef -> 0x00699A50), applied by a hook after land.
- **Derived slot adds (HP26):** 27 derived; 4 applied, being those whose symbol equals the target's self (DERIVED_apply.tsv).
  - The other 23 are skipped (DERIVED_skipped.tsv): 21 targets have no self yet, and 2 are `??_E` lines against `??_G` / made-up selves.
- **T3:** the coordinator pulled nf289 0x0069dfe0 (T3_PULL_coord.tsv). 0x0069E3D0 is ported, and the CCameraMode_0069dfe0 stand-in token is
  deleted with it.
  - nf313 0x0084E420 stays open: its 0x0056E330 clause is resolved by this run, but the 0x00636E90 / 0x00699970 / 0x00879620 binders are not.

## Held (drafts in held/, both RELOCATION_MATCH)
- 0x00697E20 SetCameraMode: T3 nf314.
- 0x0069C2F0 Reset: T3 nf295.
- Both wait on ports of the stand-in binders 0x00698D10 / 0x00699970 / 0x00698F50.

## Gates
- pre PASS; lander 10 landed / 0 held.
- Tracker: exactly the 9 expected moves (agree_pdb 34,248), including B's 0x0069A2A0 split_fixable -> agree_pdb.
- pk_all OK; re-witness 13 / 13; post PASS.

## For B (AGENT_RULINGS.tsv)
- **R-NFB12-2:** the R3 debt between B's 0x0069A2A0 and A's 0x0069E2E0 (the strong getters) needs B's row edited.
- **R-NFB12-3:** B's `??_GCDead` copy calls `??1CDead`, which is defined nowhere. Ours and retail call `??1CCameraPointModeBase` (0x0056E2D0). The fix
  is in B's row.
