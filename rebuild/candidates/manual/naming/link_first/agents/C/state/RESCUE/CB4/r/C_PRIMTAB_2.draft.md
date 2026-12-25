# C_PRIMTAB_2: particle contexts, cloth simulations and two-base renderers write whole class tables, 31 landed rows

Account C kit (builder CB4), built from the edits of order 2 of the list of faulty class tables, group OTHER: the particle contexts, the cloth simulations and the renderers that derive from two bases. The rows of the resting name kits C_CLOTHSIM_1 (14 rows, whole) and C_BILLBOARD_1 (8 rows, whole) are in it, with 0x00BB5040 of C_NONAME_4, 0x00BC7E90 of C_SHADERNAMES_1 and four rows of C_CALLERNAMES_5. Built at BASESHA. Gated at GATEDSHA. Three shared headers are new: engine/CEngineClothSimulationStaticMesh.h, engine/CEngineClothSimulationAnimatedMesh.h and engine/CEngineClothSimulation2DAnimatedMesh.h (classes of Ego_r.pdb and FableWin.pdb). Five get opt-in switches, off by default (add-only, no layout changes): engine/CEngineClothRenderer.h, engine/CEnginePrimitiveManagerFlareSprites.h, engine/CEngineSimulationBase.h, engine/CEngineSimulationManager.h and engine/CParticleContext.h.

**Problem.** These rows were landed with small local classes. Their class tables had fewer slots than Fable.exe has, or slots that named functions of other classes, and some callees had a made-up name.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES

2. **Two destructors belong to the base class.** Each home had the name of the derived class whose deleting destructor calls it. Those derived classes have no written destructor, so VC7.1 calls the destructor of the base there:

| Home | Was | Now | Evidence |
|---|---|---|---|
| 0x00B81E60 | `CEngineClothSimulationStaticMesh::~CEngineClothSimulationStaticMesh()` | `CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase()` | it stores the table 0x012A3924, whose type descriptor names MeshBase; both PDBs flag it as written by hand (compgen=0) and those of the derived classes as made by the compiler; it stands among the written functions, behind `ClearParticleSims` (0x00B81D60), while the compiler's stand at 0x00B84xxx; only 0x00B84170 calls it. It stays a strong home |
| 0x00B84030 | `CEngineClothSimulation2DAnimatedMesh::~CEngineClothSimulation2DAnimatedMesh()` | `CEngineClothSimulationAnimatedMesh::~CEngineClothSimulationAnimatedMesh()` | 2DAnimatedMesh derives from AnimatedMesh in both PDBs; the object of the unit has the function under this name and none for 2DAnimatedMesh; only 0x00B841E0 calls it, while the deleting destructor of AnimatedMesh (0x00B84190) expands its own. It becomes pick-any (`HOME_CHANGE.tsv`) |

3. **Why 0x00B84030 is the destructor of AnimatedMesh.** FableWin.pdb has a destructor of 2DAnimatedMesh too, so the compiler decides. The unit 0x00B81AD0 holds the plain classes of the shared headers, and none of the five classes below MeshBase or above it declares a destructor other than MeshBase's. From that text VC7.1 writes, as Fable.exe has it: in the deleting destructor of 2DAnimatedMesh (0x00B841E0) a call of `??1CEngineClothSimulationAnimatedMesh@@UAE@XZ`; in the deleting destructor of AnimatedMesh (0x00B84190) the same body in place; and one copy of that destructor, which is 0x00B84030. The object holds no destructor of 2DAnimatedMesh. Nothing in the unit steers this: the preprocessed text has no `optimize`, `inline_depth` or `auto_inline` pragma and no `noinline`, and its `__forceinline` functions are the vector arithmetic of `C3DVector` and `CMatrix3x4::SetIdentity`, which no destructor uses.

4. **Other homes that change more than a spelling**:

| Home | Was | Now |
|---|---|---|
| 0x00B80900 | `CEngineSimulationBase::CEngineSimulationBase()`, public | the same, protected (Ego_r.pdb and FableWin.pdb: `??0CEngineSimulationBase@@IAE@XZ`); no call in Fable.exe |
| 0x00B33520, 0x00B84390 | the destructors of `CEnginePrimitiveRenderer` and `CEngineSubPrimitiveRenderer`, not virtual | the same, virtual: slot 0 of 0x012A1348 and of 0x012A3A28 deletes through them |
| 0x00B86510 | `CMulti_00b866a0::Override_00b866a0`, a stand-in class of two bases | the adjustor thunk of the vector deleting destructor of `CEngineSubPrimitiveRenderer`, slot 0 of its second table |
| 0x00B8B600, 0x00B866A0, 0x00BB6710, 0x00BC99E0 | free functions or members with the made-up name of a deleting destructor | the deleting destructors of `CEnginePrimitiveRenderUtil`, `CEngineSubPrimitiveRenderer`, `CEngineClothRenderer` and `CEnginePrimitiveManagerLines` |
| 0x00BCE070 | the constructor with another parameter type | `CArray<CEngineScene*>&` as in both PDBs |

5. **Callers.** Every call of a renamed home was looked up in Fable.exe and in the landed objects: all callers are in the kit, or bind the new name already (0x00B33B50 for 0x00BCE070).

6. **Two new tests.** 0x00B81E60 and 0x00B84030 have the same bytes, and the linker folds them in a test program. So each test goes through the only caller that Fable.exe has: the deleting destructor of StaticMesh for the first, that of 2DAnimatedMesh for the second. It checks that this caller calls the destructor of the name above, the order ClearParticleSims, array, base destructor, and that the object is not freed without bit 0. The old tests checked the order on local classes only.

7. **One unit for the cloth simulations.** Both PDBs put these functions into Engine_Simulation_Manager.obj. The file of 0x00B81AD0 holds the unit; the others are thin rows on it. `CEngineSimulationManager::GetNextSimStepOffset` is a public inline member in both PDBs and is expanded in 0x00B81AD0 and 0x00B80900.

8. **0x00987F10 `CSimpleMemoryPool::~CSimpleMemoryPool()` becomes pick-any** (`HOME_CHANGE.tsv`). It is the inline destructor of engine/CSimpleMemoryPool.h. Fable.exe has no call of it and no table word; its body is expanded in the deleting destructor 0x00987F30. FableWin.pdb has the destructor in Engine.obj, but the constructor in lib_simple_memory_pool.obj, the file of the class. Ten landed objects outside the kit hold a copy; all are equal and unused: 0x00AA4170, 0x00B260B0, 0x00B261D0, 0x00B3B8E0, 0x01224450, 0x01224470, 0x01224490, 0x0122AB10, 0x0122AB30 and 0x0122AB50.

9. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x00B80660 | 0x00B81AD0 |
| 0x00B806A0 | 0x00B81AD0 |
| 0x00B80900 | 0x00B81AD0 |
| 0x00B81E60 | 0x00B81AD0 |
| 0x00B81EA0 | 0x00B81AD0 |
| 0x00B81ED0 | 0x00B81AD0 |
| 0x00B81F00 | 0x00B81AD0 |
| 0x00B829D0 | 0x00B81AD0 |
| 0x00B84030 | 0x00B81AD0 |
| 0x00B84120 | 0x00B81AD0 |
| 0x00B84170 | 0x00B81AD0 |
| 0x00B84190 | 0x00B81AD0 |
| 0x00B841E0 | 0x00B81AD0 |
| 0x00B86510 | 0x00B84390 |
| 0x00B866A0 | 0x00B84390 |
| 0x00B8B5E0 | 0x00B8B630 |
| 0x00B8B600 | 0x00B8B630 |
| 0x00B8C790 | 0x00B8B630 |
| 0x00B8C7A0 | 0x00B8B630 |
| 0x00B8C7C0 | 0x00B8B630 |
| 0x00BB6710 | 0x00BB5040 |
| 0x00BB6730 | 0x00BB5040 |
| 0x00BC99E0 | 0x00BC7E90 |

10. **7 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CEngineComponent.h | 2: 0x00B33520 0x00B84390 |
| engine/CSimpleMemoryPool.h | 1: 0x00987F10 |
| engine/CEngineClothSimulation2DAnimatedMesh.h, engine/CEngineClothSimulationStaticMesh.h, engine/CEngineInternalPrimitiveAnimatedMesh.h, engine/CEngineInternalPrimitiveStaticMesh.h, engine/CEngineSimulationManager.h | 1: 0x00B81AD0 |
| engine/CEngineBillboardGenerator.h, engine/CEngineResourceManager.h, engine/CPixelShader.h, engine/CShaderResource.h, engine/CVertexShader.h, fable_string.h | 1: 0x00B8B630 |
| engine/CEnginePrimitiveManagerLines.h | 1: 0x00BC7E90 |
| engine/CEnginePrimitiveManagerFlareSprites.h | 1: 0x00BCE070 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Ten old names are in no PDB and their new names are. Two homes change from one PDB name to another, each with its caller; the evidence is in point 2.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. There are none.

**Rows (31)**


**Own functions.** All 31 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** The destructor of `CEnginePrimitiveManagerLines` (0x00BC9A00) is not landed; the table 0x012A6990 reaches it through 0x00BC99E0. The other primitive managers and the internal primitives come with later kits.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: particle contexts, cloth simulations and two-base renderers write whole class tables, 31 rows (C_PRIMTAB_2)`
- Body: `The constructors and destructors of the particle contexts, the cloth simulations, the cloth renderer, the billboard generator and the line and flare sprite managers stand on the shared headers, and the class tables they write have all slots of Fable.exe.`
