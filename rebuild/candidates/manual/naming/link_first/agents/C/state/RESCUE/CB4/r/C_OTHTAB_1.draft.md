# C_OTHTAB_1: input devices, navigators, memory pools and managers write whole class tables, 77 landed rows

Account C kit (builder CB4), built from the edits of order 2 of the list of faulty class tables, group OTHER: input devices, navigators, memory pools, resource lists, managers and single engine classes. Built at BASESHA. Gated at GATEDSHA. Seventeen shared headers get opt-in switches or are extended, off by default (add-only, no layout changes): engine/CACompressor.h, CAIBrain.h, CEngineScene.h, CEngineSceneEnumeratorResetVisibilityRatio.h, CFailedAllocationHandler.h, CJoystick.h, CJoystickDX.h, CMovableResourceMemoryPool.h, CNavigatorAStar.h, CNavigatorFlyer.h, CNavigatorManager.h, CPhysicsMeshInfo.h, CRenderManagerCore.h, CResourceList.h, CSteeringAgent.h, CSuspendableProcessMicrothread.h and CSystemManager.h. Three are new: engine/CEngineSceneEnumerator.h, engine/CKeyboardDX.h and engine/DirectInputDevice8.h. Members come from the class records of Ego_r.pdb, the virtual functions from the class table in Fable.exe and the PDB names.

**Problem.** These rows were landed with small local classes, so the class tables they write had missing slots or slots without a landed function, and some homes and callees had a made-up name.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES

2. **Not plain renames.** These homes change their signature, their class or what they are, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x006C2E90, 0x0088CF00, 0x009B9270, 0x009E4980, 0x00A19B20, 0x00A62F90, 0x00450BE3 | plain functions or members named ScalarDeletingDestructor | the deleting destructors of `CLevelLoader`, `CAIBrain`, `CDefinitionManager`, `CJoystick`, `CNavigatorFlyer`, `CMovableResourceMemoryPool` and `CGameDefinitionManager`, slot 0 of their tables |
| 0x009B02E0, 0x009E4420, 0x009FC5C0, 0x00450BFF | destructors of `CDefinitionManager`, `CJoystick`, `CResourceList` and `CGameDefinitionManager`, not virtual | the same, virtual |
| 0x00A44A40 | deleting destructor of `CSuspendableProcessMicrothread`, public | the same, protected |
| 0x009D8640 | `DeleteData(IDataHolder*)` | `MicroThread::DeleteMicroThread(MicroThreadInfo*)` |
| 0x00A15670 | `CNavigatorManager(void*, void*, IProvider*)` | `CNavigatorManager(unsigned long, unsigned long*, const CNavigatorManagerExternalInterface&)` |
| 0x00A17590 | C function `CNavigatorManager_AddNewClassType` | virtual member with `const CClassTypeInit&` |
| 0x00A18F00, 0x00A18F20 | stand-ins without the parameters | `CNavigatorFlyer::MoveToNavLineOfSightProximity` and `CalculateRouteFromTo` with the PDB parameters |
| 0x00A19AC0, 0x00A1BFC0 | stand-ins | `CNavigatorBase::CreateLineList` (one PDB, FableWin.pdb) and `CNavigatorAStar::CreateLineList` |
| 0x00A2AA80 | `CPhysicsMeshInfo::CMeshData(unsigned long)` | `CMeshData(const CMeshData*)` |
| 0x00A3AE70 | `CACompressor(void*, unsigned long)` | `CACompressor(void*, long)` |
| 0x00A445D0, 0x00A44740 | `(bool, long, long)`, the second public | `(bool, float, unsigned long)`, the second protected |
| 0x00A66AC0, 0x00AB4700, 0x00AB7900, 0x00AB7930, 0x00AB7940 | plain functions | virtual members of `CKeyboard`, `CMouseDX` and `CJoystickDX` with the PDB signatures |
| 0x00B36C00, 0x00B900A0 | constructor with `void*`; a plain function | `CEngineSceneEnumeratorResetVisibilityRatio(EEngineOcclusionLayer)` (one PDB, FableWin.pdb) and its `ProcessPrimitive` |

3. **Functions of one file.** Where Fable.exe has the destructor expanded in the deleting destructor, constructor, destructor and deleting destructor of the class are one unit: the first is the row's file, the others are thin rows of it (`CKeyboardDX` 0x00AB5FC0, `CJoystickDX` 0x00AB6A90, `CGameDefinitionManager` 0x0044C6C2).

4. **A home that becomes pick-any: 0x00450BFF** `CGameDefinitionManager::~CGameDefinitionManager`. Neither PDB has a class record of `CGameDefinitionManager` (forward reference only), so there is no compiler-generated flag to cite. The evidence is: (1) a destructor written in the file is 121 bytes long and stores the class table 0x01232C24 as its third instruction; Fable.exe has 115 bytes and no store, and the implicit destructor gives exactly these bytes; (2) in Ego_r.pdb the functions of the .cpp file of definition_manager.obj stand together (`ErrorCallback` 1:00050F4E to `InitAndCompile` 1:00050FCA, the constructor among them), and the destructor (1:00053C5E) and the deleting destructor (1:00054179) come some 11,000 bytes later; Fable.exe has the same picture (0x0044C6C2 and 0x0044C72B, then 0x00450BE3 and 0x00450BFF). Its only caller is the deleting destructor. The constructor 0x0044C6C2 keeps its name; its file had a copy of the deleting destructor with 31 bytes instead of 28, which the class table used; it is the 28-byte one now.

5. **Compiler flags of 0x00A44740.** The row was catalogued with /EHsc. With the PDB signature and the shared base class it matches without /EHsc only (130 bytes; with it 175), so the catalogue line changes.

6. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x00450BE3 | 0x0044C6C2 |
| 0x00450BFF | 0x0044C6C2 |
| 0x006C2E90 | 0x006C26B0 |
| 0x0088CF00 | 0x0088BBE0 |
| 0x009B9270 | 0x009B02E0 |
| 0x009E4980 | 0x009E43B0 |
| 0x009FC700 | 0x009FC5C0 |
| 0x00A02DB0 | 0x00A02D20 |
| 0x00A03AA0 | 0x00A02D20 |
| 0x00A0A8F0 | 0x00A0AFE0 |
| 0x00A0B590 | 0x00A0AFE0 |
| 0x00A175A0 | 0x00A15670 |
| 0x00A19B20 | 0x00A18F70 |
| 0x00A2AA80 | 0x00A2B630 |
| 0x00A44A40 | 0x00A44740 |
| 0x00A4EB50 | 0x00A4EB00 |
| 0x00A555A0 | 0x00A4EB00 |
| 0x00A62F90 | 0x00A62E20 |
| 0x00AB5FA0 | 0x00AB5D00 |
| 0x00AB64E0 | 0x00AB5FC0 |
| 0x00AB6A50 | 0x00AB5FC0 |
| 0x00AB7850 | 0x00AB6A90 |
| 0x00AB7950 | 0x00AB6A90 |
| 0x00B36C00 | 0x00B320A0 |

7. **47 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CACompressor.h | 3: 0x009C6F40 0x00A3AE70 0x00A3AEA0 |
| engine/CSuspendableProcessMicrothread.h | 3: 0x00A44620 0x00A44740 0x00A447D0 |
| engine/CJoystickDX.h | 3: 0x00AB7900 0x00AB7930 0x00AB7940 |
| engine/CResource.h | 2: 0x0046649A 0x009FBEC0 |
| engine/CSystemManager.h, fable_string.h | 2: 0x009A5800 0x009A7440 |
| engine/CFailedAllocationHandler.h | 2: 0x009B02E0 0x009B0470 |
| engine/CResourceList.h | 2: 0x009FC570 0x009FC5C0 |
| engine/CMouseDX.h | 2: 0x00AB4700 0x00AB5D00 |
| engine/CIVCountedPointeeBase.h, rebuild_abi.h | 1: 0x004664E0 |
| engine/CLevelLoader.h, fable_string.h | 1: 0x006C26B0 |
| engine/CAIBrain.h, engine/CAIStateGroupBase.h, engine/CBrainUpdateZone.h, engine/campfire_types.h, fable_string.h | 1: 0x0088BBE0 |
| engine/CAIBrain.h, engine/CBrainUpdateZone.h, engine/campfire_types.h, fable_string.h | 1: 0x0088C160 |
| engine/CInputEvent.h, engine/CJoystick.h, engine/CMaintainedEvent.h, stlport/fable_containers.h | 1: 0x009E43B0 |
| engine/CJoystick.h | 1: 0x009E4420 |
| engine/CResourceBank.h | 1: 0x009FC5F0 |
| engine/CHandleBasedMemoryPool.h | 1: 0x00A02D20 |
| engine/CRenderManagerCore.h | 1: 0x00A0AFE0 |
| engine/CAsyncLoadingMemoryPool.h | 1: 0x00A14B40 |
| engine/CGameNavigatorManagerExternalInterface.h, engine/CNavQuadTreeMap.h, engine/CNavigatorManager.h, fable_string.h, stlport/fable_containers.h | 1: 0x00A15670 |
| engine/CNavigatorManager.h | 1: 0x00A17590 |
| engine/C2DVector.h, stlport/fable_containers.h | 1: 0x00A18F00 |
| engine/C2DVector.h, engine/CNavigatorFlyer.h, stlport/fable_containers.h | 1: 0x00A18F20 |
| engine/CNavigatorFlyer.h, engine/CNavigatorManager.h, fable_string.h | 1: 0x00A18F70 |
| engine/C3DVector.h, engine/CNavigatorBase.h, stlport/fable_containers.h | 1: 0x00A19AC0 |
| engine/C3DVector.h, engine/CNavigatorAStar.h | 1: 0x00A1BFC0 |
| engine/CNavigatorAStar.h | 1: 0x00A1CA70 |
| engine/CNavigatorAStar.h, stlport/fable_map.h | 1: 0x00A1CB40 |
| engine/C3DAnimationInfo.h, engine/C3DMeshInfo.h, engine/CBankFileDataTypeCount.h, engine/CMeshDataBank.h, engine/CPhysicsMeshInfo.h | 1: 0x00A2B630 |
| engine/CASuspendableProcess.h | 1: 0x00A445D0 |
| engine/C3DAnimationStats.h, engine/C3DVector.h | 1: 0x00A4EB00 |
| engine/CInputEvent.h, engine/CKeyboard.h, engine/CMaintainedEvent.h, stlport/fable_containers.h | 1: 0x00A66AC0 |
| engine/CMouseDX.h, engine/DirectInputDevice8.h | 1: 0x00AB5320 |
| engine/CInputManager.h, engine/CKeyboardDX.h | 1: 0x00AB5FC0 |
| engine/CEngineSceneEnumerator.h | 1: 0x00B31D80 |
| engine/CEngineScene.h, engine/CEngineSceneEnumeratorResetVisibilityRatio.h | 1: 0x00B320A0 |
| engine/CEngineSceneEnumeratorResetVisibilityRatio.h | 1: 0x00B900A0 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB; the new names are (raw search of Ego_r.pdb, Ego_d.pdb and FableWin.pdb), 0x00A19AC0 and 0x00B36C00 in FableWin.pdb alone.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. 0x00A3AEA0 calls `vector<unsigned char>::resize(unsigned, const unsigned char&)` 0x00486189, a home this kit does not change; the PDBs hold `resize(unsigned)` and `resize(unsigned, unsigned char)` of the same class.

**Rows (77)**


**Own functions.** All 77 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** Callers that bind a home of this kit by another stand-in name, none of them a name that this kit retires, are in OPEN_CALLERS.tsv (0x00A148D0, 0x00A6BCD0 and 0x00B3B240). 0x00A1CBF0 keeps its landed name `CNavigatorAStar::Create` with pointer parameters; both PDBs have `(CNavigatorManager&, const CNavigatorExternalInterface&)` and `CNavigatorAStar*` as the result. Its only caller is 0x006CC6B0; home and caller follow together in a name kit. The variable 0x013D283C (`g_NumMicrothreads`) keeps a descriptive name.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: input devices, navigators and managers write whole class tables, 77 rows (C_OTHTAB_1)`
- Body: `The constructors, destructors and deleting destructors of these classes stand on the shared headers, and the class tables they write have all slots of Fable.exe.`
