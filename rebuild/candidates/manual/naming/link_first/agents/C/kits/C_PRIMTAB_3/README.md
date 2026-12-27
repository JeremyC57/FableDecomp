# C_PRIMTAB_3: engine primitives write whole class tables, 57 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

57 rows. 23 functions take another name; the others keep theirs and only call by better names. Shared headers: 19 edited, 4 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PRIMTAB_3.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00B31FE0 | `void T::Run(void)` | `void CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh(CEnginePrimitiveHandle const &, NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B32F70 | `CEnginePrimitiveHandle CEnginePrimitiveRenderer::AddRepeatedStaticMesh(CAddMeshDesc con...` | `CEnginePrimitiveHandle CEnginePrimitiveRenderer::AddRepeatedStaticMesh(NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B32FF0 | `CResult COuter::CPredicate_And_Build(CIsThingAlive *)` | `CEnginePrimitiveHandle CEnginePrimitiveRenderer::AddRepeatedZSprite(NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B94D30 | `void CEngineScene::AddPrimitive(CEngineInternalPrimitiveBase *, unsigned long)` | `void CEngineScene::AddPrimitive(CEngineInternalPrimitiveBase &, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B98D50 | `char CEngineInternalPrimitiveRepeatedStaticMesh_GetBoundingBoxTransform(char *, int, vo...` | `bool CEngineInternalPrimitiveRepeatedStaticMesh::GetBoundingBoxTransform(CMatrix3x4 &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B98DE0 | `void CEngineInternalPrimitiveRepeatedStaticMesh_Methods::CollectStats(StatMap &, int, u...` | `void CEngineInternalPrimitiveRepeatedStaticMesh::CollectStats(std::map<unsigned long, unsigned long, std::less<unsigned long>> &, EEnginePrimitiveStatIndex, unsigned l...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B991D0 | `void CEnginePrimitiveManagerRepeatedStaticMeshes_Methods::UpdateRepeatedStaticMesh(CEng...` | `void CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh(CEnginePrimitiveHandle const &, NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc co...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B99BB0 | `bool IsInsideFrustum(CEngineInternalPrimitiveRepeatedStaticMesh *, int, CEngineCamera c...` | `bool CEngineInternalPrimitiveRepeatedStaticMesh::IsInsideFrustum(CEngineCamera const &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B9AB30 | `CEnginePrimitiveHandleNative CEnginePrimitiveManagerRepeatedStaticMeshesMethods::Create...` | `CEnginePrimitiveHandle CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh(NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B9C710 | `void * CEngineInternalPrimitiveRepeatedStaticMesh::ScalarDeletingDestructor(unsigned int)` | `void * CEngineInternalPrimitiveRepeatedStaticMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BA80F0 | `void * CEngineInternalPrimitiveStaticMesh::ScalarDeletingDestructor(unsigned int)` | `void * CEngineInternalPrimitiveStaticMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BA81B0 | `void * CEngineSubPrimitiveText_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * CEngineInternalPrimitive2DStaticMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BA8210 | `void * CEngineInternalPrimitiveStaticMeshFromFile::ScalarDeletingDestructor(unsigned int)` | `void * CEngineInternalPrimitiveStaticMeshFromFile::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BAA380 | `void * CMeshBaseWithStrip_00baa380::`scalar deleting dtor'(unsigned int)` | `void * CEngineInternalPrimitiveMorphedStaticMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BABA70 | `CEnginePrimitiveHandleNative CEnginePrimitiveManagerRepeatedZSpritesMethods::CreatePrim...` | `CEnginePrimitiveHandle CEnginePrimitiveManagerRepeatedZSprites::AddRepeatedZSprite(NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BAC6E0 | `void * CEngineInternalPrimitiveRepeatedZSprite::ScalarDeletingDestructor(unsigned int)` | `void * CEngineInternalPrimitiveRepeatedZSprite::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BACDD0 | `void AllocatorConsValPairMorphE::Construct(void)` | `void CEnginePrimitiveManager::AddPrimitive(CEngineInternalPrimitiveBase &, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BC67D0 | `void * CEngineInternalPrimitiveGroup_CompositeScalarDeletingDestructor(void *, int, uns...` | `void * CEngineInternalPrimitiveGroup::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD94C0 | `void * CEngineInternalPrimitiveAnimatedMesh_scalar_deleting_destructor(CEngineInternalP...` | `void * CEngineInternalPrimitiveAnimatedMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD96F0 | `void * CEngineInternalPrimitive2DAnimatedMesh_scalar_deleting_destructor(CEngineInterna...` | `void * CEngineInternalPrimitive2DAnimatedMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD9920 | `void * CEngineInternalPrimitiveAnimatedMeshFromFile_scalar_deleting_destructor(CEngineI...` | `void * CEngineInternalPrimitiveAnimatedMeshFromFile::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD9A40 | `void * CEngineSubPrimitiveText_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * CEngineInternalPrimitiveMorphedAnimatedMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BD9A70 | `void * CEngineSubPrimitiveText_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * CEngineInternalPrimitive2DMorphedAnimatedMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004C2E90 | `C3DAnimationInterpolator::~C3DAnimationInterpolator(void)` | 0x00BD9250 |
| 0x00ADEBC0 | `void C3DBoundingBox::CalculateMatrix(CMatrix3x4 &) const` | 0x00B98D50 |
| 0x00B8FF00 | `CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long, unsigned long)` | 0x00B9AB30, 0x00BABA70 |
| 0x00B93B30 | `void CEngineSceneMap::AddPrimitive(CEngineInternalPrimitiveBase &, C2DVector const &, float)` | 0x00B94D30 |
| 0x00B9C660 | `CEngineInternalPrimitiveOcclusionBase::~CEngineInternalPrimitiveOcclusionBase(void)` | 0x00B9C710, 0x00BAC6E0, 0x00BACD50 |
| 0x00BAA2B0 | `CEngineInternalPrimitiveMorphInfo::~CEngineInternalPrimitiveMorphInfo(void)` | 0x00BD9A40, 0x00BD9A70 |
| 0x00BD8A10 | `void std::_Rb_tree<unsigned long, std::pair<unsigned long const, CArray<C3DVector>>, std::_Select1st<std::pair<unsign...` | 0x00BD9250 |
| 0x00BD9250 | `CEngineInternalPrimitiveAnimatedMesh::~CEngineInternalPrimitiveAnimatedMesh(void)` | 0x00BD94C0, 0x00BD96F0, 0x00BD9920, 0x00BD9A40, 0x00BD9A70 |
| 0x00BEBC50 | `CEngineInternalPrimitiveMeshBase::~CEngineInternalPrimitiveMeshBase(void)` | 0x00BA80F0, 0x00BA8210 |
| 0x00BEC680 | `void CEngineInternalPrimitiveMeshBase::CollectStats(C3DMeshInfo const &, std::map<unsigned long, unsigned long, std::...` | 0x00B98DE0 |
| 0x0122F598 | `const CEnginePrimitiveHandle::`vftable'` | 0x00B9AB30, 0x00BABA70 |
| 0x012A3F4C | `const CEngineInternalPrimitiveRepeatedStaticMesh::`vftable'` | 0x00B9AB30 |
| 0x012A524C | `const CEngineInternalPrimitiveRepeatedZSprite::`vftable'` | 0x00BABA70 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00B32FF0 GFPredicateAnd<NScript::CPredicate_And<NScript::CPredicate_And<NScript::CPredicate_And<NScript::CIsThingAlive,NScript::CIsThingAlive>,NScript::CIsThingAlive>,NScript::CIsThingAlive>,NScript -> CEnginePrimitiveRenderer, 0x00BACDD0 std -> CEnginePrimitiveManager, 0x00BAA380 CMeshBaseWithStrip_00baa380 -> CEngineInternalPrimitiveMorphedStaticMesh.

**Not a plain rename.** These rows were landed with small local classes, or with a deleting destructor under a made-up name in slot 0. A call through a missing slot would read the bytes behind the table. The kit has 57 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F598 | `CEnginePrimitiveHandle` | 1 | 1 | 0, 1 | 1 | 0 | 0x00B32F70 0x00B32FF0 0x00B3ACF0 0x00B9AB30 0x00B9C710 0x00BA0FC0 0x00BABA70 |
| 0x01231710 | `CBaseClass` | 1 | 1 | 0 | 1 | 0 | 0x00B9AB30 0x00B9C710 0x00BA0FC0 0x00BABA70 |
| 0x012354D0 | `CIVCountedPointeeBase` | 2 | 1, 2 | 0, 1 | 2 | 0 | 17 rows |
| 0x0123981C | `C3DPositionInterpolator` | 1 | 1, 2 | 0, 1 | 1 | 0 | 14 rows |
| 0x01239824 | `C3DOrientationInterpolator` | 1 | 1, 2 | 0, 1 | 1 | 0 | 16 rows |
| 0x01239838 | `C3DAnimationBlendState` | 1 | 1, 2 | 1, 2 | 1 | 0 | 15 rows |
| 0x01239840 | `C3DAnimationInterpolator` | 1 | 1, 2 | 0, 1, 2 | 1 | 0 | 14 rows |
| 0x012A212C | `CEngineInternalPrimitiveLight` | 29 | 1 | 1 | 29 | 0 | 0x00B44EB0 |
| 0x012A21A4 | `CEngineInternalPrimitiveShadowedSpotLight` | 29 | 1 | 1 | 29 | 0 | 0x00B44EB0 |
| 0x012A3D60 | `CEnginePersistentPrimitiveBase` | 5 | 1, 5 | 0, 1 | 5 | 0 | 0x00B8FF00 0x00BB6CA0 0x00BBBB80 0x00BC99C0 0x00BCE340 |
| 0x012A3D7C | `CEngineInternalPrimitiveBase` | 28 | 2, 28 | 0, 2 | 28 | 0 | 0x00B8FF00 0x00BB6CA0 0x00BBBB80 0x00BC99C0 0x00BCE340 |
| 0x012A3ED4 | `CEngineInternalPrimitiveOcclusionBase` | 29 | 1, 29 | 0, 1 | 29 | 0 | 29 rows |
| 0x012A3F4C | `CEngineInternalPrimitiveRepeatedStaticMesh` | 29 | 4 | 4 | 29 | 0 | 0x00B9AB30 0x00B9C710 |
| 0x012A41D4 | `CEngineInternalPrimitiveMeshBase` | 33 | 33 | 0 | 33 | 0 | 20 rows |
| 0x012A425C | `CEngineInternalPrimitiveStaticMesh` | 33 | 1, 33 | 0, 1 | 33 | 0 | 0x00B9E8C0 0x00BA0FC0 0x00BA7820 0x00BA80F0 0x00BA81B0 0x00BA8210 0x00BAA380 |
| 0x012A42E4 | `CEngineInternalPrimitive2DStaticMesh` | 34 | 1 | 1 | 34 | 0 | 0x00B9E8C0 0x00BA81B0 |
| 0x012A4374 | `CEngineInternalPrimitiveStaticMeshFromFile` | 33 | 1 | 1 | 33 | 0 | 0x00BA7820 0x00BA80F0 0x00BA8210 0x00BAA380 |
| 0x012A51B4 | `CEngineInternalPrimitiveMorphedStaticMesh` | 33 | 1 | 1 | 33 | 0 | 0x00BA7820 0x00BA80F0 0x00BA8210 0x00BAA380 |
| 0x012A524C | `CEngineInternalPrimitiveRepeatedZSprite` | 29 | 1, 4 | 1, 4 | 29 | 0 | 0x00BAA820 0x00BABA70 0x00BAC6E0 |
| 0x012A5364 | `CEngineInternalPrimitiveOcclusionGroup` | 29 | 1, 2 | 1, 2 | 29 | 0 | 0x00BACC00 0x00BACD50 |
| 0x012A5444 | `CEngineInternalPrimitiveSprite` | 28 | 1, 28 | 0, 1 | 28 | 0 | 0x00BACF90 0x00BCDF50 0x00BCE340 |
| 0x012A54BC | `CEngineInternalPrimitive2DSprite` | 29 | 1 | 1 | 29 | 0 | 0x00BACFD0 |
| 0x012A5534 | `CEngineInternalPrimitive2DClockSprite` | 29 | 1 | 1 | 29 | 0 | 0x00BACFD0 |
| 0x012A570C | `CEngineInternalPrimitiveWeatherMask` | 28 | 1, 28 | 0, 1 | 28 | 0 | 0x00BB6A50 0x00BB6CA0 |
| 0x012A59D4 | `CEngineInternalPrimitiveParticleGroup` | 30 | 1 | 1 | 30 | 0 | 0x00BBCEB0 |
| 0x012A5AE4 | `CEngineInternalPrimitiveDecal` | 29 | 1, 29 | 0, 1 | 29 | 0 | 0x00BBA440 0x00BBBB80 |
| 0x012A66E4 | `CEngineInternalPrimitiveGroup` | 29 | 1 | 1 | 29 | 0 | 0x00BC64F0 0x00BC67D0 |
| 0x012A68F4 | `CEngineInternalPrimitiveLine` | 28 | 1, 28 | 0, 1 | 28 | 0 | 0x00BC7E50 0x00BC99C0 |
| 0x012A6BA4 | `CEngineInternalPrimitiveFlareSprite` | 28 | 1, 28 | 0, 1 | 28 | 0 | 0x00BCDF50 0x00BCE340 |
| 0x012A79B4 | `CEngineInternalPrimitiveAnimatedMesh` | 35 | 1 | 0, 1 | 35 | 0 | 13 rows |
| 0x012A7A44 | `CEngineInternalPrimitive2DAnimatedMesh` | 36 | 1 | 1 | 36 | 0 | 0x00BD6B90 0x00BD94E0 0x00BD96F0 0x00BD9710 0x00BD9A70 |
| 0x012A7ADC | `CEngineInternalPrimitive2DMorphedAnimatedMesh` | 36 | 1 | 1 | 36 | 0 | 0x00BD6B90 0x00BD94E0 0x00BD96F0 0x00BD9710 0x00BD9A70 |
| 0x012A7B74 | `CEngineInternalPrimitiveAnimatedMeshFromFile` | 35 | 1 | 1 | 35 | 0 | 0x00BD6DF0 0x00BD9250 0x00BD92E0 0x00BD94C0 0x00BD9830 0x00BD9920 0x00BD9940 0x00BD9A40 |
| 0x012A7C04 | `CEngineInternalPrimitiveMorphedAnimatedMesh` | 35 | 1 | 1 | 35 | 0 | 0x00BD6DF0 0x00BD9250 0x00BD92E0 0x00BD94C0 0x00BD9830 0x00BD9920 0x00BD9940 0x00BD9A40 |

**Renamed homes.** 23 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00BA80F0 | `?ScalarDeletingDestructor@CEngineInternalPrimitiveStaticMesh@@QAEPAXI@Z` | `??_GCEngineInternalPrimitiveStaticMesh@@UAEPAXI@Z` |
| 0x00BA81B0 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCEngineInternalPrimitive2DStaticMesh@@UAEPAXI@Z` |
| 0x00BA8210 | `?ScalarDeletingDestructor@CEngineInternalPrimitiveStaticMeshFromFile@@QAEPAXI@Z` | `??_GCEngineInternalPrimitiveStaticMeshFromFile@@UAEPAXI@Z` |
| 0x00BAA380 | `??_GCMeshBaseWithStrip_00baa380@@QAEPAXI@Z` | `??_GCEngineInternalPrimitiveMorphedStaticMesh@@UAEPAXI@Z` |
| 0x00BAC6E0 | `?ScalarDeletingDestructor@CEngineInternalPrimitiveRepeatedZSprite@@QAEPAXI@Z` | `??_GCEngineInternalPrimitiveRepeatedZSprite@@UAEPAXI@Z` |
| 0x00BD94C0 | `?CEngineInternalPrimitiveAnimatedMesh_scalar_deleting_destructor@@YIPAXPAVCEngineInternalPrimitiveAnimatedMesh@@HI@Z` | `??_GCEngineInternalPrimitiveAnimatedMesh@@UAEPAXI@Z` |
| 0x00BD96F0 | `?CEngineInternalPrimitive2DAnimatedMesh_scalar_deleting_destructor@@YIPAXPAVCEngineInternalPrimitive2DAnimatedMesh@@HI@Z` | `??_GCEngineInternalPrimitive2DAnimatedMesh@@UAEPAXI@Z` |
| 0x00BD9920 | `?CEngineInternalPrimitiveAnimatedMeshFromFile_scalar_deleting_destructor@@YIPAXPAUCEngineInternalPrimitiveAnimatedMeshFromFile@@HI@Z` | `??_GCEngineInternalPrimitiveAnimatedMeshFromFile@@UAEPAXI@Z` |
| 0x00BD9A40 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCEngineInternalPrimitiveMorphedAnimatedMesh@@UAEPAXI@Z` |
| 0x00BD9A70 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCEngineInternalPrimitive2DMorphedAnimatedMesh@@UAEPAXI@Z` |
| 0x00B9AB30 | `?CreatePrimitive@CEnginePrimitiveManagerRepeatedStaticMeshesMethods@@QAE?AUCEnginePrimitiveHandleNative@@ABUCAddMeshDesc@@@Z` | `?AddRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z` |
| 0x00BABA70 | `?CreatePrimitive@CEnginePrimitiveManagerRepeatedZSpritesMethods@@QAE?AUCEnginePrimitiveHandleNative@@ABUCRepeatedSpriteDescription@@@Z` | `?AddRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites@@QAE?AVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z` |
| 0x00B94D30 | `?AddPrimitive@CEngineScene@@QAEXPAVCEngineInternalPrimitiveBase@@K@Z` | `?AddPrimitive@CEngineScene@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z` |
| 0x00BACDD0 | `?Construct@AllocatorConsValPairMorphE@@QAEXXZ` | `?AddPrimitive@CEnginePrimitiveManager@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z` |
| 0x00BC67D0 | `?CEngineInternalPrimitiveGroup_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCEngineInternalPrimitiveGroup@@UAEPAXI@Z` |
| 0x00B32F70 | `?AddRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@@@Z` | `?AddRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z` |
| 0x00B32FF0 | `?CPredicate_And_Build@COuter@@QAE?AUCResult@@PAUCIsThingAlive@@@Z` | `?AddRepeatedZSprite@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z` |
| 0x00B98D50 | `?CEngineInternalPrimitiveRepeatedStaticMesh_GetBoundingBoxTransform@@YIDPADHPAX@Z` | `?GetBoundingBoxTransform@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NAAVCMatrix3x4@@@Z` |
| 0x00B98DE0 | `?CollectStats@CEngineInternalPrimitiveRepeatedStaticMesh_Methods@@QAEXAAUStatMap@@HK@Z` | `?CollectStats@CEngineInternalPrimitiveRepeatedStaticMesh@@UBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z` |
| 0x00B99BB0 | `?IsInsideFrustum@@YI_NPAVCEngineInternalPrimitiveRepeatedStaticMesh@@HABVCEngineCamera@@_N@Z` | `?IsInsideFrustum@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NABVCEngineCamera@@_N@Z` |
| 0x00B9C710 | `?ScalarDeletingDestructor@CEngineInternalPrimitiveRepeatedStaticMesh@@QAEPAXI@Z` | `??_GCEngineInternalPrimitiveRepeatedStaticMesh@@UAEPAXI@Z` |
| 0x00B991D0 | `?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes_Methods@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z` | `?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z` |
| 0x00B31FE0 | `?Run@T@@QAEXXZ` | `?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z` |

**Deleting destructors.** 12 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00B9C710 0x00BA80F0 0x00BA81B0 0x00BA8210 0x00BAA380 0x00BAC6E0 0x00BC67D0 0x00BD94C0 0x00BD96F0 0x00BD9920 0x00BD9A40 0x00BD9A70. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004C20D0 | C3DPositionInterpolator | none |
| 0x004C2110 | C3DOrientationInterpolator | none |
| 0x004C2DD0 | C3DAnimationBlendState SZeroed | none |
| 0x004C2E20 | C3DAnimationBlendState C3DAnimationInterpolator CIVCountedPointer | none |
| 0x00B31FE0 | Sub T | none |
| 0x00B32F70 | CEnginePrimitiveHandle CEnginePrimitiveManagerRepeatedStaticMeshes CEnginePrimitiveRenderer | none |
| 0x00B32FF0 | CNested COuter CResult | none |
| 0x00B3ACF0 | CIVCountedPointeeBase | CCharString CEngineInternalAttachedPrimitive CEngineInternalPrimitiveBase CEnginePersistentPrimitiveBase CEnginePrimitiveAttachmentInfo CEnginePrimitiveHandle CIVCountedPointer CMatrix3x4 |
| 0x00B44EB0 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveLight CEngineInternalPrimitiveShadowedSpotLight | none |
| 0x00B8FF00 | CEngineFadeDistance CEngineInternalPrimitiveBase CEnginePersistentPrimitiveBase CEngineSceneGridPos | SRenderSettings |
| 0x00B94D30 | C2DVector C3DBoundingBox C3DVector CEngineInternalPrimitiveBase CEngineScene CEngineSceneMap | none |
| 0x00B98D50 | Base00b98d50 | none |
| 0x00B98DE0 | CEngineInternalPrimitiveRepeatedStaticMesh_Methods | none |
| 0x00B991D0 | CEnginePrimitiveManagerRepeatedStaticMeshes_Methods | C3DBoundingBox C3DBoundingSphere C4DVector CAddMeshDesc CEngineFadeDistance CEnginePrimitiveHandle CSubsectionElement SViewRecord_01436E80 |
| 0x00B99BB0 | C3DBoundingBox CEnginePrimitiveRendererSharedData CPlane | none |
| 0x00B9AB30 | C3DBoundingBox C3DBoundingSphere CEngineInternalPrimitiveNative CEngineInternalPrimitiveOcclusionNative CEngineInternalRepeatedStaticMeshNative CEnginePrimitiveHandleNative CEnginePrimitiveManagerRepeatedStaticMeshesMethods CEngineScene CPrimitiveCountedPointerNative SEngineContext SSceneHolder | CAddMeshDesc |
| 0x00B9C710 | CEngineInternalPrimitiveRepeatedStaticMesh | none |
| 0x00B9E8C0 | C3DOrientationInterpolator CEngineInternalPrimitive2DStaticMesh CEngineInternalPrimitiveBase CEngineInternalPrimitiveStaticMeshBase SFourWords | none |
| 0x00BA7820 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveMorphInfo CEngineInternalPrimitiveMorphedStaticMesh CEngineInternalPrimitiveStaticMesh CEngineInternalPrimitiveStaticMeshBase CEngineInternalPrimitiveStaticMeshFromFile CEnginePrimitiveThemeChannelDesc CIVCountedPointer | none |
| 0x00BA80F0 | CEngineInternalPrimitiveStaticMesh | none |
| 0x00BA81B0 | CEngineInternalPrimitiveMeshBase | none |
| 0x00BA8210 | CEngineInternalPrimitiveStaticMeshFromFile | none |
| 0x00BAA380 | CEngineInternalPrimitiveMeshBase CMeshBaseWithStrip_00baa380 | none |
| 0x00BAA820 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveRepeatedZSprite SZeroWords_64 | none |
| 0x00BABA70 | CEngineInternalPrimitiveNative CEngineInternalPrimitiveOcclusionNative CEngineInternalRepeatedZSpriteNative CEnginePrimitiveHandleNative CEnginePrimitiveManagerRepeatedZSprites CEnginePrimitiveManagerRepeatedZSpritesMethods CPrimitiveCountedPointerNative CRepeatedBox CRepeatedSphere | none |
| 0x00BAC6E0 | CEngineInternalPrimitiveRepeatedZSprite | none |
| 0x00BACC00 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveOcclusionBase CEngineInternalPrimitiveOcclusionGroup CIVCountedPointeeBase CIVCountedPointer | none |
| 0x00BACD50 | CEngineInternalPrimitiveOcclusionBase CEngineInternalPrimitiveOcclusionGroup | none |
| 0x00BACDD0 | AllocatorConsValPairMorphE EgoPairMorphImpl | none |
| 0x00BACF90 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveSprite | none |
| 0x00BACFD0 | CEngineInternalPrimitive2DClockSprite CEngineInternalPrimitive2DSprite CEngineInternalPrimitiveBase | CEnginePrimitiveManager2DSprites |
| 0x00BB6A50 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveWeatherMask SZeroWords_48 | CEnginePrimitiveManagerWeatherMask |
| 0x00BB6CA0 | CEngineInternalPrimitiveWeatherMask | none |
| 0x00BBA440 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveDecal | CEnginePrimitiveManagerDecal |
| 0x00BBBB80 | CEngineInternalPrimitiveDecal | none |
| 0x00BBCEB0 | C3DBoundingSphere CEngineInternalPrimitiveBase CEngineInternalPrimitiveParticleGroup CEnginePrimitiveHandle CIteratorArray CPrimitiveIterator CRetailList SNode | none |
| 0x00BC64F0 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveGroup CEnginePrimitiveHandle CRetailHandleVector | CEnginePrimitiveGroupManager |
| 0x00BC67D0 | CEngineInternalPrimitiveOcclusionBase | none |
| 0x00BC7E50 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveLine | CEnginePrimitiveManagerLines |
| 0x00BC99C0 | CEngineInternalPrimitiveLine | none |
| 0x00BCDE40 | CIVCountedPointeeBase | CEngineInternalPrimitiveWeaponTrail CFloatArray CTrailArray CTrailSegment |
| 0x00BCDF50 | CEngineInternalPrimitiveBase CEngineInternalPrimitiveFlareSprite | none |
| 0x00BCE340 | CEngineInternalPrimitiveFlareSprite | none |
| 0x00BD6B90 | C3DAnimationBlendState C3DAnimationInterpolator C3DBoundingSphere C3DOrientationInterpolator C3DPositionInterpolator CEngineInternalPrimitive2DAnimatedMesh CEngineInternalPrimitive2DMorphedAnimatedMesh CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveBase CEngineInternalPrimitiveMeshBase CEngineInternalPrimitiveMorphInfo CEnginePrimitiveThemeChannelDesc CEngineRenderInfoAnimatedMesh CIVCountedPointer CRetailMap CRightHandedSet SNode | none |
| 0x00BD6DF0 | C3DAnimationBlendState C3DAnimationInterpolator C3DOrientationInterpolator C3DPositionInterpolator CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveAnimatedMeshFromFile CEngineInternalPrimitiveBase CEngineInternalPrimitiveMeshBase CEngineInternalPrimitiveMorphInfo CEngineInternalPrimitiveMorphedAnimatedMesh CEnginePrimitiveThemeChannelDesc CEngineRenderInfoAnimatedMesh CIVCountedPointer CRetailMap CRightHandedSet SNode | none |
| 0x00BD9250 | C3DAnimationInterpolator C3DOrientationInterpolator C3DPositionInterpolator CCache CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveMeshBase CRetailTree_erase00bd8a10 node | none |
| 0x00BD92E0 | C3DAnimationBlendState C3DAnimationInterpolator C3DOrientationInterpolator C3DPositionInterpolator CAllocProxy CAllocator CCache CCacheTree CCacheTreeBase CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveBase CEngineInternalPrimitiveMeshBase CEnginePrimitiveThemeChannelDesc CEngineRenderInfoAnimatedMesh CEngineRenderInfoMeshBase CIVCountedPointer CLessULong CMatrix3x4 CRGBColour CRightHandedSet SCacheNode | none |
| 0x00BD94C0 | CEngineInternalPrimitiveAnimatedMesh | none |
| 0x00BD94E0 | C2DBoxF C2DVectorF C3DAnimationBlendState C3DAnimationInterpolator C3DBoundingSphere C3DOrientationInterpolator C3DPositionInterpolator CAllocProxy CAllocator CCache CCacheTree CCacheTreeBase CEngineInternalPrimitive2DAnimatedMesh CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveBase CEngineInternalPrimitiveMeshBase CEnginePrimitiveThemeChannelDesc CEngineRenderInfoAnimatedMesh CEngineRenderInfoMeshBase CIVCountedPointer CLessULong CMatrix3x4 CRGBColour CRightHandedSet SCacheNode | none |
| 0x00BD96F0 | CEngineInternalPrimitive2DAnimatedMesh | none |
| 0x00BD9710 | C2DBoxF C2DVectorF C3DAnimationBlendState C3DAnimationInterpolator C3DBoundingSphere C3DOrientationInterpolator C3DPositionInterpolator CAllocProxy CAllocator CCache CCacheTree CCacheTreeBase CEngineInternalPrimitive2DAnimatedMesh CEngineInternalPrimitive2DMorphedAnimatedMesh CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveBase CEngineInternalPrimitiveMeshBase CEngineInternalPrimitiveMorphInfo CEnginePrimitiveThemeChannelDesc CEngineRenderInfoAnimatedMesh CEngineRenderInfoMeshBase CIVCountedPointer CLessULong CMatrix3x4 CRGBColour CRightHandedSet SCacheNode | none |
| 0x00BD9830 | C3DAnimationBlendState C3DAnimationInterpolator C3DOrientationInterpolator C3DPositionInterpolator CAllocProxy CAllocator CCache CCacheTree CCacheTreeBase CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveAnimatedMeshFromFile CEngineInternalPrimitiveBase CEngineInternalPrimitiveMeshBase CEnginePrimitiveThemeChannelDesc CEngineRenderInfoAnimatedMesh CEngineRenderInfoMeshBase CIVCountedPointer CLessULong CMatrix3x4 CRGBColour CRightHandedSet SCacheNode | none |
| 0x00BD9920 | CEngineInternalPrimitiveAnimatedMeshFromFile | none |
| 0x00BD9940 | C3DAnimationBlendState C3DAnimationInterpolator C3DOrientationInterpolator C3DPositionInterpolator CAllocProxy CAllocator CCache CCacheTree CCacheTreeBase CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveBase CEngineInternalPrimitiveMeshBase CEngineInternalPrimitiveMorphInfo CEngineInternalPrimitiveMorphedAnimatedMesh CEnginePrimitiveThemeChannelDesc CEngineRenderInfoAnimatedMesh CEngineRenderInfoMeshBase CIVCountedPointer CLessULong CMatrix3x4 CRGBColour CRightHandedSet SCacheNode | none |

**New headers** (one class each):

- engine/CEngineInternalPrimitiveDecal.h
- engine/CEngineInternalPrimitiveFlareSprite.h
- engine/CEngineInternalPrimitiveLine.h
- engine/CEngineInternalPrimitiveWeatherMask.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/C3DAnimationInterpolator.h | FABLE_RETAIL_C3DANIMATIONINTERPOLATOR_CTOR_BODY | the constructor's body in the class; Fable.exe expands it in 0x00BD92E0 | 0x004C2E20 |
| engine/C3DOrientationInterpolator.h | FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE | the constructor's body in the class; Fable.exe expands it in 0x00BD92E0 (one PDB, FableWin) | 0x004C2110 0x00B9E8C0 |
| engine/C3DPositionInterpolator.h | FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_DEFAULT_CTOR_INLINE | the constructor's body in the class; Fable.exe expands it in 0x00BD92E0 (one PDB, FableWin) | 0x004C20D0 |
| engine/CEngineInternalPrimitive2DClockSprite.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DCLOCKSPRITE_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00BACFD0 | 0x00BACFD0 |
| engine/CEngineInternalPrimitive2DSprite.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DSPRITE_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00BACFD0 | 0x00BACFD0 |
| engine/CEngineInternalPrimitiveBase.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SCENE_ADDPRIMITIVE | `GetEnable` and `GetRenderLayerMask` with their bodies, expanded in 0x00B94D30, and the declaration of `AddToList` 0x00B8FDF0 | 0x00B94D30 |
| engine/CEngineInternalPrimitiveGroup.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00BC64F0 | 0x00BC64F0 |
| engine/CEngineInternalPrimitiveLight.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVELIGHT_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00B44EB0 | 0x00B44EB0 |
| engine/CEngineInternalPrimitiveParticleGroup.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00BBCEB0. It needs the forced form: a plain inline one stays a call | 0x00BBCEB0 |
| engine/CEngineInternalPrimitiveRepeatedStaticMesh.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00B9AB30 (one PDB, FableWin) | 0x00B9AB30 |
| engine/CEngineInternalPrimitiveRepeatedStaticMesh.h | FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH | the whole virtual list, with the slot addresses beside it | 0x00B98D50 0x00B98DE0 0x00B99BB0 0x00B9AB30 |
| engine/CEngineInternalPrimitiveShadowedSpotLight.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVESHADOWEDSPOTLIGHT_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00B44EB0 | 0x00B44EB0 |
| engine/CEngineInternalPrimitiveSprite.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_TYPE_CTOR | the protected constructor with type and flags for the flare sprite; expanded in 0x00BCDF50 | 0x00BCDF50 0x00BCE340 |
| engine/CEngineInternalPrimitiveStaticMesh.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_IMPLICIT_DTOR | the destructor is left to the compiler | 0x00BA0FC0 |
| engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h | FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_REPEATEDMESH_DECLS | declarations of `AddRepeatedStaticMesh` and `UpdateRepeatedStaticMesh` | 0x00B31FE0 0x00B32F70 0x00B991D0 0x00B9AB30 |
| engine/CEnginePrimitiveManagerRepeatedZSprites.h | FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_ADDREPEATEDZSPRITE | declarations of `AddRepeatedZSprite` and `UpdateRepeatedZSprite` | 0x00B32FF0 0x00BABA70 |
| engine/CEnginePrimitiveRenderer.h | FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED | declarations of the two homes 0x00B32F70 and 0x00B32FF0 | 0x00B32F70 0x00B32FF0 |
| engine/CEngineRenderInfoAnimatedMesh.h | FABLE_RETAIL_CENGINERENDERINFOANIMATEDMESH_CTOR | the constructor's body in the class; Fable.exe expands it in 0x00BD92E0 (one PDB, FableWin) | none by itself: another switch or header sets it |
| engine/CEngineScene.h | FABLE_RETAIL_CENGINESCENE_ADDPRIMITIVE | the declaration of 0x00B94D30 with a reference, as in both PDBs | 0x00B94D30 0x00B9AB30 0x00BACDD0 |
| engine/CEngineScene.h | FABLE_RETAIL_CENGINESCENE_UPDATESTATS | the member `UpdateStats` with its type (12 bytes, Ego_r.pdb); no layout change | 0x00B94D30 |
| engine/CEngineSceneMap.h | FABLE_RETAIL_CENGINESCENEMAP_ADDPRIMITIVE_CALL | the declaration of the private member 0x00B93B30, and `CEngineScene` as a friend | 0x00B94D30 |

**Callers outside the kit.** Three functions outside the kit call a home by a name that is neither the old nor the new name of the home, so the kit retires none of these names. The callers hold no class table and are cured in C_PRIMHOMES_1 (OPEN_CALLERS.tsv):

| Caller | Home | Name the caller binds |
|---|---|---|
| 0x00BF9CC0 | 0x00B31FE0 | `UpdateRepeatedStaticMesh` of a class `CLocalDetailRenderer` with a global `CAddMeshDesc` |
| 0x00BFABA0 | 0x00B32F70 | `AddRepeatedStaticMesh` of a class `CLocalDetailRenderer` with a global `CAddMeshDesc` |
| 0x00BFACC0 | 0x00B32FF0 | `AddRepeatedZSprite` of a class `CLocalDetailRenderer` with a global `CAddPrimitiveDesc` |

The call of 0x00BACDD0 at 0x00B46A1E stands in a function behind 0x00B46890 that has no row yet.

**Two rows without a class table.** 0x00B9AB30 writes a table of the kit and calls 0x00B991D0. At HEAD the home stands on a class `CEnginePrimitiveManagerRepeatedStaticMeshes_Methods`, and 0x00B9AB30 calls it by a third name, on a class `CEnginePrimitiveManagerRepeatedStaticMeshesMethods` with other parameter types. Both now have the name of both PDBs, `CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh`. The only other caller, 0x00B31FE0, was `Run` of a local class and is `CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh`, so it comes along. Both rows stood in the plan of C_PRIMHOMES_1 and leave it.

**A home that becomes strong.** 0x00BACDD0 was landed as a function of an allocator template. It is `CEnginePrimitiveManager::AddPrimitive`, a plain function of its file (TO_STRONG.tsv has the proof).

**Homes that become pick-any.** The nine constructors 0x004C20D0, 0x004C2110, 0x004C2DD0, 0x004C2E20, 0x00BD92E0, 0x00BD94E0, 0x00BD9710, 0x00BD9830 and 0x00BD9940 are on the MAY list of home_change.py. Fable.exe expands the first four in 0x00BD92E0, in another object than their own, and the last five in the factories 0x00BD6DF0 and 0x00BD6B90.

**Outside copies.** 0x00B9C6F0 is a landed thin row on 0x00BA0FC0. The kit changes that file, so 0x00B9C6F0 is built again with it; its copy of `??_GCEngineInternalPrimitiveStaticMesh` is then the body of 0x00BA80F0. No used copy differs after the kit; at HEAD 24 did.

**Tests.** Two tests change, because the local classes they built are gone; each checks the same as before.

- 0x00B32FF0: the old test had a local class with a nested function `Build`. The new one uses the shared headers and checks one call, on the manager at +0x298, that the description is handed on and that the handle's data is handed back.
- 0x00B98DE0: the old test had a local map and a local function of the sub mesh. The new one checks the same four values: mesh, map, index and flags.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x004C2DD0, 0x004C2E20, 0x00B3ACF0, 0x00B44EB0, 0x00B8FF00, 0x00B9AB30, 0x00B9E8C0, 0x00BA7820, 0x00BAA820, 0x00BABA70, 0x00BACC00, 0x00BACD50, 0x00BACF90, 0x00BACFD0, 0x00BB6A50, 0x00BBA440, 0x00BBCEB0, 0x00BC64F0, 0x00BC7E50, 0x00BCDE40, 0x00BCDF50, 0x00BD6B90, 0x00BD6DF0, 0x00BD9250, 0x00BD92E0, 0x00BD94E0, 0x00BD9710, 0x00BD9830, 0x00BD9940.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00BD8A10.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00B31FE0: 0x00BF9CC0; 0x00B32F70: 0x00BFABA0; 0x00B32FF0: 0x00BFACC0; 0x00BD8A10: 0x00BD8A10, 0x00BD8D00, 0x00BD9200; 0x0122F598: 0x0043F450.
No row of the kit stays open. Three callers outside the kit bind another name of a home (0x00BF9CC0, 0x00BFABA0, 0x00BFACC0); they are named above and follow in C_PRIMHOMES_1.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 58.
- Behaviour tests (`logs/kit_tests.log`): 58 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 58 rows pass, 0 stop.
- Call targets (step 4c): C_PRIMTAB_3: 327 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PRIMTAB_3: 58 rows read, 11 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 58 row objects, 0 clashes; 33 new self names, 87 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PRIMTAB_3 renamed homes 26 call sites 22 groups to look at 4
- Local classes (`local_models.py`): 57 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 498 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 20 homes, 0x004C20D0, 0x004C2110, 0x004C2DD0, 0x004C2E20, 0x00B9C710, 0x00BA80F0, 0x00BA81B0, 0x00BA8210, 0x00BAC6E0, 0x00BC67D0, 0x00BD92E0, 0x00BD94C0, 0x00BD94E0, 0x00BD96F0, 0x00BD9710, 0x00BD9830, 0x00BD9920, 0x00BD9940, 0x00BD9A40, 0x00BD9A70, go from strong to pick-any: 11 deleting destructors, 9 with the reason in HOME_CHANGE.tsv (0x004C20D0, 0x004C2110, 0x004C2DD0, 0x004C2E20, 0x00BD92E0, 0x00BD94E0, 0x00BD9710, 0x00BD9830, 0x00BD9940). 1 homes, 0x00BACDD0, go from pick-any to strong: 1 with the reason in HOME_CHANGE.tsv (0x00BACDD0).
- Full gate, all steps, on this stage: GATES_PASS on 595ddb221b (`logs/land_check.log`).

## Landing

- Queue subject: engine primitives write whole class tables, 57 rows
- Body: The constructors, factories and deleting destructors of the engine primitives and of the animation interpolators stand on the shared headers, and the class tables they write have all slots of Fable.exe.
