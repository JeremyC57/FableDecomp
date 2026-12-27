# C_PRIMTAB_2: particle contexts, cloth simulations and two-base renderers write whole class tables, 32 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

32 rows. 8 functions take another name; the others keep theirs and only call by better names. Shared headers: 6 edited, 3 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PRIMTAB_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00B80900 | `CEngineSimulationBase::CEngineSimulationBase(void)` | `CEngineSimulationBase::CEngineSimulationBase(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B81E60 | `CEngineClothSimulationStaticMesh::~CEngineClothSimulationStaticMesh(void)` | `CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B84030 | `CEngineClothSimulation2DAnimatedMesh::~CEngineClothSimulation2DAnimatedMesh(void)` | `CEngineClothSimulationAnimatedMesh::~CEngineClothSimulationAnimatedMesh(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00B86510 | `[thunk]: void CMulti_00b866a0::Override_00b866a0`adjustor{4}'(void)` | `[thunk]: void * CEngineSubPrimitiveRenderer::`vector deleting dtor'`adjustor{4}'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B8B600 | `void * CEnginePrimitiveRenderUtil::ScalarDeletingDestructor(unsigned int)` | `void * CEnginePrimitiveRenderUtil::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BB6710 | `void * CEngineClothRenderer_scalar_deleting_destructor(CEngineClothRenderer *, int, uns...` | `void * CEngineClothRenderer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BC99E0 | `void * CEnginePrimitiveManagerLines_scalar_deleting_destructor(CEnginePrimitiveManagerL...` | `void * CEnginePrimitiveManagerLines::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BCE070 | `CEnginePrimitiveManagerFlareSprites::CEnginePrimitiveManagerFlareSprites(CEngineSceneAr...` | `CEnginePrimitiveManagerFlareSprites::CEnginePrimitiveManagerFlareSprites(CArray<CEngineScene *> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00B866A0 | `void * CEngineSubPrimitiveRenderer::`vector deleting dtor'(unsigned int)` | 0x00B86510 |
| 0x00BACF70 | `CEnginePrimitiveManagerSprites::CEnginePrimitiveManagerSprites(CArray<CEngineScene *> &)` | 0x00BCE070 |
| 0x00BB6730 | `CEngineClothRenderer::~CEngineClothRenderer(void)` | 0x00BB6710 |
| 0x00BC9A00 | `CEnginePrimitiveManagerLines::~CEnginePrimitiveManagerLines(void)` | 0x00BC99E0 |
| 0x01436E68 | `CEngineSimulationManager *NEngineInternal::GPSimulationManager` | 0x00B80900, 0x00B81AD0 |

**Not a plain rename.** These rows were landed with small local classes. Their class tables had fewer slots than Fable.exe has, or slots that named functions of other classes, and some callees had a made-up name. A call through a missing slot would read the bytes behind the table. The kit has 32 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0129A030 | `CShaderBase` | 3 | 1, 2, 3 | 0 | 3 | 0 | 12 rows |
| 0x0129A054 | `CPixelShader` | 3 | 1, 2 | 0 | 3 | 0 | 0x00B8B5E0 0x00B8B600 0x00B8B630 0x00B8C790 0x00B8C7A0 0x00B8C7C0 |
| 0x0129A064 | `CSimpleMemoryPool` | 1 | 1 | 0 | 1 | 0 | 0x00987F10 0x00BB5040 0x00BB6710 0x00BB6730 |
| 0x0129B3D0 | `CVertexShader` | 3 | 1, 2, 3 | 0, 1 | 3 | 0 | 12 rows |
| 0x0129B860 | `CMovableResource` | 4 | 1, 4 | 0 | 4 | 0 | 0x00BB5040 0x00BB6710 0x00BB6730 |
| 0x0129EF2C | `CIndexBuffer` | 4 | 1, 4 | 0 | 4 | 0 | 0x00BB5040 0x00BB6710 0x00BB6730 |
| 0x012A1348 | `CEnginePrimitiveRenderer (for CEngineComponent)` | 13 | 1 | 0 | 13 | 0 | 0x00B33520 |
| 0x012A38E0 | `CParticleContext` | 6 | 1 | 0 | 6 | 0 | 14 rows |
| 0x012A38FC | `CEngineSimulationBase` | 9 | 1 | 0, 1 | 9 | 0 | 14 rows |
| 0x012A3924 | `CEngineClothSimulationMeshBase` | 9 | 1, 2 | 0, 1, 2 | 9 | 0 | 14 rows |
| 0x012A3998 | `CEngineClothSimulationStaticMesh` | 9 | 1 | 0 | 9 | 0 | 14 rows |
| 0x012A39C0 | `CEngineClothSimulationAnimatedMesh` | 10 | 1 | 0, 1 | 10 | 0 | 14 rows |
| 0x012A39EC | `CEngineClothSimulation2DAnimatedMesh` | 10 | 1 | 0 | 10 | 0 | 14 rows |
| 0x012A3A28 | `CEngineSubPrimitiveRenderer (for CEngineComponent)` | 13 | 1, 13 | 1 | 13 | 0 | 0x00B84390 0x00B84470 0x00B86510 0x00B866A0 |
| 0x012A3A60 | `CEngineSubPrimitiveRenderer (for CBaseClassNonCopyable)` | 1 | 1 | 0 | 1 | 0 | 0x00B84390 0x00B84470 0x00B86510 0x00B866A0 |
| 0x012A3BD0 | `CEnginePrimitiveRenderUtil` | 1 | 1, 2 | 0, 1 | 1 | 0 | 9 rows |
| 0x012A3BF4 | `CEngineBillboardGenerator (for CEnginePrimitiveRenderUtil)` | 1 | 1, 2 | 0, 1 | 1 | 0 | 0x00B8B5E0 0x00B8B600 0x00B8B630 0x00B8C790 0x00B8C7A0 0x00B8C7C0 |
| 0x012A3BFC | `CEngineBillboardGenerator (for CEngineComponent)` | 13 | 1 | 0 | 13 | 0 | 0x00B8B5E0 0x00B8B600 0x00B8B630 0x00B8C790 0x00B8C7A0 0x00B8C7C0 |
| 0x012A56EC | `CEngineClothRenderer` | 2 | 2 | 0 | 2 | 0 | 0x00BB5040 0x00BB6710 0x00BB6730 |
| 0x012A6990 | `CEnginePrimitiveManagerLines` | 13 | 1 | 1 | 13 | 0 | 0x00BC7E90 0x00BC99E0 |
| 0x012A6C18 | `CEnginePrimitiveManagerFlareSprites` | 13 | 1 | 0 | 13 | 0 | 0x00BCE070 |

**Renamed homes.** 8 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00B81E60 | `??1CEngineClothSimulationStaticMesh@@UAE@XZ` | `??1CEngineClothSimulationMeshBase@@UAE@XZ` |
| 0x00B84030 | `??1CEngineClothSimulation2DAnimatedMesh@@UAE@XZ` | `??1CEngineClothSimulationAnimatedMesh@@UAE@XZ` |
| 0x00B8B600 | `?ScalarDeletingDestructor@CEnginePrimitiveRenderUtil@@QAEPAXI@Z` | `??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z` |
| 0x00B86510 | `?Override_00b866a0@CMulti_00b866a0@@W3AEXXZ` | `??_ECEngineSubPrimitiveRenderer@@W3AEPAXI@Z` |
| 0x00BCE070 | `??0CEnginePrimitiveManagerFlareSprites@@QAE@PAUCEngineSceneArray@@@Z` | `??0CEnginePrimitiveManagerFlareSprites@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` |
| 0x00BB6710 | `?CEngineClothRenderer_scalar_deleting_destructor@@YIPAXPAVCEngineClothRenderer@@HI@Z` | `??_GCEngineClothRenderer@@UAEPAXI@Z` |
| 0x00BC99E0 | `?CEnginePrimitiveManagerLines_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerLines@@HI@Z` | `??_GCEnginePrimitiveManagerLines@@UAEPAXI@Z` |
| 0x00B80900 | `??0CEngineSimulationBase@@QAE@XZ` | `??0CEngineSimulationBase@@IAE@XZ` |

**Deleting destructors.** 3 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00B8B600 0x00BB6710 0x00BC99E0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00987F10 | CBaseClassNonCopyable CSimpleMemoryPool | none |
| 0x00B33520 | CEngineComponent | CEnginePrimitiveRenderer CEngineScene CManagerPointerArray CScenePointerArray __false_type |
| 0x00B80660 | CBaseClassNonCopyable CParticleContext | none |
| 0x00B80900 | CBaseClassNonCopyable CEngineSimulationBase SPhysicsSettings_01436e68 | none |
| 0x00B81AD0 | CBaseClassNonCopyable CEngineClothSimulationMeshBase CEngineSimulationBase CMatrix3x4 CParticleSimulationPointer SParticleSimArray SPhysicsSettings | none |
| 0x00B81E60 | CBaseClassNonCopyable CEngineClothSimulationMeshBase CEngineClothSimulationStaticMesh SParticleSimArray | none |
| 0x00B81EA0 | CEngineClothSimulationMeshBase CEngineClothSimulationStaticMesh CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveMeshBase CEngineInternalPrimitiveStaticMesh | none |
| 0x00B81ED0 | CEngineClothSimulationAnimatedMesh CEngineClothSimulationMeshBase CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveMeshBase CEngineInternalPrimitiveStaticMesh | none |
| 0x00B81F00 | CEngineClothSimulation2DAnimatedMesh CEngineClothSimulationAnimatedMesh CEngineClothSimulationMeshBase CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveMeshBase CEngineInternalPrimitiveStaticMesh | none |
| 0x00B84030 | CBaseClassNonCopyable CEngineClothSimulation2DAnimatedMesh CEngineClothSimulationMeshBase SParticleSimArray | none |
| 0x00B84120 | CArray CBaseClassNonCopyable CEngineClothSimulationMeshBase CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveMeshBase CEngineSimulationBase CParticleContext _STLP_alloc_proxy _Vector_base __false_type __true_type __type_traits allocator vector | none |
| 0x00B84190 | CArray CBaseClassNonCopyable CEngineClothSimulationAnimatedMesh CEngineClothSimulationMeshBase CEngineInternalPrimitiveAnimatedMesh CEngineInternalPrimitiveMeshBase CEngineSimulationBase CParticleContext _STLP_alloc_proxy _Vector_base __false_type __true_type __type_traits allocator vector | none |
| 0x00B84390 | CEngineComponent | CEngineSubPrimitiveRenderer CSortElement CSubPrimitiveList |
| 0x00B86510 | CFirstBase CMulti_00b866a0 CSecondBase | none |
| 0x00B866A0 | CEngineSubPrimitiveRenderer | none |
| 0x00B8B5E0 | CBaseClassNonCopyable CEnginePrimitiveRenderUtil | none |
| 0x00B8B600 | CEnginePrimitiveRenderUtil | none |
| 0x00B8B630 | CBaseClassNonCopyable CCharString CEngineBillboardGenerator CEngineComponent CEnginePrimitiveRenderUtil CEngineResourceManager CPixelShader CPixelShaderData CShaderBase CShaderResource CVertexShader CVertexShaderData | none |
| 0x00B8C790 | CEngineBillboardGenerator CEngineComponent CEnginePrimitiveRenderUtil CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | none |
| 0x00B8C7A0 | CEngineBillboardGenerator | none |
| 0x00B8C7C0 | CEngineBillboardGenerator CEngineComponent CEnginePrimitiveRenderUtil CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | none |
| 0x00BB6710 | CEngineClothRenderer | none |
| 0x00BB6730 | CEngineClothRenderer CEnginePrimitiveRenderUtil CIndexBuffer CMovableResource CShaderBase CSimpleMemoryPool CVertexShader CVertexShaderData | none |
| 0x00BC7E90 | CEnginePrimitiveManager CEnginePrimitiveManagerLines | none |
| 0x00BC99E0 | CEnginePrimitiveManagerLines | none |
| 0x00BCE070 | CEnginePrimitiveGroupManager CEnginePrimitiveManager CEnginePrimitiveManagerFlareSprites CFlareBufferMap SFlareBufferTreeNode | none |

**New headers** (one class each):

- engine/CEngineClothSimulation2DAnimatedMesh.h
- engine/CEngineClothSimulationAnimatedMesh.h
- engine/CEngineClothSimulationStaticMesh.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CEngineClothRenderer.h | FABLE_RETAIL_CENGINECLOTHRENDERER_IMPLICIT_DTOR | the destructor is left to the compiler, as the type records of the PDBs have it | 0x00BB5040 |
| engine/CEngineClothSimulation2DAnimatedMesh.h | FABLE_RETAIL_VT_CENGINECLOTHSIMULATION2DANIMATEDMESH | the class with its whole virtual list, as the class table in Fable.exe | 0x00B81AD0 |
| engine/CEngineClothSimulationAnimatedMesh.h | FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONANIMATEDMESH | the class with its whole virtual list, as the class table in Fable.exe | 0x00B81AD0 |
| engine/CEngineClothSimulationStaticMesh.h | FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONSTATICMESH | the class with its whole virtual list, as the class table in Fable.exe | 0x00B81AD0 |
| engine/CEnginePrimitiveManagerFlareSprites.h | FABLE_RETAIL_CENGINEPRIMITIVEMANAGERFLARESPRITES_TYPED_MEMBERS_CTOR | the members with their types and the constructor 0x00BCE070; no layout change | 0x00BCE070 |
| engine/CEngineSimulationBase.h | FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR | the protected constructor 0x00B80900 with its body | 0x00B81AD0 |
| engine/CEngineSimulationManager.h | FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET | the inline member `GetNextSimStepOffset` | 0x00B81AD0 |
| engine/CEngineSubPrimitiveRenderer.h | FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_DTOR_DECL | the destructor 0x00B84390 is declared and not written in the class | 0x00B84470 |
| engine/CParticleContext.h | FABLE_RETAIL_CPARTICLECONTEXT_CTOR_BODY | the body of the constructor in the class | 0x00B81AD0 |

**Two destructors belong to the base class.** Each home had the name of the derived class whose deleting destructor calls it. Those derived classes have no written destructor, so VC7.1 calls the destructor of the base there:

| Home | Was | Now | Evidence |
|---|---|---|---|
| 0x00B81E60 | `CEngineClothSimulationStaticMesh::~CEngineClothSimulationStaticMesh()` | `CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase()` | it stores the table 0x012A3924, whose type descriptor names MeshBase; both PDBs flag it as written by hand (compgen=0) and those of the derived classes as made by the compiler; it stands among the written functions, behind `ClearParticleSims` (0x00B81D60), while the compiler's stand at 0x00B84xxx; only 0x00B84170 calls it. It stays a strong home |
| 0x00B84030 | `CEngineClothSimulation2DAnimatedMesh::~CEngineClothSimulation2DAnimatedMesh()` | `CEngineClothSimulationAnimatedMesh::~CEngineClothSimulationAnimatedMesh()` | 2DAnimatedMesh derives from AnimatedMesh in both PDBs; the object of the unit has the function under this name and none for 2DAnimatedMesh; only 0x00B841E0 calls it, while the deleting destructor of AnimatedMesh (0x00B84190) expands its own. It becomes pick-any (`HOME_CHANGE.tsv`) |

**Why 0x00B84030 is the destructor of AnimatedMesh.** FableWin.pdb has a destructor of 2DAnimatedMesh too, so the compiler decides. The unit 0x00B81AD0 holds the plain classes of the shared headers, and none of the five classes below MeshBase or above it declares a destructor other than MeshBase's. From that text VC7.1 writes, as Fable.exe has it: in the deleting destructor of 2DAnimatedMesh (0x00B841E0) a call of `??1CEngineClothSimulationAnimatedMesh@@UAE@XZ`; in the deleting destructor of AnimatedMesh (0x00B84190) the same body in place; and one copy of that destructor, which is 0x00B84030. The object holds no destructor of 2DAnimatedMesh. Nothing in the unit steers this: the preprocessed text has no `optimize`, `inline_depth` or `auto_inline` pragma and no `noinline`, and its `__forceinline` functions are the vector arithmetic of `C3DVector` and `CMatrix3x4::SetIdentity`, which no destructor uses.

**Other homes that change more than a spelling**:

| Home | Was | Now |
|---|---|---|
| 0x00B80900 | `CEngineSimulationBase::CEngineSimulationBase()`, public | the same, protected (Ego_r.pdb and FableWin.pdb: `??0CEngineSimulationBase@@IAE@XZ`); no call in Fable.exe |
| 0x00B33520, 0x00B84390 | the destructors of `CEnginePrimitiveRenderer` and `CEngineSubPrimitiveRenderer`, not virtual | the same, virtual: slot 0 of 0x012A1348 and of 0x012A3A28 deletes through them |
| 0x00B86510 | `CMulti_00b866a0::Override_00b866a0`, a stand-in class of two bases | the adjustor thunk of the vector deleting destructor of `CEngineSubPrimitiveRenderer`, slot 0 of its second table |
| 0x00B8B600, 0x00B866A0, 0x00BB6710, 0x00BC99E0 | free functions or members with the made-up name of a deleting destructor | the deleting destructors of `CEnginePrimitiveRenderUtil`, `CEngineSubPrimitiveRenderer`, `CEngineClothRenderer` and `CEnginePrimitiveManagerLines` |
| 0x00B84470 | no landed name; its object held a second copy of the destructor 0x00B84390 | `CEngineSubPrimitiveRenderer::CEngineSubPrimitiveRenderer()`; the destructor is declared there and written by its own row only |
| 0x00BCE070 | the constructor with another parameter type | `CArray<CEngineScene*>&` as in both PDBs |

**Callers.** Every call of a renamed home was looked up in Fable.exe and in the landed objects: all callers are in the kit, or bind the new name already (0x00B33B50 for 0x00BCE070).

**Two new tests.** 0x00B81E60 and 0x00B84030 have the same bytes, and the linker folds them in a test program. So each test goes through the only caller that Fable.exe has: the deleting destructor of StaticMesh for the first, that of 2DAnimatedMesh for the second. It checks that this caller calls the destructor of the name above, the order ClearParticleSims, array, base destructor, and that the object is not freed without bit 0. The old tests checked the order on local classes only.

**One unit for the cloth simulations.** Both PDBs put these functions into Engine_Simulation_Manager.obj. The file of 0x00B81AD0 holds the unit; the others are thin rows on it. `CEngineSimulationManager::GetNextSimStepOffset` is a public inline member in both PDBs and is expanded in 0x00B81AD0 and 0x00B80900.

**0x00987F10 `CSimpleMemoryPool::~CSimpleMemoryPool()` becomes pick-any** (`HOME_CHANGE.tsv`). It is the inline destructor of engine/CSimpleMemoryPool.h. Fable.exe has no call of it and no table word; its body is expanded in the deleting destructor 0x00987F30. FableWin.pdb has the destructor in Engine.obj, but the constructor in lib_simple_memory_pool.obj, the file of the class. Ten landed objects outside the kit hold a copy; all are equal and unused: 0x00AA4170, 0x00B260B0, 0x00B261D0, 0x00B3B8E0, 0x01224450, 0x01224470, 0x01224490, 0x0122AB10, 0x0122AB30 and 0x0122AB50.

**The letter of CShaderBase, open until C_SHADERBASE_1.** Both PDBs declare the destructor of CShaderBase protected; engine/CShaderBase.h declares it public, and the home 0x00987D10 is `??_GCShaderBase@@UAEPAXI@Z` at HEAD. Four rows of this kit hold copies of the destructor and of the deleting destructor under the public letter. 0x00BB5040, 0x00BC7E90 and 0x00BCE070 hold them so at HEAD already. 0x00B8B630 changes: at HEAD it had the PDBs' letter from a class model of its own, now it has the name of its home, as one address has one name. C_SHADERBASE_1 gives the header the PDBs' letter and corrects all rows that see it, these four included.

**One landed row runs with the kit.** 0x00BCE630 is a thin row of a file that the kit changes (0x00BCE070). Its own text stays as it is, and its function keeps Fable.exe's bytes. So the checks below count 33 rows, not 32.

**Tests.** Two test files change, those of 0x00B81E60 and 0x00B84030 (above). The tests of the other rows stay as they are. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00B33520, 0x00B80660, 0x00B806A0, 0x00B80900, 0x00B81AD0, 0x00B81E60, 0x00B81EA0, 0x00B81ED0, 0x00B81F00, 0x00B829D0, 0x00B84030, 0x00B84120, 0x00B84170, 0x00B84190, 0x00B841E0, 0x00B84390, 0x00B84470, 0x00B86510, 0x00B8B630, 0x00B8C790, 0x00B8C7C0, 0x00BB5040, 0x00BB6730, 0x00BC7E90, 0x00BCE070.
- Slot names against the homes: all 1068 slots of the 22 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x01436E68: 10 rows.
The destructor of `CEnginePrimitiveManagerLines` (0x00BC9A00) is not landed; the table 0x012A6990 reaches it through 0x00BC99E0. The other primitive managers and the internal primitives come with later kits.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 33.
- Behaviour tests (`logs/kit_tests.log`): 33 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 33 rows pass, 0 stop.
- Call targets (step 4c): C_PRIMTAB_2: 403 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PRIMTAB_2: 33 rows read, 39 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 33 row objects, 0 clashes; 27 new self names, 23 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 26.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PRIMTAB_2 renamed homes 25 call sites 14 groups to look at 2
- Local classes (`local_models.py`): 32 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 328 names, 2 wrong: `~CShaderBase` and its deleting destructor, see "The letter of CShaderBase" above.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 7 homes, 0x00987F10, 0x00B80660, 0x00B84030, 0x00B8B5E0, 0x00B8B600, 0x00BB6710, 0x00BC99E0, go from strong to pick-any: 3 deleting destructors, 4 with the reason in HOME_CHANGE.tsv (0x00987F10, 0x00B80660, 0x00B84030, 0x00B8B5E0).
- Full gate, all steps, on this stage: GATES_PASS on 3949a659ed (`logs/land_check.log`).

## Landing

- Queue subject: land: particle contexts, cloth simulations and two-base renderers write whole class tables, 32 rows
- Body: The constructors and destructors of the particle contexts, the cloth simulations, the cloth renderer, the billboard generator and the line and flare sprite managers stand on the shared headers, and the class tables they write have all slots of Fable.exe.
