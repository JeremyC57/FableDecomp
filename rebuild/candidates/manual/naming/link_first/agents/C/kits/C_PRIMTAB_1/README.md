# C_PRIMTAB_1: primitive managers, engine components and the local detail cache map write whole class tables, 30 landed rows

Account C kit (builder CB4), built from the edits of order 2 of the list of faulty class tables, group OTHER: the primitive managers, the engine components and the local detail cache map. Built at 99ac11addb. Gated at dd843153fe. Four shared headers get opt-in switches, off by default (add-only, no layout changes): engine/CEnginePrimitiveManagerDecal.h, engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h, engine/CEnginePrimitiveManagerRepeatedZSprites.h and engine/CLocalDetailCacheMap.h. The last one declares three functions (`Update` of the map and of the tree element, `StaticUpdate` of the collection group). Each of the other three switches gives the members, or the rest of the virtual list, with the types and names of Ego_r.pdb.

**Problem.** These rows were landed with small local classes. Their class tables had fewer slots than Fable.exe has, or slots that named functions of other classes, and some callees had a made-up name.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Two rows that write no class table.** 0x00BDEBF0 (`CQuadTreeElement::Update`) and its caller 0x00BDED90 (`CLocalDetailCacheMap::Update`) called the tree element without its outer class. The first bound the old name of 0x00BDE020, which this kit retires, so both stand on engine/CLocalDetailCacheMap.h now. 0x00BDEBF0 takes its whole name `?Update@CQuadTreeElement@CLocalDetailCacheMap@@...` (both PDBs); it has two callers, itself and 0x00BDED90.

2. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x0122F84C `CSurface` | 1 | 1 slot, 1 unnamed | right | 0x00B898D0 |
| 0x0129A030 `CShaderBase` | 3 | 1 slot, 1 unnamed | right | 0x00B898D0 0x00B90270 0x00B99D90 0x00B9C6D0 0x00BABB50 0x00BAC970 0x00BBA480 0x00BBBBC0 0x00BC5420 |
| 0x0129A054 `CPixelShader` | 3 | 1 slot, 1 unnamed | right | 0x00B898D0 0x00B99D90 0x00B9C6D0 0x00BABB50 0x00BAC970 0x00BBA480 0x00BBBBC0 0x00BC5420 |
| 0x0129B3D0 `CVertexShader` | 3 | 1 slot, 1 unnamed | right | 0x00B898D0 0x00B90270 0x00B99D90 0x00B9C6D0 0x00BABB50 0x00BAC970 0x00BBA480 0x00BBBBC0 0x00BC5420 |
| 0x0129B860 `CMovableResource` | 4 | 4 slots, 1 wrong, 2 unnamed | right | 0x00BABB50 0x00BAC970 0x00BBA480 0x00BBBBC0 0x00BC5420 0x00BDDE80 0x00BDDF30 0x00BDDFB0 0x00BDE390 0x00BDF9E0 0x00BDFA10 |
| 0x0129BA08 `CVertexBufferBase` | 5 | 1 slot | right | 0x00BABB50 0x00BAC970 0x00BBA480 0x00BBBBC0 |
| 0x0129BA20 `CVertexBufferWin32` | 5 | 1 slot | right | 0x00BABB50 0x00BAC970 0x00BBA480 0x00BBBBC0 0x00BC5420 |
| 0x0129EF2C `CIndexBuffer` | 4 | 1 slot | right | 0x00BABB50 0x00BAC970 0x00BBA480 0x00BBBBC0 0x00BC5420 |
| 0x012A0E7C `CEngineStateBlockSolid` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0E84 `CEngineStateBlockSolid2X` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0E8C `CEngineStateBlockAlpha` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0E94 `CEngineStateBlockAlpha2X` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0E9C `CEngineStateBlockAdditiveAlpha` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0EA4 `CEngineStateBlockAddSmoothAlpha` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0EAC `CEngineStateBlockAlpha2XTFactor` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0EB4 `CEngineStateBlockDiffuseOnly` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0EBC `CEngineStateBlockDiffuse2X` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0EC4 `CEngineStateBlockDiffuseEnv2X` | 1 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A0ECC `CEngineStateBlocks` | 13 | 1 slot, 1 unnamed | right | 0x00B28BC0 0x00B28CF0 |
| 0x012A2544 `CEngineComponent` | 13 | 1 slot, 1 unnamed | right | 0x00B59710 0x00B59730 0x00B59780 |
| 0x012A3B6C `CEngineScreenEffectOutlineGlow` | 13 | 14 slots, 4 wrong | right | 0x00B898D0 |
| 0x012A3C68 `CEngineEnvironment` | 13 | 2 slots, 2 unnamed | right | 0x00B8CEE0 0x00B8CFD0 |
| 0x012A3E9C `CEnginePrimitiveManagerRepeatedStaticMeshes` | 13 | 1 slot | right | 0x00B99D90 0x00B9C6D0 |
| 0x012A5314 `CEnginePrimitiveManagerRepeatedZSprites` | 13 | 1 slot | right | 0x00BABB50 0x00BAC970 |
| 0x012A5B6C `CEnginePrimitiveManagerDecal` | 13 | 1 slot | right | 0x00BBA480 0x00BBBBC0 |
| 0x012A7DDC `CLocalDetailCacheMap::CObjectCacheGroupCollection` | 4 | 1 slot | right | 0x00BDDE80 0x00BDE390 0x00BDF9E0 |
| 0x012A7DF0 `CLocalDetailCacheMap::CQuadTreeElement` | 4 | 1 slot, 1 unnamed | right | 0x00BDDF30 0x00BDDFB0 0x00BDFA10 |

1 more tables have every slot right, as at HEAD.

3. **Not plain renames.** These homes change their signature or their class, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x00B59730 | `CEngineComponent::~CEngineComponent()`, not virtual | the same, virtual (slot 0 of table 0x012A2544 deletes through it) |
| 0x00B28CF0 | `CEngineStateBlocks::ScalarDeletingDestructor(unsigned int)` | the deleting destructor of `CEngineStateBlocks`, slot 0 of table 0x012A0ECC |
| 0x00B8CFD0 | `CEngineEnvironment::ScalarDeletingDestructor(unsigned int)` | the deleting destructor of `CEngineEnvironment` |
| 0x00B99D90 | parameter `CEngineSceneArray*` | parameter `CArray<CEngineScene*>&` |
| 0x00BDDA50, 0x00BDDD10, 0x00BDE020, 0x00BDFA10 | the class `CQuadTreeElement` without its outer class, or the deleting destructor as a plain function | the nested class `CLocalDetailCacheMap::CQuadTreeElement`; Ego_r.pdb and FableWin.pdb have it, for example `??0CQuadTreeElement@CLocalDetailCacheMap@@QAE@PAV1@JJJJ@Z`; `CanRelocateData` is virtual, table 0x012A7DF0 |
| 0x00BDF9E0 | no name of its own | the deleting destructor of `CLocalDetailCacheMap::CObjectCacheGroupCollection` |

4. **Callers.** Every call of a renamed home was looked up in Fable.exe and in the landed objects. 0x00B59730 has 30 call sites in 29 landed rows. 27 rows bind the virtual name already; 0x00B8CFD0 and 0x00B28CF0 are in the kit. They called it `CEngineEnvironment::Dtor` and `CEngineStateBlocks::Dtor`; retail has no such functions, the implicit destructors of both classes are folded into their deleting destructors. 0x00BDE020 `UnloadStaticContents` calls 0x00BDDA50 and had the class without its outer class too; it joins the kit with its new name and with its caller 0x00BDE160.

5. **Copies of the new names in other rows, cured in the kit.** 0x00BDDF30 (constructor of `CQuadTreeElement`) and 0x00BDE390 `LoadStaticContents` wrote deleting destructors of `CQuadTreeElement` and `CObjectCacheGroupCollection` that called the global `operator delete`; both nested classes have their own (`??3...@CLocalDetailCacheMap@@SIXPAX@Z` in FableWin.pdb), and Fable.exe expands it in 0x00BDFA10 and 0x00BDF9E0. The two rows have it now, and the copies equal their homes. 0x00BDDB90 `ClearCache` and 0x00BDDC00 `Clear` held an equal copy of 0x00BDDA50 `RemoveObjectCollections`, written as inline. The three functions stand in one file now, in the order of Fable.exe (both PDBs have them in Engine_Local_Detail_Cache.obj): 0x00BDDA50 is defined once, strong as at HEAD, VC7.1 expands it in the two later functions by itself, and these two are thin rows. 0x00BDDFB0 and 0x00BDE020 call it by its declaration, as Fable.exe does.

6. **Constructor and destructor in one file.** Retail calls 0x00B59730 out of line, and its own deleting destructor 0x00B59780 expands it. So the file of 0x00B59730 holds the constructor too, and 0x00B59710 and 0x00B59780 are rows of the same unit.

7. **Two tests changed.** 0x00BDE390: the row defines the nested class's own `operator delete` now, so the stand-ins the old test had for it are gone; the test counts `FreeVirtual` in place of them and has one check more. 0x00B28CF0: the old test only printed its line. The new one links the row with the constructor and checks the size, the ten state blocks through their own tables, slot 10, and that slot 0 runs the destructor of the base once and returns the object.

8. **Line to take out** of rebuild/oracles/reloc_bindings.tsv at the landing (tab-separated; a kit can only add lines): `??1CEngineComponent@@UAE@XZ	00b59730	00b33520`. It was needed while the home had the other name. The 26 other landed rows that bind the virtual name do without one.

9. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x00B28CF0 | 0x00B28BC0 |
| 0x00B59710 | 0x00B59730 |
| 0x00B59780 | 0x00B59730 |
| 0x00B8CFD0 | 0x00B8CEE0 |
| 0x00B9C6D0 | 0x00B99D90 |
| 0x00BAC970 | 0x00BABB50 |
| 0x00BBBBC0 | 0x00BBA480 |
| 0x00BDF9E0 | 0x00BDDE80 |
| 0x00BDFA10 | 0x00BDDFB0 |
| 0x00BDDB90 | 0x00BDDA50 |
| 0x00BDDC00 | 0x00BDDA50 |

10. **17 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CEngineLandscapeMemoryManager.h, engine/CEngineLandscapeRenderer.h, engine/CEngineStaticMapFileBlockManager.h, engine/CLocalDetailCacheMap.h, stlport/fable_containers.h | 3: 0x00BDDE80 0x00BDDFB0 0x00BDE020 |
| engine/CEngineStateBlocks.h | 1: 0x00B28BC0 |
| engine/CEngineComponent.h | 1: 0x00B59730 |
| engine/CEngineScreenEffectOutlineGlow.h, fable_string.h | 1: 0x00B898D0 |
| engine/CEngineEnvironment.h, fable_compiler.h | 1: 0x00B8CEE0 |
| engine/CEnginePrimitiveManagerOcclusionBase.h, engine/CShaderResource.h | 1: 0x00B90270 |
| engine/CDisplayManager.h, engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h, engine/Direct3D9Types.h, fable_compiler.h | 1: 0x00B99D90 |
| engine/CEnginePrimitiveManagerRepeatedZSprites.h, fable_compiler.h | 1: 0x00BABB50 |
| engine/CEnginePrimitiveManagerDecal.h, fable_compiler.h | 1: 0x00BBA480 |
| fable_string.h | 1: 0x00BC5420 |
| engine/CEngineStaticMapFileBlockManager.h, engine/CLocalDetailCacheMap.h, engine/CMemoryDataInputStream.h, stlport/fable_containers.h | 1: 0x00BDDA50 |
| engine/CEngineStaticMapFileBlockManager.h | 1: 0x00BDE160 |
| engine/CEngineLandscapeMemoryManager.h, engine/CEngineLandscapeRenderer.h, engine/CEngineStaticMapFileBlockManager.h, stlport/fable_containers.h | 1: 0x00BDDF30 |
| engine/CLocalDetailCacheMap.h, stlport/fable_containers.h | 1: 0x00BDEBF0 |
| engine/CEngineStaticMapFileBlockManager.h, engine/CLocalDetailCacheMap.h, stlport/fable_containers.h | 1: 0x00BDED90 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB; every new name is (raw search of Ego_r.pdb, Ego_d.pdb and FableWin.pdb).

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. There are none.

**Rows (30)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00B28BC0 | (caller) | own name unchanged; new callee names: 0x00B59710 | |
| 0x00B28CF0 | `CEngineStateBlocks::ScalarDeletingDestructor(unsigned int)` | `CEngineStateBlocks::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00B59710 | (caller) | own name unchanged; new callee names: none | |
| 0x00B59730 | `CEngineComponent::~CEngineComponent(void)` | `CEngineComponent::~CEngineComponent(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00B59780 | (caller) | own name unchanged; new callee names: none | |
| 0x00B898D0 | (caller) | own name unchanged; new callee names: 0x013CB508 | |
| 0x00B8CEE0 | (caller) | own name unchanged; new callee names: 0x00B59710 | |
| 0x00B8CFD0 | `CEngineEnvironment::ScalarDeletingDestructor(unsigned int)` | `CEngineEnvironment::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x00B90270 | (caller) | own name unchanged; new callee names: 0x00A5D5F0, 0x009CCDC0, 0x00A24280, 0x00A25E70 | |
| 0x00B99D90 | `CEnginePrimitiveManagerRepeatedStaticMeshes::CEnginePrimitiveManagerRepeatedStaticMeshes(CEngineSceneArray *)` | `CEnginePrimitiveManagerRepeatedStaticMeshes::CEnginePrimitiveManagerRepeatedStaticMeshes(CArray<CEngineScene *> &)` | Ego_r.pdb and FableWin.pdb |
| 0x00B9C6D0 | (caller) | own name unchanged; new callee names: none | |
| 0x00BABB50 | (caller) | own name unchanged; new callee names: 0x00BACD80 | |
| 0x00BAC970 | (caller) | own name unchanged; new callee names: none | |
| 0x00BBA480 | (caller) | own name unchanged; new callee names: none | |
| 0x00BBBBC0 | (caller) | own name unchanged; new callee names: none | |
| 0x00BC5420 | (caller) | own name unchanged; new callee names: 0x0129A054, 0x0129A030, 0x0129B3D0 | |
| 0x00BDDA50 | `CQuadTreeElement::RemoveObjectCollections(void)` | `CLocalDetailCacheMap::CQuadTreeElement::RemoveObjectCollections(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00BDDD10 | `CQuadTreeElement::CanRelocateData(long) const` | `CLocalDetailCacheMap::CQuadTreeElement::CanRelocateData(long) const` | Ego_r.pdb and FableWin.pdb |
| 0x00BDDE80 | (caller) | own name unchanged; new callee names: none | |
| 0x00BDDFB0 | `CQuadTreeElement::~CQuadTreeElement(void)` | `CLocalDetailCacheMap::CQuadTreeElement::~CQuadTreeElement(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00BDE020 | `CQuadTreeElement::UnloadStaticContents(CEngineStaticMapFileBlockManager *)` | `CLocalDetailCacheMap::CQuadTreeElement::UnloadStaticContents(CEngineStaticMapFileBlockManager *)` | Ego_r.pdb and FableWin.pdb |
| 0x00BDE160 | (caller) | own name unchanged; new callee names: 0x00BDE020 | |
| 0x00BDF9E0 | (caller) | own name unchanged; new callee names: none | |
| 0x00BDFA10 | `CLocalDetailCacheMap::CQuadTreeElement::ScalarDeletingDestructor(unsigned int)` | `CLocalDetailCacheMap::CQuadTreeElement::deleting destructor(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x00BDDB90 | (caller) | own name unchanged; new callee names: none | |
| 0x00BDDC00 | (caller) | own name unchanged; new callee names: none | |
| 0x00BDDF30 | (caller) | own name unchanged; new callee names: none | |
| 0x00BDE390 | (caller) | own name unchanged; new callee names: none | |
| 0x00BDEBF0 | `CQuadTreeElement::Update(CEngineStaticMapFileBlockManager *, CObjectTypeCollectionPalette const &, double)` | `CLocalDetailCacheMap::CQuadTreeElement::Update(CEngineStaticMapFileBlockManager *, CLocalDetailCacheMap::CObjectTypeCollectionPalette const &, double)` | Ego_r.pdb and FableWin.pdb |
| 0x00BDED90 | (caller) | own name unchanged; new callee names: none | |

**Own functions.** All 30 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 708b09973c: pre-check PASS; step 4: 36 of 36 rows; step 4c: 376 references, 0 BAD; step 4d: 32 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 32 OK. Behaviour tests, `logs/kit_tests.log`: 32 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** The manager classes around 0x00BB5040 and 0x00BB6710 (particle context, cloth renderer) come with a later kit. So do the other classes derived from `CEngineComponent`.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing

- Queue subject: `land: primitive managers, engine components and local detail cache map write whole class tables, 30 rows (C_PRIMTAB_1)`
- Body: `The constructors and destructors of the primitive managers, the engine components and the nested classes of the local detail cache map stand on the shared headers, and the class tables they write have all slots of Fable.exe.`
