# PLAN5 kit P4A_E3_4: nine RTTI vftable members defined on their engine headers, six guarded declaration opt-ins, 9 tracker moves

PLAN5 agent A, round 21 (2026-12-17). E3 (rtti_emit_member): the engine-primitive bounding / accessor rows plus three one-line members
(CEngineDef, CTCSpotLight, CAIStateGroup_HoverHornetQueen). Each row drops its stand-in local model and defines the member on the
engine header class, with the define prefix of a landed sibling row of the same class. Header opt-ins under the round-21 standing grant
(guarded, add-only, off by default; the classes' units are in agent A's lists; no other lane holds these headers).
- New opt-ins (virtual override declarations only, no layout change, no new slot):
  - engine/CEngineInternalPrimitiveRepeatedStaticMesh.h FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_BOUNDS: GetBoundingBoxWorldSpace.
  - engine/CEngineInternalPrimitiveRepeatedZSprite.h FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_BOUNDS: GetBoundingBoxWorldSpace.
  - engine/CEngineInternalPrimitiveMeshBase.h FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETBOUNDINGSPHERERADIUSWORLDSPACE: the virtual bool overload.
  - engine/CEngineDef.h FABLE_RETAIL_CENGINEDEF_GETSIZEOFCLASS: GetSizeofClass.
  - engine/CTCSpotLight.h FABLE_RETAIL_CTCSPOTLIGHT_ONAPPEARANCECLEAR: OnAppearanceClear (its nine plain FABLE_STATIC_ASSERT lines below
    the block are pinned with FABLE_STATIC_ASSERT_AT(old line), so no includer's __LINE__ typedef moves).
  - engine/CAIStateGroup_HoverHornetQueen.h FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ISTIMINGCRITICAL: IsTimingCritical (public, as UBE).
- F1-H1: each declaration overrides a virtual the base chain already declares in the branch the row compiles
  (CEngineInternalPrimitiveBase _ATTACHED: GetBoundingBoxWorldSpace, GetBoundingSphereRadiusWorldSpace(float&); CDefClassBase slot 20
  GetSizeofClass; NGraphicAppearance::CAGraphicAppearanceComponent OnAppearanceClear; CAIStateGroupBase slot 7 IsTimingCritical). The retail
  RTTI vftable of each class holds the row's address at that slot (E3 records), so there is no new slot. The opt-ins are new and off by
  default: no landed vftable emitter compiles them.
- No header edit: 0x00B8FD90 (CEngineInternalPrimitiveBase.h _ATTACHED declares AddChildPrimitive), 0x00BA80E0 (CEngineInternalPrimitiveStaticMesh.h
  declares PeekRenderInfoMeshBase), 0x00BBBE10 (CEngineInternalPrimitiveParticleGroup.h _RTTI_SLOTS declares GetBoundingSphereWorldSpace).
- Lane check before the gate: every leaf is byte- and relocation-equal to HEAD's stand-in (cmpc BYTES EQ), no new undefined symbol,
  vtgate2 GATE2 OK on every new object. No table line changes (the stand-in bodies call nothing).

- **Queue subject:** `land: P4A_E3_4, nine vftable members are defined on their engine headers under their PDB names behind six declaration opt-ins, 9 tracker moves (PLAN5 kit P4A_E3_4)`
- **Body:** `Rows 0x00B8FD90 (CEngineInternalPrimitiveBase::AddChildPrimitive), 0x00B98D70 / 0x00BAA430 (CEngineInternalPrimitiveRepeatedStaticMesh / RepeatedZSprite::GetBoundingBoxWorldSpace), 0x00BA8010 (CEngineInternalPrimitiveMeshBase::GetBoundingSphereRadiusWorldSpace), 0x00BA80E0 (CEngineInternalPrimitiveStaticMesh::PeekRenderInfoMeshBase), 0x00BBBE10 (CEngineInternalPrimitiveParticleGroup::GetBoundingSphereWorldSpace), 0x00433FD0 (CEngineDef::GetSizeofClass), 0x00731AA0 (CTCSpotLight::OnAppearanceClear) and 0x0090313B (CAIStateGroup_HoverHornetQueen::IsTimingCritical) drop their stand-in local models and define the PDB-named virtual member on the engine header class; six new guarded, off-by-default override declarations (no new slot). Every leaf byte- and relocation-equal (LEAFEQ); no table line changes.`

Gated on 59766a49ad; the last line of `logs/land_check.log` is `KIT_P4A_E3_4_GATES_PASS` (run g2). 4b: 1443 includers via 31 headers, 6 differ (kit rows only). Step 8: moves 9 expected 9.

## Gate history
- g1: 3b census, two text hits (RESIDUAL_OK): `?Get@T@@QAEHXZ` in eight other rows' own gap-scan stand-ins, `?GetR@...` in 0x00BA8010's self-contained host test.

## Tracker moves: 9 (all rtti_identified -> agree_pdb)
0x00433FD0, 0x00731AA0, 0x0090313B, 0x00B8FD90, 0x00B98D70, 0x00BA8010, 0x00BA80E0, 0x00BAA430, 0x00BBBE10 (names in DECISIONS.tsv).

## Repo files outside FILES.tsv
None.

## LEFT
- E3 engine-primitive Update rows 0x00B9E570, 0x00BD2B70 (shared row), 0x00BD2D50: callees are CEngineInternalPrimitiveMorphInfo members
  (0x00BECBA0 InitialiseCompositeSurfaces, 0x00BECDE0 InitialiseTextureDecals, 0x00BEBE90 a stand-in CKeyedBuffer::Assign with no PDB name)
  whose parameter types are not in the headers, plus the animated-mesh bases; 0x00BB6980 (WeatherMask::Update) needs a protected
  SetFadeDistanceWithGamePrimitiveDefaults declaration on CEngineInternalPrimitiveBase.h and the CEnginePrimitiveWeatherMask fields.
- Riders not taken (no evidence in hand): F2d 0x0042A5F3 / 0x0042A665 / 0x0045095D (CEngineInternalPrimitiveMeshBase helpers), 0x00731BF0 (CTCSpotLight, t3).
