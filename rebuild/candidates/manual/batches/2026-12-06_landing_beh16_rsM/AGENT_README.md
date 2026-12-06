# runs/rsM (agent BEH16): 0x0051EAB0 CThingManager::PreparePrimitivesForEngine onto engine/CThingManager.h (PRIORITY beh16)
- Port (R522-7). Every row-local model is gone: CThingManager (engine/CThingManager.h: FABLE_RETAIL_CTHINGMANAGER for the member,
  _ADDDEADLIST for `void RemoveFromRenderList(CThing&)`, _ADDTORENDERLIST for the typed ThingLList RenderList +0x84; World +0x24 is the
  CWorld& member), CThing (engine/CThing.h: RenderListNext +0x80, IsDead() on the +0x91 bit 0, ORIGINAL_VTABLE slot 36
  DrawPreparePrimitivesForRendering, IsRenderedThisFrame QBE (_MOREACCESS), IsAffectedByBulletTime QBE (_STATEACCESS)), CWorld
  (GetBulletTimeManager, FableWin inline), CBulletTimeManager (_INTERPOLATE: inline IsBulletTimeActive = Override +0x0C then the map's
  node count +4, as the 0x007EA2F0 precedent; ConvertInterpolateToBulletTimeInterpolate 0x004C6010), CCamera (copy ctor 0x0049D380 via
  FABLE_RETAIL_CCAMERA_CTORS), CEnginePrimitivePrepareInfo (default form) and CInterpolationInfo.
- The callee now binds the PDB spelling ?RemoveFromRenderList@CThingManager@@QAEXAAVCThing@@@Z (Ego_r 0x00527F20 / FableWin 0x01D40AE0;
  landed 0x0051E000, already in reloc_bindings with witness 0x004C9B80); the row-local `CThing*` second spelling is gone, so the derived
  `add ?RemoveFromRenderList@CThingManager@@QAEXPAVCThing@@@Z` line (rs44 HAND_TABLE_CHANGES_not_applied.tsv) is no longer wanted:
  no TABLE_CHANGES.
- No header change (graded with an empty overlay). The default CEnginePrimitivePrepareInfo keeps Interpolate opaque
  (`unsigned char[0x34]`), so the row views the copy's interpolation as engine/CInterpolationInfo.h's class through a reinterpret_cast
  (HEADER_REQUESTS line 1 asks the header owner for a typed, non-const Interpolate opt-in; the cast is byte-neutral).
- Grades: strict headers + strict leaf RELOCATION_MATCH PASS (logs/vland_new_strict.log); the HEAD test is self-contained and unchanged.
  Bytes EQ 276 on the first draft. xcheck: every relocation symbol in a PDB set and bound to its landed definer (0x0049D380, 0x004C6010,
  0x004C78F0, 0x004C9920, 0x0051E000) except the global g_LatchForceResendPrimitives 0x013B8A14 (unchanged from HEAD; no PDB name found
  for it in the three sets, already in descriptive_names.tsv).
- Gates: pk_all 0 NEQ (EQ 1, NOADDR 5 = inline helpers IsDead, GetBulletTimeManager, the implicit CEnginePrimitivePrepareInfo copy ctor,
  two STLport empty(); IsBulletTimeActive EQ); vtgate2 GATE2 OK (no ??_7 emitted); trksim: no status move (EXPECTED_MOVES header only);
  land_check pre: claim-only FAIL (logs/land_check_pre.log), the no-claim copy PASSes every stage (logs/land_check_pre_noclaim.log).
- Note (not changed): the unused local declarations `void RemoveFromRenderList(CThing* thing);` in 0x0051ECC0 / 0x0051EC50's local
  CThingManager models are never called (no relocation); they are left for those rows' own ports.
