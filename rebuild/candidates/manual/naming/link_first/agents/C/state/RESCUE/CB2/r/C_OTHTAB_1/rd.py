C={}; exec(open(M+'cb4_C_OTHTAB_1/readme_items.py').read(),C)
TITLE='input devices, navigators, memory pools and managers write whole class tables, NROWS rows'
SUBJECT=C['SUBJECT']; BODY=C['BODY']; PROBLEM=C['PROBLEM']; I=C['ITEMS']
I[1]=I[1].replace('`CMeshData(const CMeshData*)`','`CMeshData(const CPhysicsMeshInfo*)`')+'''
| 0x008116D0 | `CEventShownItem::~CEventShownItem`, no namespace, not virtual | the virtual destructor of `NEntityEvents::CEventShownItem` |
| 0x00812130, 0x0084B670 | plain functions | the deleting destructors of `CEventShownItem` and `CEventExpressionPerformedTo`, slot 0 of tables 0x012723D8 and 0x01274240 |
| 0x0084B690 | `CEvent_0084b690::~CEvent_0084b690` | the destructor of `NEntityEvents::CEventExpressionPerformedTo` |
| 0x0084B010 | constructor with `void*` and a local counted pointer | the PDB form with `CThingCreatureBase*` and `const CDefPointer<const CExpressionDef>&` |'''
ITEMS=[I[1],I[2],'''**The resource unit.** Fable.exe has `CResource`, `CResourceList` and `CResourceBank` in one unit (0x009FBEC0 to 0x009FC750). The file of 0x009FC690 holds their destructors and three constructors, which expand each other; 0x009FBEC0 (`CResource::CResource`, function 1 of lib_resource_bank.obj in Ego_r.pdb and FableWin.pdb, written out in the source file), 0x009FC550, 0x009FC570, 0x009FC5C0, 0x009FC5F0, 0x009FC700 and 0x009FC750 are thin rows of it.''',
'''**The render manager core.** The constructor 0x00A0AFE0 has the constructor 0x00A0A8F0 of `CSystemFont` expanded, so its file holds that one and the destructor 0x00A0B060 too. 0x00A0A8F0, 0x00A0B060 and the deleting destructor 0x00A0B590 are thin rows of it. Both PDBs mark the constructor of `CSystemFont` compiler-generated: the switch `FABLE_RETAIL_CSYSTEMFONT_IMPLICIT_CTOR` leaves its declaration out of the shared header, and the written empty body is gone.''',
I[3],'''**Three more homes that become pick-any** (all on the MAY list).

- 0x0084B010, the constructor of `CEventExpressionPerformedTo`: a function of the class body. In Ego_r.pdb (creature_action.obj) it stands among the class-body functions of the event classes, and Fable.exe has the same order (0x0084AE00 to 0x0084B150).
- 0x0084B690, the destructor of the same class: made by the compiler in the type records of both PDBs; the source has the implicit form.
- 0x00A2AA80, the constructor of `CPhysicsMeshInfo::CMeshData`: a function of the class body. In FableWin.pdb it stands behind its first user `BeginLoading`, in Fable.exe among the functions made on demand (0x00A2A8F0 to 0x00A2AC30), away from `BeginLoading` and `BuildMesh`. Nothing in Fable.exe refers to it. 0x00A25BD0 has it expanded at 0x00A25BF6 to 0x00A25C0C.''',I[4],'''**Callers outside the kit.** Six functions outside the kit call a home by another name; the first four hold no wrong class table and wait for a name kit:

| Caller | Home | Name the caller binds |
|---|---|---|
| 0x00A148D0 | 0x00A02DB0 | none: the call at 0x00A148F6 stands behind the end of the row (18 bytes) |
| 0x00A6BCD0 | 0x009FC5C0 | none: the call at 0x00A6BE36 stands behind the end of the row (276 bytes) |
| 0x00B3B240 | 0x00A62E20 | `CMemoryPool::CMemoryPool` |
| 0x008954A0 | 0x0084B010 | the constructor with a local counted pointer |
| 0x009C87C0, 0x00AF1600 | 0x009FC690 | `CBankSecondaryBase::~CBankSecondaryBase`, a second name for `CResourceBank::~CResourceBank`; both rows belong to the bank file tables |''']
OPEN='''0x00A1CBF0 keeps its landed name `CNavigatorAStar::Create` with pointer parameters; both PDBs have `(CNavigatorManager&, const CNavigatorExternalInterface&)` and `CNavigatorAStar*` as the result. Its only caller is 0x006CC6B0; home and caller follow together in a name kit. The variable 0x013D283C (`g_NumMicrothreads`) keeps a descriptive name.'''
V='the class with its whole virtual list, as the class table in Fable.exe'
WHAT={'FABLE_RETAIL_CACOMPRESSOR_WORKSPACE_CTOR':'the declaration of the constructor 0x00A3AE70','FABLE_RETAIL_CAIBRAIN_LIFETIME':'the declaration of `OnKill` 0x0088B6F0, and the members `PBrainDef` and `UpdateZones` with their types; no layout change',
'FABLE_RETAIL_CSYSTEMFONT_IMPLICIT_CTOR':'leaves the declaration of the constructor 0x00A0A8F0 out; both PDBs mark it as compiler-generated','FABLE_RETAIL_CENGINESCENE_ENUMERATESCENE':'the declaration of `EnumerateScene` 0x00B93290','FABLE_RETAIL_VT_CENGINESCENEENUMERATOR':V,'FABLE_RETAIL_VT_CENGINESCENEENUMERATORRESETVISIBILITYRATIO':V,
'FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE':'the empty destructor in the class; Fable.exe expands it','FABLE_RETAIL_CJOYSTICK_TYPED_MEMBERS':'the members with their types (Ego_r.pdb); no layout change','FABLE_RETAIL_VT_CJOYSTICK':V,'FABLE_RETAIL_VT_CJOYSTICKDX':V,
'FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_IMPLICIT_DTOR':'the destructor is left to the compiler; 0x00A62F90 calls the base\'s','FABLE_RETAIL_VT_CNAVIGATORASTAR':V,'FABLE_RETAIL_CNAVIGATORFLYER_CREATE':'`Create` 0x00A18F70 in the PDBs\' form, with the protected constructor in the class','FABLE_RETAIL_VT_CNAVIGATORMANAGER':V,
'FABLE_RETAIL_VT_CNAVIGATORMANAGER_MEMBERS':'the members with their types and the constructor 0x00A15670','FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_ACCESS':'the private class `CMeshData` can be named by the helper that makes the compiler write its functions','FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_CTOR_BODY':'the body of the constructor 0x00A2AA80 in the class',
'FABLE_RETAIL_CRENDERMANAGERCORE_SCREENPIXELFORMAT':'the member at +0x3A48 with its class; no layout change','FABLE_RETAIL_CRESOURCELIST_CTOR':'the declaration of the constructor 0x009FC570','FABLE_RETAIL_CSTEERINGAGENT_CREATELINELIST':'the declaration of `CreateLineList` 0x00A1B470','FABLE_RETAIL_MICROTHREAD_NAMESPACE':'`MicroThreadInfo` and its two functions stand in the namespace `MicroThread`, as in the PDBs',
'FABLE_RETAIL_CSYSTEMMANAGER_APPLICATIONNAME':'the member at +0x168 with its type; no layout change','FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME':'slot 3 of the table, `GetLifeTime` 0x00810EE0'}
ITEMS=ITEMS+['''**`CGameScriptThing`, one unit.** The file of 0x008CFF60 holds both constructors on the shared header engine/CGameScriptThing.h; its object writes the class table 0x012852CC with all 79 slots, the destructor 0x008D4740 and the deleting destructor 0x008D4720. 0x008D0250, 0x008D4740 and 0x008D4720 are thin rows of it. The constructor 0x008CFF60 had a public form with a pointer; both PDBs have `??0CGameScriptThing@@AAE@AAVCWorld@@@Z` (private, reference). Its caller 0x00704A80 calls it by that name. Both PDBs mark the destructor as compiler-generated, so the class declares none; 0x008D4740 becomes pick-any (MAY list).''',
'''**0x00699BF0, `CGameCameraManager::~CGameCameraManager`.** The row had local models of the camera classes, the containers and the def pointers, and class tables with one slot. It now stands on engine/CGameCameraManager.h and engine/CAIGameCameraBase.h: 0x0125C754 with 29 slots and 0x0125C1F4 with 25. The body is the PDBs' `Reset(0)` on the default def, as in FableWin.exe.''']
WHAT['FABLE_RETAIL_CGAMESCRIPTTHING_INITFROMTHING']='the declaration of the private function `InitFromThing` 0x008CFFE0'

ITEMS=ITEMS+["""**Six more virtual functions of `CGameScriptThing`.** The table 0x012852CC names them by the PDBs' names now, so the rows that define them take those names: 0x008D0820 `IsOpenDoor`, 0x008D1890 `MsgWhoHitMe`, 0x008D1B80 `MsgWhoTalkedToMe`, 0x008D1DD0 `MsgWhoExpressedToMe`, 0x008D21B0 `MsgWhoKnockedMeOut` and 0x008D4690 `GetScriptCounter`. No landed row outside the kit binds one of the old names. The rows drop their local models of `CGameScriptThing`, the events, the quest manager and the thing manager for the shared headers (not a plain rename).""",
"""**0x00704A80 and `CGameScriptThingManager`.** The class has a shared header now, engine/CGameScriptThingManager.h (Ego_r.pdb; `NullThing` is at +0x04 in Fable.exe, at +0x0C in the PDB, as the header says), and the constructor 0x00704A80 uses it. Its object held two copies that were not the functions of Fable.exe: a used one of `~CScriptThing` (home 0x004AA840) and an unused one of its deleting destructor (home 0x004AB170). Both equal their homes now.""",
"""**The hero-stat events.** 0x00811470 (`CEventKnockedOut::OnAdd`) and 0x008115A0 (`CEventDied::OnAdd`) wrote the class table 0x0127232C of `NHeroStatModifierEvent::CBase` with a made-up function in its slot, and those of `CKnockedThingUnconscious` (0x01272334) and `CKilledThing` (0x0127233C) likewise. The classes stand in engine/NHeroStatModifierEvent_CHitThing.h now, and slot 0 is `ModifyHeroStats`: `_purecall` in the base, 0x008F5BF0 and 0x008F5C20 in the two classes. Those two rows take the name of both PDBs, `?ModifyHeroStats@...@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z`, and the shared headers. The empty destructor of the base, 0x0083AD90, is written in the class and becomes a thin row of 0x00839940 (`CThingGameObject::OnHit`), which expands it at 0x0083A7BB.""",
"""**One header line changes for everyone.** engine/NHeroStatModifierEvent_CHitThing.h declared the default constructor of `CBase`; both PDBs mark it as compiler-generated, so the declaration is gone, without a switch. The only landed file that includes the header is 0x00839940. It is a row of the kit, its text is unchanged, and it is byte-equal."""]
OPEN=OPEN+""" 15 landed files still have a local `CGameScriptThingManager`: 0x004B4490, 0x004B4590, 0x004BA810, 0x004BB600, 0x004BB7F0, 0x004BB990, 0x004C7E50, 0x004C7E70, 0x004C7E90, 0x00704730, 0x00704790, 0x007047D0, 0x00704860, 0x008CFF40 and 0x008D0610. They correct no class table and follow later."""
WHAT['FABLE_RETAIL_CQUESTMANAGER_GAMESCRIPTTHINGMANAGER']='the member `PGameScriptThingManager` with its class and the inline function that returns it; no layout change'
WHAT['FABLE_RETAIL_CTCDOOR_ISOPEN']='the inline function `IsOpen`'
WHAT['FABLE_RETAIL_CEVENTTALKEDTO_GETTERS']='the inline function that returns the thing'
WHAT['FABLE_RETAIL_NHEROSTATMODIFIEREVENT_KILLS']='the classes `CKnockedThingUnconscious` and `CKilledThing`'
ITEMS=ITEMS+["""**Two more new shared headers.** engine/CInputManagerDX.h (used by 0x00AB5FC0) and engine/MicroThread_MicroThreadInfo.h (used by 0x009D8640) hold the bases, the virtual functions, the members and their access from Ego_r.pdb and FableWin.pdb with the offsets of Fable.exe. The destructor of `MicroThreadInfo` is protected in both PDBs and `DeleteMicroThread` deletes an object of the class, so the header makes that function a friend; a PDB does not record friends. `DInput` is protected too; 0x00AB5FC0 reads it through `GetDInput`, whose name is in FableWin.pdb."""]

ITEMS=ITEMS+['**0x00B31D80 `CEngineSceneEnumerator::CEngineSceneEnumerator`.** Ego_r.pdb and FableWin.pdb mark the constructor as compiler-generated and nothing in Fable.exe calls it: 0x00BACA20 (Engine_Scene_Primitive_Stats.obj) and 0x00B320A0 with 0x00B36C00 (Engine_Primitive_Renderer.obj) expand it. So the class declares none (the rule for all classes of 2026-12-26). The row is a thin row of 0x00B320A0, whose object holds it byte for byte.']

ITEMS=ITEMS+['**0x0069E790 joins.** The object of the destructor 0x00699BF0 writes the class table 0x0125C754 of `CGameCameraManager` and with it the deleting destructor. Its home 0x0069E790 had the made-up name `ScalarDeletingDestructor` and a local class; it is a thin row of the constructor 0x0069AE80 now, whose object writes the same table and has no differing copy, under the name `??_GCGameCameraManager@@UAEPAXI@Z`.']

ITEMS=ITEMS+['**Copies.** 0x008D1890, 0x008D1B80, 0x008D1DD0 and 0x008D21B0 ask for the event component with `HasTC` and `GetTC(TCI_ENTITY_EVENTS)`; the template form compiles to the same bytes but leaves an unused copy that differs from its home 0x005D86E5. 0x0083AD90 has the destructor from the shared header and a small helper of ours; as a thin row of 0x00839940 it would have taken over eleven unused copies that differ. 0x00A445D0 sets the switch for the compiler-generated destructor of `CASuspendableProcess`, so its deleting destructor calls 0x0099A300 as Fable.exe does.']
ITEMS=list(ITEMS)+["""**Rows that join without a change of their own.** They are landed thin rows; their compiled text changes because the file that they include changes. Their own text, names and tests stay.

| Row | Joined through the text of |
|---|---|
| 0x009A75A0 | 0x009A7440 |
| 0x00A224D0 | 0x00A1CB40 |
| 0x00A2B610 | 0x00A2B630 |
| 0x00A44A20 | 0x00A445D0 |
| 0x00A66AE0 | 0x00A66930 |
| 0x00A6C000 | 0x00A6A440 |
| 0x00B31DC0 | 0x00B31D80 |
| 0x00B36C20 | 0x00B320A0 |"""]
