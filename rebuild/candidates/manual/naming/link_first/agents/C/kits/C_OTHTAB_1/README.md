# C_OTHTAB_1: input devices, navigators, memory pools and managers write whole class tables, 117 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

117 rows. 46 functions take another name; the others keep theirs and only call by better names. Shared headers: 23 edited, 8 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_OTHTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00450BE3 | `void * CGameDefinitionManager_scalar_deleting_destructor(void *, int, unsigned int)` | `void * CGameDefinitionManager::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00450BFF | `CGameDefinitionManager::~CGameDefinitionManager(void)` | `CGameDefinitionManager::~CGameDefinitionManager(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0069E790 | `void * CGameCameraManager::ScalarDeletingDestructor(unsigned int)` | `void * CGameCameraManager::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006C2E90 | `void * CLevelLoader_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CLevelLoader::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008116D0 | `CEventShownItem::~CEventShownItem(void)` | `NEntityEvents::CEventShownItem::~CEventShownItem(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00812130 | `void * CEventShownItem_scalar_deleting_destructor(CEventShownItem *, int, unsigned int)` | `void * NEntityEvents::CEventShownItem::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B010 | `NEntityEvents::CEventExpressionPerformedTo::CEventExpressionPerformedTo(void *, long, C...` | `NEntityEvents::CEventExpressionPerformedTo::CEventExpressionPerformedTo(CThingCreatureBase *, long, CDefPointer<CExpressionDef const> const &, long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B670 | `void * CEventExpressionPerformedTo_scalar_deleting_destructor(CEventExpressionPerformed...` | `void * NEntityEvents::CEventExpressionPerformedTo::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B690 | `CEvent_0084b690::~CEvent_0084b690(void)` | `NEntityEvents::CEventExpressionPerformedTo::~CEventExpressionPerformedTo(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0088CF00 | `void * CAIBrain_scalar_deleting_destructor(CAIBrain *, int, unsigned int)` | `void * CAIBrain::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CFF60 | `CGameScriptThing::CGameScriptThing(CWorld *)` | `CGameScriptThing::CGameScriptThing(CWorld &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D0820 | `bool CGameScriptThing_IsOpenDoor(void *)` | `bool CGameScriptThing::IsOpenDoor(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D1890 | `ScriptMethods CGameScriptThingMethods::MsgWhoHitMe(void) const` | `CScriptThing CGameScriptThing::MsgWhoHitMe(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D1B80 | `ScriptMethods CGameScriptThingMethods::MsgWhoTalkedToMe(void) const` | `CScriptThing CGameScriptThing::MsgWhoTalkedToMe(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D1DD0 | `ScriptMethods CGameScriptThingMethods::MsgWhoExpressedToMe(void) const` | `CScriptThing CGameScriptThing::MsgWhoExpressedToMe(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D21B0 | `ScriptMethods CGameScriptThingMethods::MsgWhoKnockedMeOut(void) const` | `CScriptThing CGameScriptThing::MsgWhoKnockedMeOut(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D4690 | `int CGameScriptThing_GetScriptCounter(unsigned char const *)` | `long CGameScriptThing::GetScriptCounter(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008F5BF0 | `void CKnockedThingUnconscious::ModifyHeroStats(CTCHeroStats *)` | `void NHeroStatModifierEvent::CKnockedThingUnconscious::ModifyHeroStats(CTCHeroStats &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008F5C20 | `void CKilledThing_008f5c20::ModifyHeroStats(CTCHeroStats *)` | `void NHeroStatModifierEvent::CKilledThing::ModifyHeroStats(CTCHeroStats &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009B02E0 | `CDefinitionManager::~CDefinitionManager(void)` | `CDefinitionManager::~CDefinitionManager(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009B9270 | `void * CDefinitionManager_scalar_deleting_destructor(CDefinitionManager *, int, unsigne...` | `void * CDefinitionManager::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009D8640 | `void DeleteData(IDataHolder *)` | `void MicroThread::DeleteMicroThread(MicroThread::MicroThreadInfo *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009E4420 | `CJoystick::~CJoystick(void)` | `CJoystick::~CJoystick(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009E4980 | `void * CJoystick::ScalarDeletingDestructor(unsigned int)` | `void * CJoystick::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009FC5C0 | `CResourceList::~CResourceList(void)` | `CResourceList::~CResourceList(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A15670 | `CNavigatorManager::CNavigatorManager(void *, void *, IProvider_00a15670 *)` | `CNavigatorManager::CNavigatorManager(unsigned long, unsigned long *, CNavigatorManagerExternalInterface const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A17590 | `_CNavigatorManager_AddNewClassType` | `void CNavigatorManager::AddNewClassType(CClassTypeInit const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A18F00 | `void CNavigatorFlyer_Methods::MoveToNavLineOfSightProximity(void)` | `ENavigatorReturn CNavigatorFlyer::MoveToNavLineOfSightProximity(C3DVector const &, C3DVector const &, float, float, C3DVector &, bool, bool, bool, bool, bool, bool, fl...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A18F20 | `void CNavigatorFlyer_CalculateRouteFromTo(int, int, int)` | `void CNavigatorFlyer::CalculateRouteFromTo(C3DVector const &, C3DVector const &, std::vector<std::pair<C2DVector, unsigned char>> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A19AC0 | `void CNavigatorBase_CreateLineList(int)` | `void CNavigatorBase::CreateLineList(std::vector<C3DVector> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A19B20 | `void * CNavigatorFlyer::ScalarDeletingDestructor(unsigned int)` | `void * CNavigatorFlyer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A1BFC0 | `void CNavigatorAStar::CreateLineList(void)` | `void CNavigatorAStar::CreateLineList(std::vector<C3DVector> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A2AA80 | `CPhysicsMeshInfo::CMeshData::CMeshData(unsigned long)` | `CPhysicsMeshInfo::CMeshData::CMeshData(CPhysicsMeshInfo const *)` | FableWin.pdb, Ego_d.pdb |
| 0x00A3AE70 | `CACompressor::CACompressor(void *, unsigned long)` | `CACompressor::CACompressor(void *, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A445D0 | `CASuspendableProcess::CASuspendableProcess(bool, long, long)` | `CASuspendableProcess::CASuspendableProcess(bool, long, float)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A44740 | `CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool, long, long)` | `CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool, long, float)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A44A40 | `void * CSuspendableProcessMicrothread::`scalar deleting dtor'(unsigned int)` | `void * CSuspendableProcessMicrothread::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A62F70 | `bool CMovableResourceMemoryPool_CanMoveResource(IMovableResource *, long)` | `bool CMovableResourceMemoryPool::CanMoveResource(void *, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A62F90 | `void * CMovableResourceMemoryPool_scalar_deleting_destructor(CMovableResourceMemoryPool...` | `void * CMovableResourceMemoryPool::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A66AC0 | `void CKeyboard_SetHasInputFocus(int)` | `void CKeyboard::SetHasInputFocus(bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AB4700 | `void CMouseDX_SetPos(CMouseDX *, void *, C2DVector const *)` | `void CMouseDX::SetPos(C2DVector const *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AB7900 | `int CJoystickDX_GetJoystickDeviceNumber(void)` | `long CJoystickDX::GetJoystickDeviceNumber(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AB7930 | `void CJoystickDX_AddRumble(int, int, int)` | `void CJoystickDX::AddRumble(long, CJoystick::CInitRumble const &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AB7940 | `void CJoystickDX_ClearAllRumbles(void)` | `void CJoystickDX::ClearAllRumbles(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B36C00 | `CEngineSceneEnumeratorResetVisibilityRatio::CEngineSceneEnumeratorResetVisibilityRatio(...` | `CEngineSceneEnumeratorResetVisibilityRatio::CEngineSceneEnumeratorResetVisibilityRatio(EEngineOcclusionLayer)` | FableWin.pdb, Ego_d.pdb |
| 0x00B900A0 | `void CEngineSceneEnumeratorResetVisibilityRatio_ProcessPrimitive(int)` | `void CEngineSceneEnumeratorResetVisibilityRatio::ProcessPrimitive(CEngineInternalPrimitiveBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00462CB0 | `std::vector<CBrainUpdateZone> & std::vector<CBrainUpdateZone>::operator=(std::vector<CBrainUpdateZone> const &)` | 0x0088C160 |
| 0x00486189 | `void std::vector<unsigned char>::resize(unsigned int, unsigned char const &)` | 0x00A3AEA0 |
| 0x004C7E50 | `CScriptThing CThing::GetScriptThing(void) const` | 0x008D1890, 0x008D1B80, 0x008D1DD0, 0x008D21B0 |
| 0x00699BF0 | `CGameCameraManager::~CGameCameraManager(void)` | 0x0069E790 |
| 0x007044B0 | `void CCountedPointer<CScriptThing>::DeleteData(void *)` | 0x00704A80 |
| 0x007046D0 | `void CScriptThing::SetImplementation(CCountedPointer<CScriptThing>)` | 0x00704A80 |
| 0x00704730 | `CScriptThing CGameScriptThingManager::GetNullScriptThing(void)` | 0x008D1890, 0x008D1B80, 0x008D1DD0, 0x008D21B0 |
| 0x0088BBE0 | `CAIBrain::~CAIBrain(void)` | 0x0088CF00 |
| 0x009D8710 | `MicroThread::MicroThreadInfo * MicroThread::CreateMicroThread(void (__cdecl *const)(void *), void *const)` | 0x00A44740, 0x00A447D0 |
| 0x00A01B90 | `void CBaseIntelligentPointer::SetPItem(CBaseObject *)` | 0x0084B010 |
| 0x00A02DB0 | `CHandleBasedMemoryPool::~CHandleBasedMemoryPool(void)` | 0x00A14B40, 0x00A62F90 |
| 0x00A18F70 | `CNavigatorFlyer * CNavigatorFlyer::Create(CNavigatorManager &, CNavigatorExternalInterface const &)` | 0x006CC6B0 |
| 0x00A1B470 | `void CSteeringAgent::CreateLineList(std::vector<C3DVector> &)` | 0x00A1BFC0 |
| 0x00A36F90 | `void CClassFactory::AddNewClassType(CClassTypeInit const &)` | 0x00A17590 |
| 0x00A373B0 | `CClassFactory::CClassFactory(unsigned char)` | 0x00A15670 |
| 0x00A44620 | `CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread(void)` | 0x006C2E90, 0x00A44A40 |
| 0x00A446A0 | `void CSuspendableProcessMicrothread::ThreadEntry(void *)` | 0x00A44740, 0x00A447D0 |
| 0x00A47180 | `CNavigatorBase::~CNavigatorBase(void)` | 0x00A19B20 |
| 0x00AB5710 | `bool CMouseDX::SetExclusiveMode(bool)` | 0x00AB5D00 |
| 0x00AB6450 | `bool CKeyboardDX::SetExclusiveMode(bool)` | 0x00AB64E0 |
| 0x00B93290 | `void CEngineScene::EnumerateScene(CEngineSceneEnumerator &)` | 0x00B320A0 |
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x0084B010 |
| 0x012723D8 | `const NEntityEvents::CEventShownItem::`vftable'` | 0x008116D0 |
| 0x012ACA94 | `_GUID_SysKeyboard` | 0x00AB64E0 |
| 0x012AE004 | `_c_dfDIKeyboard` | 0x00AB64E0 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00A44740 /O2 /Oy /W3 /EHsc -> /O2 /Oy /W3.

**Not a plain rename.** These rows were landed with small local classes, so the class tables they write had missing slots or slots without a landed function, and some homes and callees had a made-up name. A call through a missing slot would read the bytes behind the table. The kit has 117 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01231710 | `CBaseClass` | 1 | - | - | 1 | 0 | 0x009C6F40 |
| 0x01232C24 | `CGameDefinitionManager` | 3 | 3 | 1 | 3 | 0 | 0x0044C6C2 0x00450BE3 0x00450BFF |
| 0x012354A4 | `CResource` | 10 | 1, 10 | 1 | 10 | 0 | 9 rows |
| 0x012354D0 | `CIVCountedPointeeBase` | 2 | 1, 2 | 0, 1 | 2 | 0 | 10 rows |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 0x00812130 0x0084AEE0 0x008CFF60 0x008D0250 0x008D4720 0x008D4740 |
| 0x01238C8C | `CScriptThing` | 79 | 79 | 0, 1 | 79 | 0 | 0x00704A80 0x008CFF60 0x008D0250 0x008D4720 0x008D4740 |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 0x0084B010 0x0084B670 0x0084B690 0x009041A0 |
| 0x0124F2C4 | `NEntityEvents::CEventBase` | 5 | 1, 5 | 0, 1 | 5 | 0 | 0x008116D0 0x00812130 0x0084AEE0 0x0084B010 0x0084B670 0x0084B690 0x009041A0 |
| 0x0125C1F4 | `CAIGameCameraBase` | 25 | 1 | 1 | 25 | 0 | 0x00699BF0 0x0069E790 |
| 0x0125C25C | `NCameraModes::CBaseInit` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C264 | `NCameraModes::CZTargetNew::CZTargetNewInit` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C26C | `NCameraModes::CSACCombat::CSACCombatInit` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C274 | `NCameraModes::CFirstPerson::CFirstPersonInit` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C27C | `NCameraModes::CLookAtFront::CLookAtFrontInit` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C284 | `NCameraModes::CPCMouseLook::CPCMouseLookInit` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C29C | `CIntelligentPointer<const CThingGameObject>` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C2A4 | `NCameraModes::CStringAndCage::CStringAndCageInit` | 1 | - | - | 1 | 0 | 0x0069E790 |
| 0x0125C754 | `CGameCameraManager` | 29 | 1 | 1 | 29 | 0 | 0x00699BF0 0x0069E790 |
| 0x0125D9B0 | `CLevelLoader` | 5 | 1 | 1 | 5 | 0 | 0x006C26B0 0x006C2E90 |
| 0x0127232C | `NHeroStatModifierEvent::CBase` | 1 | 1 | 0, 1 | 1 | 0 | 0x00811470 0x008115A0 0x00839940 0x0083AD90 |
| 0x01272334 | `NHeroStatModifierEvent::CKnockedThingUnconscious` | 1 | 1 | 1 | 1 | 0 | 0x00811470 |
| 0x0127233C | `NHeroStatModifierEvent::CKilledThing` | 1 | 1 | 1 | 1 | 0 | 0x008115A0 |
| 0x012723D8 | `NEntityEvents::CEventShownItem` | 5 | 1 | 1 | 5 | 0 | 0x008116D0 0x00812130 0x0084AEE0 |
| 0x01274240 | `NEntityEvents::CEventExpressionPerformedTo` | 5 | 1, 5 | 1 | 5 | 0 | 0x0084B010 0x0084B670 0x0084B690 0x009041A0 |
| 0x012780C4 | `CAIBrain` | 5 | 1 | 0, 1 | 5 | 0 | 0x0088BBE0 0x0088C160 0x0088CF00 |
| 0x012852CC | `CGameScriptThing` | 79 | 2, 79 | 2, 76 | 79 | 0 | 0x008CFF60 0x008D0250 0x008D4720 0x008D4740 |
| 0x0129AFFC | `CSystemManager` | 2 | 1 | 0 | 2 | 0 | 0x009A5800 0x009A7440 0x009A75A0 |
| 0x0129B28C | `CDefinitionManager` | 3 | 1 | 1 | 3 | 0 | 0x009B02E0 0x009B0470 0x009B9270 |
| 0x0129B424 | `CACompressor` | 5 | 1 | 0, 1 | 5 | 0 | 0x009C6F40 0x00A3AE70 0x00A3AEA0 |
| 0x0129B874 | `CFailedAllocationHandler` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x009FBEC0 0x009FC550 0x009FC570 0x009FC5C0 0x009FC5F0 0x009FC690 0x009FC700 0x009FC750 |
| 0x0129C0EC | `CJoystick` | 19 | 1 | 1 | 19 | 0 | 0x009E43B0 0x009E4420 0x009E4980 |
| 0x0129C808 | `CResourceList` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x009FBEC0 0x009FC550 0x009FC570 0x009FC5C0 0x009FC5F0 0x009FC690 0x009FC700 0x009FC750 |
| 0x0129C814 | `CResourceBank` | 1 | 1 | 0 | 1 | 0 | 0x009FBEC0 0x009FC550 0x009FC570 0x009FC5C0 0x009FC5F0 0x009FC690 0x009FC700 0x009FC750 |
| 0x0129C964 | `CHandleBasedMemoryPool` | 4 | 1 | 0, 1 | 4 | 0 | 0x00A02D20 0x00A02DB0 0x00A03AA0 |
| 0x0129C998 | `CSystemFont` | 2 | 1, 2 | 0, 1, 2 | 2 | 0 | 0x00A0A8F0 0x00A0AFE0 0x00A0B060 0x00A0B590 |
| 0x0129C9A4 | `CRenderManagerCore` | 1 | 1 | 0, 1 | 1 | 0 | 0x00A0A8F0 0x00A0AFE0 0x00A0B060 0x00A0B590 |
| 0x0129CA6C | `CAsyncLoadingMemoryPool` | 4 | 2 | 2 | 4 | 0 | 0x00A14B40 |
| 0x0129CA84 | `CNavigatorManager` | 4 | 1 | 0, 1 | 4 | 0 | 0x00A15670 0x00A175A0 |
| 0x0129CB54 | `CNavigatorFlyer` | 20 | 1 | 1 | 20 | 0 | 0x00A18F70 0x00A19B20 |
| 0x0129CBBC | `CANavQuadTreeNode` | 23 | 1 | 0 | 23 | 0 | 0x00A1CB40 0x00A224D0 |
| 0x0129CCCC | `CNavigatorAStar` | 20 | 1, 2 | 0, 1 | 20 | 0 | 0x00A1CA70 0x00A1CB40 0x00A224D0 |
| 0x0129CD78 | `CPhysicsMeshInfo::CMeshData` | 10 | 1, 10 | 0, 1 | 10 | 0 | 0x00A2AA80 0x00A2B610 0x00A2B630 |
| 0x0129D428 | `CASuspendableProcess` | 5 | 1 | 0 | 5 | 0 | 0x00A445D0 0x00A44A20 |
| 0x0129D440 | `CSuspendableProcessMicrothread` | 5 | 1, 2 | 0, 1 | 5 | 0 | 0x00A44620 0x00A44740 0x00A44A40 |
| 0x0129D514 | `C3DAnimationStats` | 7 | 1, 2, 3 | 0, 1 | 7 | 0 | 0x00A4EB00 0x00A4EB50 0x00A555A0 |
| 0x0129D6A0 | `CMovableResourceMemoryPool` | 4 | 4 | 0 | 4 | 0 | 0x00A62E20 0x00A62F90 |
| 0x0129DBA8 | `CKeyboard` | 5 | 1 | 0 | 5 | 0 | 0x00A66930 0x00A66AE0 |
| 0x0129EA14 | `CMouseDX` | 18 | 1 | 0, 1 | 18 | 0 | 0x00AB5320 0x00AB5D00 0x00AB5FA0 |
| 0x0129EA60 | `CKeyboardDX` | 6 | 1, 5 | 0, 1 | 6 | 0 | 0x00AB5FC0 0x00AB64E0 0x00AB6A50 |
| 0x0129EA7C | `CJoystickDX` | 19 | 1, 2, 10 | 1, 2, 9 | 19 | 0 | 0x00AB6A90 0x00AB7850 0x00AB7950 |
| 0x012A12E8 | `CEngineSceneEnumerator` | 2 | 1 | 0 | 2 | 0 | 0x00B31D80 0x00B31DC0 0x00B320A0 0x00B36C00 0x00B36C20 |
| 0x012A12F4 | `CEngineSceneEnumeratorResetVisibilityRatio` | 2 | 1 | 0, 1 | 2 | 0 | 0x00B31D80 0x00B31DC0 0x00B320A0 0x00B36C00 0x00B36C20 |

**Renamed homes.** 46 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x006C2E90 | `?CLevelLoader_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCLevelLoader@@UAEPAXI@Z` |
| 0x0088CF00 | `?CAIBrain_scalar_deleting_destructor@@YIPAXPAVCAIBrain@@HI@Z` | `??_GCAIBrain@@UAEPAXI@Z` |
| 0x009B02E0 | `??1CDefinitionManager@@QAE@XZ` | `??1CDefinitionManager@@UAE@XZ` |
| 0x009B9270 | `?CDefinitionManager_scalar_deleting_destructor@@YIPAXPAVCDefinitionManager@@HI@Z` | `??_GCDefinitionManager@@UAEPAXI@Z` |
| 0x009D8640 | `?DeleteData@@YIXPAUIDataHolder@@@Z` | `?DeleteMicroThread@MicroThread@@YIXPAVMicroThreadInfo@1@@Z` |
| 0x009E4420 | `??1CJoystick@@QAE@XZ` | `??1CJoystick@@UAE@XZ` |
| 0x009E4980 | `?ScalarDeletingDestructor@CJoystick@@QAEPAXI@Z` | `??_GCJoystick@@UAEPAXI@Z` |
| 0x009FC5C0 | `??1CResourceList@@QAE@XZ` | `??1CResourceList@@UAE@XZ` |
| 0x00A15670 | `??0CNavigatorManager@@QAE@PAX0PAUIProvider_00a15670@@@Z` | `??0CNavigatorManager@@QAE@KPAKABVCNavigatorManagerExternalInterface@@@Z` |
| 0x00A17590 | `_CNavigatorManager_AddNewClassType` | `?AddNewClassType@CNavigatorManager@@UAEXABVCClassTypeInit@@@Z` |
| 0x00A18F00 | `?MoveToNavLineOfSightProximity@CNavigatorFlyer_Methods@@QAEXXZ` | `?MoveToNavLineOfSightProximity@CNavigatorFlyer@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N22222M@Z` |
| 0x00A18F20 | `?CNavigatorFlyer_CalculateRouteFromTo@@YGXHHH@Z` | `?CalculateRouteFromTo@CNavigatorFlyer@@UAEXABVC3DVector@@0AAV?$vector@U?$pair@VC2DVector@@E@std@@V?$allocator@U?$pair@VC2DVector@@E@std@@@2@@std@@@Z` |
| 0x00A19AC0 | `?CNavigatorBase_CreateLineList@@YGXH@Z` | `?CreateLineList@CNavigatorBase@@UAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z` |
| 0x00A19B20 | `?ScalarDeletingDestructor@CNavigatorFlyer@@QAEPAXI@Z` | `??_GCNavigatorFlyer@@UAEPAXI@Z` |
| 0x00A1BFC0 | `?CreateLineList@CNavigatorAStar@@QAEXXZ` | `?CreateLineList@CNavigatorAStar@@UAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z` |
| 0x00A2AA80 | `??0CMeshData@CPhysicsMeshInfo@@QAE@K@Z` | `??0CMeshData@CPhysicsMeshInfo@@QAE@PBV1@@Z` |
| 0x00A3AE70 | `??0CACompressor@@QAE@PAXK@Z` | `??0CACompressor@@QAE@PAXJ@Z` |
| 0x00A445D0 | `??0CASuspendableProcess@@QAE@_NJJ@Z` | `??0CASuspendableProcess@@QAE@_NJM@Z` |
| 0x00A44740 | `??0CSuspendableProcessMicrothread@@QAE@_NJJ@Z` | `??0CSuspendableProcessMicrothread@@IAE@_NJM@Z` |
| 0x00A44A40 | `??_GCSuspendableProcessMicrothread@@UAEPAXI@Z` | `??_GCSuspendableProcessMicrothread@@MAEPAXI@Z` |
| 0x00A66AC0 | `?CKeyboard_SetHasInputFocus@@YGXH@Z` | `?SetHasInputFocus@CKeyboard@@UAEX_N@Z` |
| 0x00AB4700 | `?CMouseDX_SetPos@@YIXPAUCMouseDX@@PAXPBVC2DVector@@@Z` | `?SetPos@CMouseDX@@UAEXPBVC2DVector@@@Z` |
| 0x00AB7900 | `?CJoystickDX_GetJoystickDeviceNumber@@YIHXZ` | `?GetJoystickDeviceNumber@CJoystickDX@@UBEJXZ` |
| 0x00AB7930 | `?CJoystickDX_AddRumble@@YGXHHH@Z` | `?AddRumble@CJoystickDX@@UAEXJABVCInitRumble@CJoystick@@_N@Z` |
| 0x00AB7940 | `?CJoystickDX_ClearAllRumbles@@YIXXZ` | `?ClearAllRumbles@CJoystickDX@@UAEXXZ` |
| 0x00B36C00 | `??0CEngineSceneEnumeratorResetVisibilityRatio@@QAE@PAX@Z` | `??0CEngineSceneEnumeratorResetVisibilityRatio@@QAE@W4EEngineOcclusionLayer@@@Z` |
| 0x00B900A0 | `?CEngineSceneEnumeratorResetVisibilityRatio_ProcessPrimitive@@YGXH@Z` | `?ProcessPrimitive@CEngineSceneEnumeratorResetVisibilityRatio@@UAEXAAVCEngineInternalPrimitiveBase@@@Z` |
| 0x00A62F90 | `?CMovableResourceMemoryPool_scalar_deleting_destructor@@YIPAXPAVCMovableResourceMemoryPool@@HI@Z` | `??_GCMovableResourceMemoryPool@@UAEPAXI@Z` |
| 0x00450BE3 | `?CGameDefinitionManager_scalar_deleting_destructor@@YIPAXPAXHI@Z` | `??_GCGameDefinitionManager@@UAEPAXI@Z` |
| 0x00450BFF | `??1CGameDefinitionManager@@QAE@XZ` | `??1CGameDefinitionManager@@UAE@XZ` |
| 0x008116D0 | `??1CEventShownItem@@QAE@XZ` | `??1CEventShownItem@NEntityEvents@@UAE@XZ` |
| 0x00812130 | `?CEventShownItem_scalar_deleting_destructor@@YIPAXPAUCEventShownItem@@HI@Z` | `??_GCEventShownItem@NEntityEvents@@UAEPAXI@Z` |
| 0x0084B690 | `??1CEvent_0084b690@@QAE@XZ` | `??1CEventExpressionPerformedTo@NEntityEvents@@UAE@XZ` |
| 0x0084B670 | `?CEventExpressionPerformedTo_scalar_deleting_destructor@@YIPAXPAUCEventExpressionPerformedTo@@HI@Z` | `??_GCEventExpressionPerformedTo@NEntityEvents@@UAEPAXI@Z` |
| 0x0084B010 | `??0CEventExpressionPerformedTo@NEntityEvents@@QAE@PAXJABUCIVCountedPointer@@JJ@Z` | `??0CEventExpressionPerformedTo@NEntityEvents@@QAE@PAVCThingCreatureBase@@JABV?$CDefPointer@$$CBVCExpressionDef@@@@JJ@Z` |
| 0x00A62F70 | `?CMovableResourceMemoryPool_CanMoveResource@@YG_NPAUIMovableResource@@J@Z` | `?CanMoveResource@CMovableResourceMemoryPool@@MAE_NPAXJ@Z` |
| 0x008CFF60 | `??0CGameScriptThing@@QAE@PAVCWorld@@@Z` | `??0CGameScriptThing@@AAE@AAVCWorld@@@Z` |
| 0x008D0820 | `?CGameScriptThing_IsOpenDoor@@YI_NPAX@Z` | `?IsOpenDoor@CGameScriptThing@@UBE_NXZ` |
| 0x008D1890 | `?MsgWhoHitMe@CGameScriptThingMethods@@QBE?AUScriptMethods@@XZ` | `?MsgWhoHitMe@CGameScriptThing@@UBE?AVCScriptThing@@XZ` |
| 0x008D1B80 | `?MsgWhoTalkedToMe@CGameScriptThingMethods@@QBE?AUScriptMethods@@XZ` | `?MsgWhoTalkedToMe@CGameScriptThing@@UBE?AVCScriptThing@@XZ` |
| 0x008D1DD0 | `?MsgWhoExpressedToMe@CGameScriptThingMethods@@QBE?AUScriptMethods@@XZ` | `?MsgWhoExpressedToMe@CGameScriptThing@@UBE?AVCScriptThing@@XZ` |
| 0x008D21B0 | `?MsgWhoKnockedMeOut@CGameScriptThingMethods@@QBE?AUScriptMethods@@XZ` | `?MsgWhoKnockedMeOut@CGameScriptThing@@UBE?AVCScriptThing@@XZ` |
| 0x008D4690 | `?CGameScriptThing_GetScriptCounter@@YIHPBE@Z` | `?GetScriptCounter@CGameScriptThing@@UAEJXZ` |
| 0x008F5BF0 | `?ModifyHeroStats@CKnockedThingUnconscious@@QAEXPAVCTCHeroStats@@@Z` | `?ModifyHeroStats@CKnockedThingUnconscious@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z` |
| 0x008F5C20 | `?ModifyHeroStats@CKilledThing_008f5c20@@QAEXPAVCTCHeroStats@@@Z` | `?ModifyHeroStats@CKilledThing@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z` |
| 0x0069E790 | `?ScalarDeletingDestructor@CGameCameraManager@@QAEPAXI@Z` | `??_GCGameCameraManager@@UAEPAXI@Z` |

**Deleting destructors.** 11 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00450BE3 0x006C2E90 0x00812130 0x0083AD90 0x0084B670 0x0088CF00 0x009B9270 0x009E4980 0x00A19B20 0x00A44A40 0x00A62F90. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00450BFF | CDefBase CDefPointer CDefVirtual CDefinitionManager CGameDefinitionManager | none |
| 0x0046649A | CIVCountedPointeeBase CResource | none |
| 0x004664E0 | CIVCountedPointeeBase | none |
| 0x00699BF0 | C2DVector CAIGameCameraBase CCameraManagerDef CCameraManagerSetDef CCameraModeDef CDefPointeeBase CDefPointer CDefVirtual CGameCameraManager CQuake CRGBColour CRefCounted CTools _List_base _List_node _List_node_base _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st _Vector_base __false_type allocator less list map pair vector | none |
| 0x0069E790 | CGameCameraManager | none |
| 0x006C26B0 | CLevelLoader CLevelLoaderBase_00a44740 CRetailAllocator CRetailList_node0x10 node | none |
| 0x00704A80 | CCountedPointer CCountedPointerWords CGameScriptThing CGameScriptThingManager CMainGameComponent CScriptThing CScriptThingInfoList SCountBlock SScriptThingInfoNode | none |
| 0x00811470 | CBase CEventBase CEventKnockedOut CKnockedThingUnconscious | CCharString CCreatureDef CDefClassBase CDefPointee CDefPointer CDefinitionManager CGameDefinitionManager CTCEntityEvents CTCGhostSword CTCHeroStats CTCInterface_a0 CThing CThingBaseDef |
| 0x008115A0 | CBase CEventBase CEventDied CKilledThing | CCharString CCreatureDef CDefClassBase CDefPointee CDefPointer CDefinitionManager CGameDefinitionManager CTCEntityEvents CTCGhostSword CTCHeroStats CTCInterface_a0 CThing CThingBaseDef |
| 0x008116D0 | CEventBase CEventShownItem | CTCInventoryItem CTCShowableItem |
| 0x00812130 | CEventShownItem | none |
| 0x0083AD90 | CBase | none |
| 0x0084AEE0 | CEventBase CEventShownItem | none |
| 0x0084B010 | CBaseIntelligentPointer CEventBase_NEntityEvents CEventExpressionPerformedTo CIVCountedPointeeBase CIVCountedPointer CIntelligentPointer | none |
| 0x0084B670 | CEventExpressionPerformedTo | none |
| 0x0084B690 | CEventBase CEvent_0084b690 CIVCountedPointeeBase CIVCountedPointer | none |
| 0x0088BBE0 | CAIBrain CAIStateGroupBase CASuspendableProcess CBaseClassNonCopyable CBrainOutput CBrainUpdateZone CDefPointeeBase CDefPointer CIVCountedPointeeBase CKeyPairCompareGreater CNavigationInput CResource CSuspendableProcessMicrothread | none |
| 0x0088C160 | CAIBrain CAIBrainBase CBrainDef CBrainOutput CBrainUpdateZoneVector CDefPointer CStateGroupMap _STLP_alloc_proxy _Vector_base | none |
| 0x0088CF00 | CAIBrain | none |
| 0x008CFF60 | CBaseIntelligentPointer CCharString CCountedPointerWords CGameScriptThing CIntelligentPointer CScriptThing | none |
| 0x008D0250 | CCharString CCountedPointerWords CGameScriptThing CScriptThing | none |
| 0x008D1890 | ActiveQuest CBaseClassNative CEventHitBase CGameScriptThingMethods CThingNative CountedScriptImp EventBase GameScriptThingManager HitByEvent HitEventBase IntelligentInfo PointerView QuestManagerNative ScriptBaseNative ScriptMethods | none |
| 0x008D1B80 | ActiveQuest CBaseClassNative CGameScriptThingMethods CThingNative CountedScriptImp EventBase EventList EventNode GameScriptThingManager IntelligentInfo PointerView QuestManagerNative ScriptBaseNative ScriptMethods TalkEvent pair | none |
| 0x008D1DD0 | ActiveQuest CBaseClassNative CGameScriptThingMethods CThingNative CountedScriptImp EventBase EventList EventNode ExpressionEvent GameScriptThingManager IntelligentInfo PointerView QuestManagerNative ScriptBaseNative ScriptMethods pair | none |
| 0x008D21B0 | ActiveQuest CBaseClassNative CGameScriptThingMethods CThingNative CountedScriptImp EventBase EventList EventNode GameScriptThingManager IntelligentInfo KnockOutEvent PointerView QuestManagerNative ScriptBaseNative ScriptMethods pair | none |
| 0x008D4740 | CCharString | none |
| 0x008F5BF0 | CKnockedThingUnconscious CTCHeroStats SKilledThingDef_008f5bf0 | none |
| 0x008F5C20 | CKilledThing_008f5c20 CTCHeroStats SKilledThingDef_008f5c20 | none |
| 0x009A5800 | CCharString CInitBaseClass CSystemManager CWideString | none |
| 0x009A7440 | CCharString CInitBaseClass CSystemManager CWideString GUID RTL_CRITICAL_SECTION | none |
| 0x009B9270 | CDefinitionManager | none |
| 0x009C6F40 | CACompressor | none |
| 0x009D8640 | IDataHolder | none |
| 0x009E43B0 | CInputEvent CJoystick CMaintainedEventList SMaintainedNode | none |
| 0x009E4420 | CJoystick | none |
| 0x009E4980 | CJoystick | none |
| 0x009FBEC0 | CIVCountedPointeeBase CResource | none |
| 0x009FC550 | CResourceList | none |
| 0x009FC570 | CIVCountedPointeeBase CResource CResourceList | none |
| 0x009FC5C0 | CFailedAllocationHandler CIVCountedPointeeBase CResource CResourceList | none |
| 0x009FC5F0 | CBaseClassNonCopyable CIVCountedPointeeBase CResource CResourceBank CResourceList | none |
| 0x009FC690 | CFailedAllocationHandler CResourceBank CResourceList | none |
| 0x009FC700 | CFailedAllocationHandler CIVCountedPointeeBase CResource CResourceList | none |
| 0x00A02D20 | CBaseClassNonCopyable CCharString CHandleBasedMemoryPool CHandleInfoArray SCriticalSection | none |
| 0x00A02DB0 | CCharString CHandleBasedMemoryPool CHandleInfo _RTL_CRITICAL_SECTION | none |
| 0x00A03AA0 | CBaseClassNonCopyable CCharString CHandleBasedMemoryPool CHandleInfoArray | none |
| 0x00A0A8F0 | CInitBaseClass CSystemFont | none |
| 0x00A0AFE0 | CInitBaseClass CPixelFormat CRenderManagerCore CRenderStateManager CSystemFont | none |
| 0x00A0B590 | CInitBaseClass CRenderManagerCore CRenderStateManager CSystemFont | none |
| 0x00A14B40 | CAsyncLoadingMemoryPool CBase_00a02db0 | none |
| 0x00A15670 | CNavigatorBase_00a373b0 CNavigatorManager CRetailAllocator CRetailList IProvider_00a15670 node | none |
| 0x00A175A0 | CBaseClassNonCopyable CClassFactory CNavigatorManager CNavigatorQueueManager | none |
| 0x00A18F00 | CNavigatorFlyer_Methods | none |
| 0x00A18F70 | CClass CClassFactory CNavigatorBase CNavigatorFlyer CNavigatorManager | none |
| 0x00A19B20 | CNavigatorFlyer | none |
| 0x00A1BFC0 | CNavigatorAStar Sub | none |
| 0x00A1CA70 | C2DVector CNavBlockedQuadTreeNode CNavigatorAStar CNavigatorBase CRetailLess CStateMap CStatePtrVector CWayPointList node | none |
| 0x00A1CB40 | C2DVector CANavQuadTreeNode CAStarState CClass CIsNavigator CNavBlockedQuadTreeNode CNavWayPoint CNavigatorAStar CNavigatorBase CNavigatorManager CNavigatorQueueManager CPriorityQueue _List_base _List_node _List_node_base _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st _Vector_base allocator less list map pair vector | none |
| 0x00A2AA80 | CMeshData CPhysicsMeshInfo CResource SMeshBuffers | none |
| 0x00A2B630 | CIVCountedPointer CMeshData CPhysicsMeshInfo | none |
| 0x00A3AE70 | CACompressor CRetailByteVector | none |
| 0x00A3AEA0 | CACompressor CByteVector | none |
| 0x00A445D0 | CASuspendableProcess CBaseClassNonCopyable | none |
| 0x00A44620 | CASuspendableProcess CSuspendableProcessMicrothread | none |
| 0x00A44740 | CASuspendableProcess CBase CSuspendableProcessMicrothread | none |
| 0x00A447D0 | CASuspendableProcess CSuspendableProcessMicrothread | none |
| 0x00A44A40 | CSuspendableProcessMicrothread | none |
| 0x00A4EB00 | C3DAnimationStats C3DVector CCharString CTimingEventMultimap SRbTreeNodeBase STimingEventNode | none |
| 0x00A4EB50 | C3DAnimationStats CCharString _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less multimap pair | none |
| 0x00A555A0 | C3DAnimationStats | none |
| 0x00A62F70 | IMovableResource | none |
| 0x00A62F90 | CMovableResourceMemoryPool | none |
| 0x00A66930 | CBaseClassNonCopyable CInputEvent CKeyboard CMaintainedEvent _List_base _List_node _List_node_base _STLP_alloc_proxy allocator list | none |
| 0x00AB4700 | C2DVector CMouseDX | CMousePoint CMouseRect |
| 0x00AB5320 | C2DVector CInputEvent CMouse CMouseDX DIDEVICEOBJECTDATA IDirectInputDevice8W | none |
| 0x00AB5D00 | C2DVector CInputManager CInputManagerDX CMouse CMouseDX DIDEVICEOBJECTDATA | CEngineCursorPrimitive CEngineDisplay CSystemManager |
| 0x00AB5FA0 | CMouseDX | none |
| 0x00AB5FC0 | CKeyboardDX CMaintainedEvent IDirectInputDevice8W IUnknown | none |
| 0x00AB64E0 | CInputManager CInputManagerDX CKeyboard CKeyboardDX DIPROPDWORD_Retail DIPROPHEADER_Retail GUID_Retail IDirectInput8_Retail IDirectInputDevice8_Retail | none |
| 0x00AB6A50 | CKeyboard CKeyboardDX IDirectInputDevice8_Retail | none |
| 0x00AB7850 | CJoystick CJoystickDX | none |
| 0x00AB7950 | CJoystick CJoystickDX IDirectInputDevice8_Retail | none |
| 0x00B31D80 | CBaseClassNonCopyable CEngineSceneEnumerator | none |
| 0x00B320A0 | CBaseClassNonCopyable CEngineSceneEnumeratorResetVisibilityRatio CEngineSceneGrid_00b320a0 | CEnginePrimitiveRenderer |
| 0x00B36C00 | CBaseClassNonCopyable CEngineSceneEnumeratorResetVisibilityRatio | none |

**New headers** (one class each):

- engine/CEngineSceneEnumerator.h
- engine/CGameScriptThingManager.h
- engine/CInputManagerDX.h
- engine/CKeyboardDX.h
- engine/DirectInputDevice8.h
- engine/MicroThread_MicroThreadInfo.h
- engine/NEntityEvents_CEventKnockedOut.h
- engine/NEntityEvents_CEventShownItem.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CACompressor.h | FABLE_RETAIL_CACOMPRESSOR_WORKSPACE_CTOR | the declaration of the constructor 0x00A3AE70 | 0x00A3AE70 |
| engine/CAIBrain.h | FABLE_RETAIL_CAIBRAIN_LIFETIME | the declaration of `OnKill` 0x0088B6F0, and the members `PBrainDef` and `UpdateZones` with their types; no layout change | 0x0088BBE0 0x0088C160 |
| engine/CEngineScene.h | FABLE_RETAIL_CENGINESCENE_ENUMERATESCENE | the declaration of `EnumerateScene` 0x00B93290 | 0x00B320A0 |
| engine/CEngineSceneEnumerator.h | FABLE_RETAIL_VT_CENGINESCENEENUMERATOR | the class with its whole virtual list, as the class table in Fable.exe | none by itself: another switch or header sets it |
| engine/CEngineSceneEnumeratorResetVisibilityRatio.h | FABLE_RETAIL_VT_CENGINESCENEENUMERATORRESETVISIBILITYRATIO | the class with its whole virtual list, as the class table in Fable.exe | 0x00B320A0 0x00B900A0 |
| engine/CGameScriptThing.h | FABLE_RETAIL_CGAMESCRIPTTHING_INITFROMTHING | the declaration of the private function `InitFromThing` 0x008CFFE0 | 0x008CFF60 |
| engine/CJoystick.h | FABLE_RETAIL_CJOYSTICK_TYPED_MEMBERS | the members with their types (Ego_r.pdb); no layout change | 0x009E43B0 0x009E4420 |
| engine/CJoystick.h | FABLE_RETAIL_VT_CJOYSTICK | the class with its whole virtual list, as the class table in Fable.exe | 0x009E43B0 0x009E4420 |
| engine/CJoystickDX.h | FABLE_RETAIL_VT_CJOYSTICKDX | the class with its whole virtual list, as the class table in Fable.exe | 0x00AB6A90 0x00AB7900 0x00AB7930 0x00AB7940 |
| engine/CMovableResourceMemoryPool.h | FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_IMPLICIT_DTOR | the destructor is left to the compiler; 0x00A62F90 calls the base's | 0x00A62E20 |
| engine/CNavigatorAStar.h | FABLE_RETAIL_VT_CNAVIGATORASTAR | the class with its whole virtual list, as the class table in Fable.exe | 0x00A1BFC0 0x00A1CA70 0x00A1CB40 |
| engine/CNavigatorFlyer.h | FABLE_RETAIL_CNAVIGATORFLYER_CREATE | `Create` 0x00A18F70 in the PDBs' form, with the protected constructor in the class | 0x00A18F70 |
| engine/CNavigatorManager.h | FABLE_RETAIL_VT_CNAVIGATORMANAGER | the class with its whole virtual list, as the class table in Fable.exe | 0x00A15670 0x00A17590 0x00A18F70 |
| engine/CNavigatorManager.h | FABLE_RETAIL_VT_CNAVIGATORMANAGER_MEMBERS | the members with their types and the constructor 0x00A15670 | 0x00A15670 |
| engine/CPhysicsMeshInfo.h | FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_ACCESS | the private class `CMeshData` can be named by the helper that makes the compiler write its functions | 0x00A2B630 |
| engine/CPhysicsMeshInfo.h | FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_CTOR_BODY | the body of the constructor 0x00A2AA80 in the class | 0x00A2B630 |
| engine/CQuestManager.h | FABLE_RETAIL_CQUESTMANAGER_GAMESCRIPTTHINGMANAGER | the member `PGameScriptThingManager` with its class and the inline function that returns it; no layout change | 0x008D1890 0x008D1B80 0x008D1DD0 0x008D21B0 |
| engine/CRenderManagerCore.h | FABLE_RETAIL_CRENDERMANAGERCORE_SCREENPIXELFORMAT | the member at +0x3A48 with its class; no layout change | 0x00A0AFE0 |
| engine/CResourceList.h | FABLE_RETAIL_CRESOURCELIST_CTOR | the declaration of the constructor 0x009FC570 | 0x009FC690 |
| engine/CSteeringAgent.h | FABLE_RETAIL_CSTEERINGAGENT_CREATELINELIST | the declaration of `CreateLineList` 0x00A1B470 | 0x00A1BFC0 |
| engine/CSuspendableProcessMicrothread.h | FABLE_RETAIL_MICROTHREAD_NAMESPACE | `MicroThreadInfo` and its two functions stand in the namespace `MicroThread`, as in the PDBs | 0x00A44620 0x00A44740 0x00A447D0 |
| engine/CSystemFont.h | FABLE_RETAIL_CSYSTEMFONT_IMPLICIT_CTOR | leaves the declaration of the constructor 0x00A0A8F0 out; both PDBs mark it as compiler-generated | 0x00A0AFE0 |
| engine/CSystemManager.h | FABLE_RETAIL_CSYSTEMMANAGER_APPLICATIONNAME | the member at +0x168 with its type; no layout change | 0x009A5800 0x009A7440 |
| engine/CTCDoor.h | FABLE_RETAIL_CTCDOOR_ISOPEN | the inline function `IsOpen` | 0x008D0820 |
| engine/NEntityEvents_CEventExpressionPerformedTo.h | FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME | slot 3 of the table, `GetLifeTime` 0x00810EE0 | 0x0084B010 0x009041A0 |
| engine/NEntityEvents_CEventKnockedOut.h | FABLE_RETAIL_CEVENTKNOCKEDOUT_GETTERS | the inline function `GetPKnockedOutBy` | 0x008D21B0 |
| engine/NEntityEvents_CEventTalkedTo.h | FABLE_RETAIL_CEVENTTALKEDTO_GETTERS | the inline function that returns the thing | 0x008D1B80 |
| engine/NHeroStatModifierEvent_CHitThing.h | FABLE_RETAIL_NHEROSTATMODIFIEREVENT_KILLS | the classes `CKnockedThingUnconscious` and `CKilledThing` | 0x00811470 0x008115A0 0x008F5BF0 0x008F5C20 |

**Not plain renames.** These homes change their signature, their class or what they are, each by the PDB line and by the bytes:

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
| 0x00A2AA80 | `CPhysicsMeshInfo::CMeshData(unsigned long)` | `CMeshData(const CPhysicsMeshInfo*)` |
| 0x00A3AE70 | `CACompressor(void*, unsigned long)` | `CACompressor(void*, long)` |
| 0x00A445D0, 0x00A44740 | `(bool, long, long)`, the second public | `(bool, long, float)`, the second protected |
| 0x00A66AC0, 0x00AB4700, 0x00AB7900, 0x00AB7930, 0x00AB7940 | plain functions | virtual members of `CKeyboard`, `CMouseDX` and `CJoystickDX` with the PDB signatures |
| 0x00B36C00, 0x00B900A0 | constructor with `void*`; a plain function | `CEngineSceneEnumeratorResetVisibilityRatio(EEngineOcclusionLayer)` (one PDB, FableWin.pdb) and its `ProcessPrimitive` |
| 0x008116D0 | `CEventShownItem::~CEventShownItem`, no namespace, not virtual | the virtual destructor of `NEntityEvents::CEventShownItem` |
| 0x00812130, 0x0084B670 | plain functions | the deleting destructors of `CEventShownItem` and `CEventExpressionPerformedTo`, slot 0 of tables 0x012723D8 and 0x01274240 |
| 0x0084B690 | `CEvent_0084b690::~CEvent_0084b690` | the destructor of `NEntityEvents::CEventExpressionPerformedTo` |
| 0x0084B010 | constructor with `void*` and a local counted pointer | the PDB form with `CThingCreatureBase*` and `const CDefPointer<const CExpressionDef>&` |

**Functions of one file.** Where Fable.exe has the destructor expanded in the deleting destructor, constructor, destructor and deleting destructor of the class are one unit: the first is the row's file, the others are thin rows of it (`CKeyboardDX` 0x00AB5FC0, `CJoystickDX` 0x00AB6A90, `CGameDefinitionManager` 0x0044C6C2).

**The resource unit.** Fable.exe has `CResource`, `CResourceList` and `CResourceBank` in one unit (0x009FBEC0 to 0x009FC750). The file of 0x009FC690 holds their destructors and three constructors, which expand each other; 0x009FBEC0 (`CResource::CResource`, function 1 of lib_resource_bank.obj in Ego_r.pdb and FableWin.pdb, written out in the source file), 0x009FC550, 0x009FC570, 0x009FC5C0, 0x009FC5F0, 0x009FC700 and 0x009FC750 are thin rows of it.

**The render manager core.** The constructor 0x00A0AFE0 has the constructor 0x00A0A8F0 of `CSystemFont` expanded, so its file holds that one and the destructor 0x00A0B060 too. 0x00A0A8F0, 0x00A0B060 and the deleting destructor 0x00A0B590 are thin rows of it. Both PDBs mark the constructor of `CSystemFont` compiler-generated: the switch `FABLE_RETAIL_CSYSTEMFONT_IMPLICIT_CTOR` leaves its declaration out of the shared header, and the written empty body is gone.

**A home that becomes pick-any: 0x00450BFF** `CGameDefinitionManager::~CGameDefinitionManager` (on the MAY list). Neither PDB has a class record of `CGameDefinitionManager` (forward reference only), so there is no compiler-generated flag to cite. The evidence is: (1) a destructor written in the file is 121 bytes long and stores the class table 0x01232C24 as its third instruction; Fable.exe has 115 bytes and no store, and the implicit destructor gives exactly these bytes: it is implicit in Fable.exe (115 bytes, no store of the class table; Ego_r.pdb is cited here for the order of the functions only, its build has 121 bytes for this destructor and may have had a body in the class, which would be pick-any too); (2) in Ego_r.pdb the functions of the .cpp file of definition_manager.obj stand together (`ErrorCallback` 1:00050F4E to `InitAndCompile` 1:00050FCA, the constructor among them), and the destructor (1:00053C5E) and the deleting destructor (1:00054179) come some 11,000 bytes later; Fable.exe has the same picture (0x0044C6C2 and 0x0044C72B, then 0x00450BE3 and 0x00450BFF). Its only caller is the deleting destructor. The constructor 0x0044C6C2 keeps its name; its file had a copy of the deleting destructor with 31 bytes instead of 28, which the class table used; it is the 28-byte one now.

**The other homes that become pick-any** (all on the MAY list). 0x00450BFF is described above, 0x0083AD90, 0x00A0A8F0 and 0x00B31D80 below; here are the other three.

- 0x0084B010, the constructor of `CEventExpressionPerformedTo`: a function of the class body. In Ego_r.pdb (creature_action.obj) it stands among the class-body functions of the event classes, and Fable.exe has the same order (0x0084AE00 to 0x0084B150).
- 0x0084B690, the destructor of the same class: made by the compiler in the type records of both PDBs; the source has the implicit form.
- 0x00A2AA80, the constructor of `CPhysicsMeshInfo::CMeshData`: a function of the class body. In FableWin.pdb it stands behind its first user `BeginLoading`, in Fable.exe among the functions made on demand (0x00A2A8F0 to 0x00A2AC30), away from `BeginLoading` and `BuildMesh`. Nothing in Fable.exe refers to it. 0x00A25BD0 has it expanded at 0x00A25BF6 to 0x00A25C0C.

**Compiler flags of 0x00A44740.** The row was catalogued with /EHsc. With the PDB signature and the shared base class it matches without /EHsc only (130 bytes; with it 175), so the catalogue line changes.

**Callers outside the kit.** Seven functions outside the kit call a home by another name; the first four hold no wrong class table and wait for a name kit:

| Caller | Home | Name the caller binds |
|---|---|---|
| 0x00A148D0 | 0x00A02DB0 | none: the call at 0x00A148F6 stands behind the end of the row (18 bytes) |
| 0x00A6BCD0 | 0x009FC5C0 | none: the call at 0x00A6BE36 stands behind the end of the row (276 bytes) |
| 0x00B3B240 | 0x00A62E20 | `CMemoryPool::CMemoryPool` |
| 0x008954A0 | 0x0084B010 | the constructor with a local counted pointer |
| 0x009C87C0, 0x00AF1600 | 0x009FC690 | `CBankSecondaryBase::~CBankSecondaryBase`, a second name for `CResourceBank::~CResourceBank`; both rows belong to the bank file tables |
| 0x0044F71B | 0x009FC550 | `CTCNoiseDef::Dtor`, a second name for `CResource::~CResource`; a local model of the class, for a name kit |

**`CGameScriptThing`, one unit.** The file of 0x008CFF60 holds both constructors on the shared header engine/CGameScriptThing.h; its object writes the class table 0x012852CC with all 79 slots, the destructor 0x008D4740 and the deleting destructor 0x008D4720. 0x008D0250, 0x008D4740 and 0x008D4720 are thin rows of it. The constructor 0x008CFF60 had a public form with a pointer; both PDBs have `??0CGameScriptThing@@AAE@AAVCWorld@@@Z` (private, reference). Its caller 0x00704A80 calls it by that name. Both PDBs mark the destructor as compiler-generated, so the class declares none; 0x008D4740 is pick-any, as at HEAD.

**0x00699BF0, `CGameCameraManager::~CGameCameraManager`.** The row had local models of the camera classes, the containers and the def pointers, and class tables with one slot. It now stands on engine/CGameCameraManager.h and engine/CAIGameCameraBase.h: 0x0125C754 with 29 slots and 0x0125C1F4 with 25. The body is the PDBs' `Reset(0)` on the default def, as in FableWin.exe.

**Six more virtual functions of `CGameScriptThing`.** The table 0x012852CC names them by the PDBs' names now, so the rows that define them take those names: 0x008D0820 `IsOpenDoor`, 0x008D1890 `MsgWhoHitMe`, 0x008D1B80 `MsgWhoTalkedToMe`, 0x008D1DD0 `MsgWhoExpressedToMe`, 0x008D21B0 `MsgWhoKnockedMeOut` and 0x008D4690 `GetScriptCounter`. No landed row outside the kit binds one of the old names. The rows drop their local models of `CGameScriptThing`, the events, the quest manager and the thing manager for the shared headers (not a plain rename).

**0x00704A80 and `CGameScriptThingManager`.** The class has a shared header now, engine/CGameScriptThingManager.h (Ego_r.pdb; `NullThing` is at +0x04 in Fable.exe, at +0x0C in the PDB, as the header says), and the constructor 0x00704A80 uses it. Its object held two copies that were not the functions of Fable.exe: a used one of `~CScriptThing` (home 0x004AA840) and an unused one of its deleting destructor (home 0x004AB170). Both equal their homes now.

**The hero-stat events.** 0x00811470 (`CEventKnockedOut::OnAdd`) and 0x008115A0 (`CEventDied::OnAdd`) wrote the class table 0x0127232C of `NHeroStatModifierEvent::CBase` with a made-up function in its slot, and those of `CKnockedThingUnconscious` (0x01272334) and `CKilledThing` (0x0127233C) likewise. The classes stand in engine/NHeroStatModifierEvent_CHitThing.h now, and slot 0 is `ModifyHeroStats`: `_purecall` in the base, 0x008F5BF0 and 0x008F5C20 in the two classes. Those two rows take the name of both PDBs, `?ModifyHeroStats@...@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z`, and the shared headers. The empty destructor of the base, 0x0083AD90, is written in the class; 0x00839940 (`CThingGameObject::OnHit`) expands it at 0x0083A7BB.

**One header line changes for everyone.** engine/NHeroStatModifierEvent_CHitThing.h declared the default constructor of `CBase`; both PDBs mark it as compiler-generated, so the declaration is gone, without a switch. The only landed file that includes the header is 0x00839940. It is a row of the kit, its text is unchanged, and it is byte-equal.

**Two more new shared headers.** engine/CInputManagerDX.h (used by 0x00AB5FC0 and 0x00AB5D00) and engine/MicroThread_MicroThreadInfo.h (used by 0x009D8640) hold the bases, the virtual functions, the members and their access from Ego_r.pdb and FableWin.pdb with the offsets of Fable.exe. The destructor of `MicroThreadInfo` is protected in both PDBs and `DeleteMicroThread` deletes an object of the class, so the header makes that function a friend; a PDB does not record friends. `DInput` is protected too; 0x00AB5FC0 reads it through `GetDInput`, whose name is in FableWin.pdb.

**0x00B31D80 `CEngineSceneEnumerator::CEngineSceneEnumerator`.** Ego_r.pdb and FableWin.pdb mark the constructor as compiler-generated and nothing in Fable.exe calls it: 0x00BACA20 (Engine_Scene_Primitive_Stats.obj) and 0x00B320A0 with 0x00B36C00 (Engine_Primitive_Renderer.obj) expand it. So the class declares none (the rule for all classes of 2026-12-26). The row is a thin row of 0x00B320A0, whose object holds it byte for byte.

**0x0069E790 joins.** The object of the destructor 0x00699BF0 writes the class table 0x0125C754 of `CGameCameraManager` and with it the deleting destructor. Its home 0x0069E790 had the made-up name `ScalarDeletingDestructor` and a local class; it is a thin row of the constructor 0x0069AE80 now, whose object writes the same table and has no differing copy, under the name `??_GCGameCameraManager@@UAEPAXI@Z`.

**Copies.** 0x008D1890, 0x008D1B80, 0x008D1DD0 and 0x008D21B0 ask for the event component with `HasTC` and `GetTC(TCI_ENTITY_EVENTS)`; the template form compiles to the same bytes but leaves an unused copy that differs from its home 0x005D86E5. 0x0083AD90 has the destructor from the shared header and a small helper of ours; it is no thin row of 0x00839940, because that object holds eleven unused copies that differ. 0x00A445D0 sets the switch for the compiler-generated destructor of `CASuspendableProcess`, so its deleting destructor calls 0x0099A300 as Fable.exe does.

**Rows that join without a change of their own.** They are landed thin rows; their compiled text changes because the file that they include changes. Their own text, names and tests stay.

| Row | Joined through the text of |
|---|---|
| 0x009A75A0 | 0x009A7440 |
| 0x00A224D0 | 0x00A1CB40 |
| 0x00A2B610 | 0x00A2B630 |
| 0x00A44A20 | 0x00A445D0 |
| 0x00A66AE0 | 0x00A66930 |
| 0x00A6C000 | 0x00A6A440 |
| 0x00B31DC0 | 0x00B31D80 |
| 0x00B36C20 | 0x00B320A0 |

**Shared with a landed kit.** engine/CSystemManager.h was changed by C_WORLDTAB_1 too, which landed first; this kit is built on its text and keeps `GetMeshBankManager` and its other lines.

**0x0044C6C2, a helper that is gone.** The row had a small function of ours, `FirstUse`, that copied a `CGameDefinitionManager` to make the compiler write the deleting destructor. It called a copy constructor that Fable.exe does not have. It is removed, together with the pragma `optimize("y", off)`; the constructor 0x0044C6C2, the deleting destructor 0x00450BE3 and the destructor 0x00450BFF are byte-equal without them.

**Two names of dinput.h in 0x00AB5FC0.** `_GUID_SysKeyboard` and `_c_dfDIKeyboard` are the C names of the DirectX SDK header dinput.h: `DEFINE_GUID(GUID_SysKeyboard,0x6F1D2B61,...)` in line 112 and `extern const DIDATAFORMAT c_dfDIKeyboard;`, inside `extern "C"`, in line 634. The landed row 0x00AB5710 binds `_GUID_SysMouse` (0x012ACAA4) from the same header in the same form. The row 0x00AB64E0 had a stand-in class for the GUID before. `_c_dfDIKeyboard` stands in no PDB name set, so it keeps a line in descriptive_names.tsv, now under this spelling and with the header as its source (`DESCRIPTIVE.tsv`).

**Tables that leave a row (`VT_GONE.tsv`).** Six rows wrote a class table that they do not write any more. 0x00A0B590, 0x00A14B40, 0x00AB6A50 and 0x00AB7950 had local models of a base class; the tables of `CInitBaseClass`, `CHandleBasedMemoryPool`, `CKeyboard` and `CJoystick` are written by 0x0099A310, 0x00A02D20, 0x00A66930 and 0x009E43B0. 0x008116D0 and 0x0084B010 write the tables of `CEventShownItem` and `CIntelligentPointer<CThingCreatureBase>` under their full names now.

**0x00A19B20 calls the base.** Both PDBs mark `CNavigatorFlyer::~CNavigatorFlyer` as compiler-generated, so the class declares none with the switch of 0x00A18F70. The deleting destructor calls `CNavigatorBase::~CNavigatorBase` 0x00A47180, as Fable.exe does; the landed row bound that address to a made-up `CNavigatorFlyer::Dtor`. 0x00AB5D00 (`CMouseDX::CMouseDX`) takes `CInputManagerDX` from the new shared header in place of two empty local classes.

**What the counts in section 2 mean.** Call sites (`callkit.py`), ten groups to look at: five are callers in the table above (0x008954A0, 0x00B3B240, 0x0044F71B, 0x00A6BCD0, 0x00A148D0); one is three rows whose call stands behind their end (0x0042D980, 0x0042D9E0, 0x0044C1CD); four are callers without a census entry: 0x009C2FD0, 0x00B2D1B0, 0x00CD3EC0 and 0x00CD4330 use the right names, and for 0x009FC550, the base destructor of the definition classes, the binding table holds only its right name and the one of 0x0044F71B. The 11 stand-ins of step 4c are names that a row binds rightly while the home still has another one; no home is in the kit: 0x006CD5A0, 0x0078BEC0, 0x007332D0, 0x0083B120, 0x006A92B0, 0x0083AF60, 0x008CFFE0, 0x009B40F0, 0x00A66B10 and, the other way round, 0x00A1CBF0 (last section). Three names are in no PDB name set: the two of dinput.h, and `vector<unsigned char>::resize(unsigned int, const unsigned char&)` 0x00486189, the landed name of its home in the STLport form; the PDBs belong to builds with another library, where the second parameter differs.

**Tests.** Six tests change. 0x00A17590 and 0x00B900A0 only printed PASS or tested a copy; they run the row's own function now and check its one call, or that nothing changes. 0x00A62F70 runs the row's own code with the shared classes. 0x00A44740 and 0x00A447D0 use the names and the protected members of the shared headers; their checks stay. 0x009041A0 gets a stand-in for `GetLifeTime`, which the class table names now. The test of every row was run with the new text and passes.

**Comments.** Head comments that spoke of a local model, a flat header or a helper `MakeOne` that is gone are corrected in the rows that change (0x0088BBE0, 0x0088C160, 0x009A5800, 0x009A7440, 0x009C6F40, 0x009E4420, 0x00A175A0, 0x00A1BFC0, 0x00A1CA70, 0x00A44620, 0x00AB5320, 0x00B31DC0), and 0x00704A80 names the constructor 0x008CFF60 with its reference parameter. After the build two comments (engine/CNavigatorManager.h, 0x009FC690) and the const of `CNavigatorManager::PInterface` were corrected; the objects of the 13 rows concerned are the same (`logs/objcmp_corrections.txt`). Dated notes on earlier naming waves stay.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0044C6C2, 0x0046649A, 0x004664E0, 0x00699BF0, 0x006C26B0, 0x00704A80, 0x00811470, 0x008115A0, 0x008116D0, 0x0084AEE0, 0x0084B010, 0x0084B690, 0x0088BBE0, 0x0088C160, 0x008CFF60, 0x008D0250, 0x008D4720, 0x008D4740, 0x009041A0, 0x009A5800, 0x009A7440, 0x009A75A0, 0x009B02E0, 0x009B0470, 0x009C6F40, 0x009E43B0, 0x009E4420, 0x009FBEC0, 0x009FC550, 0x009FC570, 0x009FC5C0, 0x009FC5F0, 0x009FC690, 0x009FC700, 0x009FC750, 0x00A02D20, 0x00A02DB0, 0x00A03AA0, 0x00A0A8F0, 0x00A0AFE0, 0x00A0B590, 0x00A14B40, 0x00A15670, 0x00A175A0, 0x00A18F70, 0x00A1CA70, 0x00A1CB40, 0x00A224D0, 0x00A2AA80, 0x00A3AE70, 0x00A3AEA0, 0x00A445D0, 0x00A44620, 0x00A44740, 0x00A44A20, 0x00A44A40, 0x00A4EB00, 0x00A4EB50, 0x00A555A0, 0x00A62E20, 0x00A66930, 0x00A66AE0, 0x00AB5320, 0x00AB5D00, 0x00AB5FA0, 0x00AB5FC0, 0x00AB64E0, 0x00AB6A50, 0x00AB6A90, 0x00AB7850, 0x00AB7950, 0x00B31D80, 0x00B31DC0, 0x00B320A0, 0x00B36C00, 0x00B36C20.
- Slot names against the homes: all 1613 slots of the 54 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00811470: `??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z` (home 0x0042AF3C, 107 bytes)
  - 0x00811470: `??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z` (home 0x00485815, 139 bytes)
  - 0x008115A0: `??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z` (home 0x0042AF3C, 107 bytes)
  - 0x008115A0: `??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z` (home 0x00485815, 139 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??$__destroy_aux@PAV?$CIntelligentPointer@$$CBVCThing@@@@@std@@YIXPAV?$CIntelligentPointer@$$CBVCThing@@@@0ABU__false_type@0@@Z` (home 0x004DA5A1) in 0x00699BF0
  - `??1?$vector@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@XZ` (home 0x004DF88A) in 0x00699BF0
  - `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (home 0x0048550C) in 0x00811470, 0x008115A0, 0x00839940
  - `??1?$CDefPointer@$$CBVCCreatureDef@@@@QAE@XZ` (home 0x004854AF) in 0x00811470, 0x008115A0, 0x00839940
  - `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (home 0x00485033) in 0x00839940
  - `?Release@?$CDefPointer@$$CBVCCreatureDef@@@@QAEXXZ` (home 0x00485015) in 0x00839940
  - `?Release@?$CDefPointer@$$CBVCArmourDef@@@@QAEXXZ` (home 0x004D6C38) in 0x00839940
  - `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004292C0) in 0x00839940
  - `??1?$CDefPointer@$$CBVCArmourDef@@@@QAE@XZ` (home 0x004D9BD4) in 0x00839940
  - `??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCCreatureDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z` (home 0x00485657) in 0x00839940
  - `??$GetTC@VCTCWeapon@@@CThing@@QAE_NPAPAVCTCWeapon@@@Z` (home 0x005C1688) in 0x00839940
  - `??$GetTC@VCTCMultiStrike@@@CThing@@QAE_NPAPAVCTCMultiStrike@@@Z` (home 0x005CC3AF) in 0x00839940
  - `??$PeekTC@$$CBVCTCHero@@@CThing@@QBE_NPAPBVCTCHero@@@Z` (home 0x005943EB) in 0x00839940
  - `??$GetTC@VCTCScriptedControl@@@CThing@@QAE_NPAPAVCTCScriptedControl@@@Z` (home 0x0066073C) in 0x009041A0

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00486189: 0x009E93C0, 0x009E9420, 0x009E94A0, 0x009E9730, 0x00A3ADD0, 0x00AA48D0, 0x00BEC8D0, 0x00F3AFC0; 0x004C7E50: 0x0089F910, 0x0089F9E0, 0x0089FBB0; 0x0084B010: 0x008954A0; 0x00A01B90: 15 rows; 0x00B93290: 0x00B321B0; 0x0123E7D8: 37 rows.
0x00A1CBF0 keeps its landed name `CNavigatorAStar::Create` with pointer parameters; both PDBs have `(CNavigatorManager&, const CNavigatorExternalInterface&)` and `CNavigatorAStar*` as the result. Its only caller is 0x006CC6B0; home and caller follow together in a name kit. The variable 0x013D283C (`g_NumMicrothreads`) keeps a descriptive name. 15 landed files still have a local `CGameScriptThingManager`: 0x004B4490, 0x004B4590, 0x004BA810, 0x004BB600, 0x004BB7F0, 0x004BB990, 0x004C7E50, 0x004C7E70, 0x004C7E90, 0x00704730, 0x00704790, 0x007047D0, 0x00704860, 0x008CFF40 and 0x008D0610. They correct no class table and follow later.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 117.
- Behaviour tests (`logs/kit_tests.log`): 117 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 117 rows pass, 0 stop.
- Call targets (step 4c): C_OTHTAB_1: 684 references, 0 BAD, 0 BAD VALUE, 11 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_OTHTAB_1: 117 rows read, 28 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 117 row objects, 0 clashes; 81 new self names, 203 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 7.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_OTHTAB_1 renamed homes 77 call sites 287 groups to look at 10
- Local classes (`local_models.py`): 109 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1603 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 17 homes, 0x00450BE3, 0x00450BFF, 0x0069E790, 0x006C2E90, 0x00812130, 0x0083AD90, 0x0084B010, 0x0084B670, 0x0084B690, 0x0088CF00, 0x009B9270, 0x009E4980, 0x00A0A8F0, 0x00A19B20, 0x00A2AA80, 0x00A62F90, 0x00B31D80, go from strong to pick-any: 10 deleting destructors, 7 with the reason in HOME_CHANGE.tsv (0x00450BFF, 0x0083AD90, 0x0084B010, 0x0084B690, 0x00A0A8F0, 0x00A2AA80, 0x00B31D80).
- Full gate, all steps, on this stage: GATES_PASS on ac4d79a0f4 (`logs/land_check.log`).

## Landing

- Queue subject: land: input devices, navigators and managers write whole class tables, 117 rows
- Body: The constructors, destructors and deleting destructors of these classes stand on the shared headers, and the class tables they write have all slots of Fable.exe.
