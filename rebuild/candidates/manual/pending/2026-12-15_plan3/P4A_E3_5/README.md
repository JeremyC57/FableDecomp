# PLAN5 kit P4A_E3_5: four RTTI vftable members, CTCPhysicsBase::ConstructFromParams and two callee respells, three declaration opt-ins, 6 tracker moves

PLAN5 agent A, round 21 (2026-12-17). E3 (rtti_emit_member) rows plus the B6b self 0x006AF700 (coordinator ruling: no claim needed,
the retail branch of engine/CTCPhysicsBase.h already declares the member).
- New opt-ins under the round-21 standing grant (guarded, add-only, off by default; declarations only, no layout change, no new slot):
  - engine/C3DMesh2.h FABLE_RETAIL_C3DMESH2_CANRELOCATEDATA: the CanRelocateData(long) const override (with HELPERPOINTS), placed last in
    the class so the inline FABLE_RETAIL_ASSERTs above keep their __LINE__ (gate run g2: two C3DAnimationBuilder includers differed).
  - engine/CLevelLoader.h FABLE_RETAIL_CLEVELLOADER_SUSPENDABLEPROCESS: the protected SuspendableProcess override and the
    descriptive-named ProcessHoverAnimQueue (0x006C2710, already in descriptive_names.tsv) it tail-jumps to.
  - engine/CEngineInternalPrimitiveBase.h FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS: the protected
    SetFadeDistanceWithGamePrimitiveDefaults(float) (0x00B8FD40), ATTACHED branch (coordinator ruling for 0x00BB6980).
- F1-H1: CanRelocateData overrides CMovableResource slot 2, SuspendableProcess overrides CASuspendableProcess slot 4; the retail RTTI
  vftable of each class holds the row's address at that slot (E3 records). No landed vftable emitter compiles the new opt-ins.
- 0x00AAEAB0 C3DAnimFileTimingEventChunk::GetChunkDescription has no engine header: the const virtual on a minimal local polymorphic model.
- 0x00BB6980 CEngineInternalPrimitiveWeatherMask::Update has no engine header: a local model derived from the engine
  CEngineInternalPrimitiveBase (ATTACHED), its own members at the Ego_r.pdb names and offsets (BSphere +0x48, BBox +0x58, InvTransform
  +0x70, Scale +0xA0, Flags +0xA4), reading engine/CEnginePrimitiveWeatherMask.h.
- Callee respells (TABLE_CHANGES.tsv, LEAFEQ map pairs): 0x006C27D0's jump target _ForwardTarget_006c2710 ->
  ?ProcessHoverAnimQueue@CLevelLoader@@QAEXXZ (0x006C2710 moves split_unknown -> agree_descriptive: this was its only stray binder);
  0x00BB6980's call ?Method@C@@QAEXH@Z -> ?SetFadeDistanceWithGamePrimitiveDefaults@CEngineInternalPrimitiveBase@@IAEXM@Z (0x00B8FD40's
  B5 record keeps its other per-class stand-in binders, so it stays split_fixable).
- Lane check: every leaf byte- and relocation-equal under the map (cmpc BYTES EQ), vtgate2 GATE2 OK on every new object.

- **Queue subject:** `land: P4A_E3_5, five virtual members take their PDB names (three behind declaration opt-ins), two callee bindings respelled, 6 tracker moves (PLAN5 kit P4A_E3_5)`
- **Body:** `Rows 0x00A8CA00 (C3DMesh2::CanRelocateData), 0x00AAEAB0 (C3DAnimFileTimingEventChunk::GetChunkDescription), 0x006C27D0 (CLevelLoader::SuspendableProcess), 0x00BB6980 (CEngineInternalPrimitiveWeatherMask::Update) and 0x006AF700 (CTCPhysicsBase::ConstructFromParams) define their PDB-named virtual members on the engine headers or minimal local models; three new guarded, off-by-default declaration opt-ins (C3DMesh2, CLevelLoader, CEngineInternalPrimitiveBase). SuspendableProcess now binds its jump target under 0x006C2710's landed descriptive name and WeatherMask::Update binds SetFadeDistanceWithGamePrimitiveDefaults by its PDB spelling (two table lines replaced). Every leaf byte- and relocation-equal under the map (LEAFEQ).`

Gated on fc3ef41861; the last line of `logs/land_check.log` is `KIT_P4A_E3_5_GATES_PASS` (run g3). 4b: 247 includers, 3 differ (kit rows
only). Step 8: moves 6 expected 6.

## Gate history
- g1: 3b census, text hit `?U@C@@QAEXAAUP@@K@Z` in the three other primitive Update rows' own stand-ins (RESIDUAL_OK).
- g2: 4b, the C3DMesh2 opt-in sat above inline FABLE_RETAIL_ASSERTs (`__LINE__`), so two C3DAnimationBuilder includers (0x00AB1CC0,
  0x00AB2520) differed; the block now sits last in the class.

## Tracker moves: 6
- rtti_identified -> agree_pdb: 0x00A8CA00, 0x00AAEAB0, 0x006C27D0, 0x00BB6980.
- split_fixable -> agree_pdb: 0x006AF700.
- split_unknown -> agree_descriptive: 0x006C2710.

## Repo files outside FILES.tsv
None.
