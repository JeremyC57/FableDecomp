# runs/uPW (agent BEH34, 2026-12-07): 0x006AD9D0 CThingPlayerCreature::WorldUpdate full port (uUA debt) -- READY (stands on HEAD alone)

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x006AD9D0 | `?WorldUpdate@CThingPlayerCreature@@UAE_NXZ` (self unchanged): every row-local model (C3DVector stand-ins, CVectorMap, CTCLook, CTCWeaponTrail, packed CThingPhysical / CThingCreatureBase / CThingPlayerCreature) replaced by the shared headers, the 0x00834760 (BEH32 uUA) form | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test) on the first compile |

Headers: CThingPlayerCreature.h add-only opt-in `FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATE` (BEH's engine/CThing*.h set): `virtual bool WorldUpdate();`
(Ego_r 0x0054B1C0 + FableWin 0x01DEDEA0 `?WorldUpdate@CThingPlayerCreature@@UAE_NXZ`, the slot-19 override) and the public `UpdatePlayerControl()` (Ego_r 0x0054AC40 +
FableWin 0x01DEDFE0 `?UpdatePlayerControl@CThingPlayerCreature@@QAEXXZ`, landed 0x006AD970); declarations only, at the class end. hdrcheck2: default and all 28 macro
checks `=same` (logs/hdrcheck2.txt); includer proof 344 / 344 SAME (logs/incproof_pp.txt). Diff: logs/CThingPlayerCreature.h.diff.
Reused read-only: CThingCreatureBase.h `_WORLDUPDATE` / `_UPDATEANIMATION` / `_UPDATEACTION` (+0x15D bit 1 = UpdateMovementVectorThisFrame), CThingPhysical.h
`_PEEKLASTPOS`, CThing.h `_GETTC_EXPANDED` (GetTC(TCI_LOOK / TCI_WEAPON_TRAIL, &tc)), CTCLook.h (needs `FABLE_RETAIL_C3DVECTOR` / `_NOT_EQUAL`, `_CTCPHYSICSBASE`,
`_CLOOKDEF` for its inline bodies), CTCWeaponTrail.h `_UPDATEWEAPONTRAILS`.
Checks: pk EQ=3 NEQ=0 NOADDR=12; GATE2 OK; relocation symbols: the one `??` is the existing LowerBound 0x0040F020 binding (w 0x00635080). land_check pre (no-claim) PASS.
Tables: none; the four reloc_bindings lines this row witnesses (PeekLastPos, UpdatePlayerControl, UpdateWeaponTrails, CThingCreatureBase::WorldUpdate)
are still emitted: relocdiff HEAD v new object = 9 same, 0 HEAD-only, 0 new-only. No ??_7 in the object (no slot derive). EXPECTED_MOVES: none.
