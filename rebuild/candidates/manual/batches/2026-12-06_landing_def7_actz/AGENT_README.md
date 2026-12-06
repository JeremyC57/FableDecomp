# runs/actz (agent DEF7, 2026-12-06): 0x00842460 CCreatureAction_ActivateZTarget ctor onto the PDB reference form (NAME_FIXES_QUEUE PRIORITY def9)

land_scripted run dir, 1 row, worktree wt_DEF7 64f2559611. Unblocks 0x0062AE50 CWorld::EAControlledCreatureZTarget (BEST AFTER).

| row | old self | new self | sources |
|---|---|---|---|
| 00842460 | ??0CCreatureAction_ActivateZTarget@@QAE@PAVCThingCreatureBase@@@Z (pointer form, local model) | ??0CCreatureAction_ActivateZTarget@@QAE@AAVCThingCreatureBase@@@Z | Ego_r.pdb + FableWin.pdb (public, reference) |

- **Form:** the shared engine/CCreatureAction_ActivateZTarget.h virtual model (NF327, the landed Clone 0x0084C010's) with a new add-only opt-in
  FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_CTOR (declaration only; headers/engine/), the base CCreatureActionBase SOUNDCTOR opt-in; precedent form:
  landed 0x008546C0 CCreatureAction_SpiritAttack ctor. The HEAD row's local CSoundPair / CCreatureActionBase models (SHARED_HEADER_AVAILABLE x3,
  strict HEADER_POLICY) and its stand-in `v00` vftable slot are gone. The VIRTUAL_MODEL's unpinned size assert moved 5 lines: pinned
  (FABLE_STATIC_ASSERT_AT(24, ...)).
- **Header (evidence/hdrcheck2.txt):** CHANGED engine/CCreatureAction_ActivateZTarget.h default=same, every pre-existing macro =same (incl.
  _VIRTUAL_MODEL). BEH-set header, coordinator grant 2026-12-06 (BRIEF_DEF7).
- **Grades:** HEAD ns RELOCATION_MATCH (3 WARN SHARED_HEADER_AVAILABLE), strict HEADER_POLICY; new ns + strict RELOCATION_MATCH PASS, no WARN.
- **Ruling 9 (evidence/VTGATE.txt):** ??_7CCreatureAction_ActivateZTarget 70 slots, 0 unbound; vtcheck v retail 0x012738EC: 0 mismatch, slot 0 ??_E
  = the landed ??_G 0x0084AAA0 (PDB spelling). The test model's stand-in `v00` virtuals were replaced by a virtual dtor (tests/), 0 unbound.
- **pk_all --leaf:** HEAD / new 0 NEQ; gained ??_GCCreatureAction_ActivateZTarget EQ at 0x0084AAA0 (landed under that spelling); ??0CSoundPair NOADDR.
- **Census:** no other landed source or table line spells the pointer form (the CWorld caller 0x0062AE50 is unlanded). **Table:** no change.
- **Include closure / ppcheck:** only the overlay header differs from the repo (after BEH9's landing); its two landed includers (0x0084C010,
  0x0084AAA0) preprocess identically with and without the overlay (clang -E -P md5). Tracker: not measured (EXPECTED_MOVES asserts none).
- **land_check pre:** PASS (evidence/land_check_pre.md).
