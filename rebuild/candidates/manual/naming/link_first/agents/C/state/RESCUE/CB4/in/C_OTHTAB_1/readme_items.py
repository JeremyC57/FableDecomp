SW='with switches of the shared headers'
SOURCE='order 2 of the list of faulty class tables, group OTHER: input devices, navigators, memory pools, resource lists, managers and single engine classes'
HEADERS='''Seventeen shared headers get opt-in switches or are extended, off by default (add-only, no layout changes): engine/CACompressor.h, CAIBrain.h, CEngineScene.h, CEngineSceneEnumeratorResetVisibilityRatio.h, CFailedAllocationHandler.h, CJoystick.h, CJoystickDX.h, CMovableResourceMemoryPool.h, CNavigatorAStar.h, CNavigatorFlyer.h, CNavigatorManager.h, CPhysicsMeshInfo.h, CRenderManagerCore.h, CResourceList.h, CSteeringAgent.h, CSuspendableProcessMicrothread.h and CSystemManager.h. Three are new: engine/CEngineSceneEnumerator.h, engine/CKeyboardDX.h and engine/DirectInputDevice8.h. Members come from the class records of Ego_r.pdb, the virtual functions from the class table in Fable.exe and the PDB names.'''
TITLE='input devices, navigators, memory pools and managers write whole class tables, NROWS landed rows'
PROBLEM='These rows were landed with small local classes, so the class tables they write had missing slots or slots without a landed function, and some homes and callees had a made-up name.'
DIRECTION='No old name is in a PDB; the new names are (raw search of Ego_r.pdb, Ego_d.pdb and FableWin.pdb), 0x00A19AC0 and 0x00B36C00 in FableWin.pdb alone.'
SIGS='''0x00A3AEA0 calls `vector<unsigned char>::resize(unsigned, const unsigned char&)` 0x00486189, a home this kit does not change; the PDBs hold `resize(unsigned)` and `resize(unsigned, unsigned char)` of the same class.'''
SUBJECT='input devices, navigators and managers write whole class tables, NROWS rows'
BODY='The constructors, destructors and deleting destructors of these classes stand on the shared headers, and the class tables they write have all slots of Fable.exe.'
OPEN='''Callers that bind a home of this kit by another stand-in name, none of them a name that this kit retires, are in OPEN_CALLERS.tsv (0x00A148D0, 0x00A6BCD0 and 0x00B3B240). 0x00A1CBF0 keeps its landed name `CNavigatorAStar::Create` with pointer parameters; both PDBs have `(CNavigatorManager&, const CNavigatorExternalInterface&)` and `CNavigatorAStar*` as the result. Its only caller is 0x006CC6B0; home and caller follow together in a name kit. The variable 0x013D283C (`g_NumMicrothreads`) keeps a descriptive name.'''
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**Not plain renames.** These homes change their signature, their class or what they are, each by the PDB line and by the bytes:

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
| 0x00A445D0, 0x00A44740 | `(bool, long, long)`, the second public | `(bool, long, float)`, the second protected |
| 0x00A66AC0, 0x00AB4700, 0x00AB7900, 0x00AB7930, 0x00AB7940 | plain functions | virtual members of `CKeyboard`, `CMouseDX` and `CJoystickDX` with the PDB signatures |
| 0x00B36C00, 0x00B900A0 | constructor with `void*`; a plain function | `CEngineSceneEnumeratorResetVisibilityRatio(EEngineOcclusionLayer)` (one PDB, FableWin.pdb) and its `ProcessPrimitive` |''',
'''**Functions of one file.** Where Fable.exe has the destructor expanded in the deleting destructor, constructor, destructor and deleting destructor of the class are one unit: the first is the row's file, the others are thin rows of it (`CKeyboardDX` 0x00AB5FC0, `CJoystickDX` 0x00AB6A90, `CGameDefinitionManager` 0x0044C6C2).''',
'''**A home that becomes pick-any: 0x00450BFF** `CGameDefinitionManager::~CGameDefinitionManager` (on the MAY list). Neither PDB has a class record of `CGameDefinitionManager` (forward reference only), so there is no compiler-generated flag to cite. The evidence is: (1) a destructor written in the file is 121 bytes long and stores the class table 0x01232C24 as its third instruction; Fable.exe has 115 bytes and no store, and the implicit destructor gives exactly these bytes: it is implicit in Fable.exe (115 bytes, no store of the class table; Ego_r.pdb is cited here for the order of the functions only, its build has 121 bytes for this destructor and may have had a body in the class, which would be pick-any too); (2) in Ego_r.pdb the functions of the .cpp file of definition_manager.obj stand together (`ErrorCallback` 1:00050F4E to `InitAndCompile` 1:00050FCA, the constructor among them), and the destructor (1:00053C5E) and the deleting destructor (1:00054179) come some 11,000 bytes later; Fable.exe has the same picture (0x0044C6C2 and 0x0044C72B, then 0x00450BE3 and 0x00450BFF). Its only caller is the deleting destructor. The constructor 0x0044C6C2 keeps its name; its file had a copy of the deleting destructor with 31 bytes instead of 28, which the class table used; it is the 28-byte one now.''',
'''**Compiler flags of 0x00A44740.** The row was catalogued with /EHsc. With the PDB signature and the shared base class it matches without /EHsc only (130 bytes; with it 175), so the catalogue line changes.''',
]
