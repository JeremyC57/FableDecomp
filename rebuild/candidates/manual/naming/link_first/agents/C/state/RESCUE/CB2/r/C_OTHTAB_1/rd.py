C={}; exec(open(M+'cb4_C_OTHTAB_1/readme_items.py').read(),C)
TITLE='input devices, navigators, memory pools and managers write whole class tables, NROWS rows'
SUBJECT=C['SUBJECT']; BODY=C['BODY']; PROBLEM=C['PROBLEM']; I=C['ITEMS']
I[1]=I[1].replace('`CMeshData(const CMeshData*)`','`CMeshData(const CPhysicsMeshInfo*)`')+'''
| 0x008116D0 | `CEventShownItem::~CEventShownItem`, no namespace, not virtual | the virtual destructor of `NEntityEvents::CEventShownItem` |
| 0x00812130, 0x0084B670 | plain functions | the deleting destructors of `CEventShownItem` and `CEventExpressionPerformedTo`, slot 0 of tables 0x012723D8 and 0x01274240 |
| 0x0084B690 | `CEvent_0084b690::~CEvent_0084b690` | the destructor of `NEntityEvents::CEventExpressionPerformedTo` |
| 0x0084B010 | constructor with `void*` and a local counted pointer | the PDB form with `CThingCreatureBase*` and `const CDefPointer<const CExpressionDef>&` |'''
ITEMS=[I[1],I[2],'''**The resource unit.** Fable.exe has `CResource`, `CResourceList` and `CResourceBank` in one unit (0x009FBEC0 to 0x009FC750). The file of 0x009FC690 holds their destructors and two constructors, which expand each other; 0x009FC550, 0x009FC570, 0x009FC5C0, 0x009FC5F0, 0x009FC700 and 0x009FC750 are thin rows of it.''',
'''**The render manager core.** The constructor 0x00A0AFE0 has the constructor 0x00A0A8F0 of `CSystemFont` expanded, so its file holds that one and the destructor 0x00A0B060 too. 0x00A0A8F0, 0x00A0B060 and the deleting destructor 0x00A0B590 are thin rows of it.''',
I[3],'''**Three more homes that become pick-any** (all on the MAY list).

- 0x0084B010, the constructor of `CEventExpressionPerformedTo`: a function of the class body. In Ego_r.pdb (creature_action.obj) it stands among the class-body functions of the event classes, and Fable.exe has the same order (0x0084AE00 to 0x0084B150).
- 0x0084B690, the destructor of the same class: made by the compiler in the type records of both PDBs; the source has the implicit form.
- 0x00A2AA80, the constructor of `CPhysicsMeshInfo::CMeshData`: a function of the class body. In FableWin.pdb it stands behind its first user `BeginLoading`, in Fable.exe among the functions made on demand (0x00A2A8F0 to 0x00A2AC30), away from `BeginLoading` and `BuildMesh`. Nothing in Fable.exe refers to it. 0x00A25BD0 has it expanded at 0x00A25BF6 to 0x00A25C0C.''',I[4],'''**Callers outside the kit.** Four functions outside the kit call a home by another name; they hold no wrong class table, so they wait for a name kit:

| Caller | Home | Name the caller binds |
|---|---|---|
| 0x00A148D0 | 0x00A02DB0 | the census has no pair for this call |
| 0x00A6BCD0 | 0x009FC5C0 | the census has no pair for this call |
| 0x00B3B240 | 0x00A62E20 | `CMemoryPool::CMemoryPool` |
| 0x008954A0 | 0x0084B010 | the constructor with a local counted pointer |''']
OPEN='''0x00A1CBF0 keeps its landed name `CNavigatorAStar::Create` with pointer parameters; both PDBs have `(CNavigatorManager&, const CNavigatorExternalInterface&)` and `CNavigatorAStar*` as the result. Its only caller is 0x006CC6B0; home and caller follow together in a name kit. The variable 0x013D283C (`g_NumMicrothreads`) keeps a descriptive name.'''
V='the class with its whole virtual list, as the class table in Fable.exe'
WHAT={'FABLE_RETAIL_CACOMPRESSOR_WORKSPACE_CTOR':'the declaration of the constructor 0x00A3AE70','FABLE_RETAIL_CAIBRAIN_LIFETIME':'the declaration of `OnKill` 0x0088B6F0, and the members `PBrainDef` and `UpdateZones` with their types; no layout change',
'FABLE_RETAIL_CENGINESCENE_ENUMERATESCENE':'the declaration of `EnumerateScene` 0x00B93290','FABLE_RETAIL_CENGINESCENEENUMERATOR_CTOR_DECL':'the constructor 0x00B31D80 is declared and not written in the class','FABLE_RETAIL_VT_CENGINESCENEENUMERATOR':V,'FABLE_RETAIL_VT_CENGINESCENEENUMERATORRESETVISIBILITYRATIO':V,
'FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE':'the empty destructor in the class; Fable.exe expands it','FABLE_RETAIL_CJOYSTICK_TYPED_MEMBERS':'the members with their types (Ego_r.pdb); no layout change','FABLE_RETAIL_VT_CJOYSTICK':V,'FABLE_RETAIL_VT_CJOYSTICKDX':V,
'FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_IMPLICIT_DTOR':'the destructor is left to the compiler; 0x00A62F90 calls the base\'s','FABLE_RETAIL_VT_CNAVIGATORASTAR':V,'FABLE_RETAIL_CNAVIGATORFLYER_CREATE':'`Create` 0x00A18F70 in the PDBs\' form, with the protected constructor in the class','FABLE_RETAIL_VT_CNAVIGATORMANAGER':V,
'FABLE_RETAIL_VT_CNAVIGATORMANAGER_MEMBERS':'the members with their types and the constructor 0x00A15670','FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_ACCESS':'the private class `CMeshData` can be named by the helper that makes the compiler write its functions','FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_CTOR_BODY':'the body of the constructor 0x00A2AA80 in the class',
'FABLE_RETAIL_CRENDERMANAGERCORE_SCREENPIXELFORMAT':'the member at +0x3A48 with its class; no layout change','FABLE_RETAIL_CRESOURCELIST_CTOR':'the declaration of the constructor 0x009FC570','FABLE_RETAIL_CSTEERINGAGENT_CREATELINELIST':'the declaration of `CreateLineList` 0x00A1B470','FABLE_RETAIL_MICROTHREAD_NAMESPACE':'`MicroThreadInfo` and its two functions stand in the namespace `MicroThread`, as in the PDBs',
'FABLE_RETAIL_CSYSTEMMANAGER_APPLICATIONNAME':'the member at +0x168 with its type; no layout change','FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME':'slot 3 of the table, `GetLifeTime` 0x00810EE0'}
ITEMS=ITEMS+['''**`CGameScriptThing`, one unit.** The file of 0x008CFF60 holds both constructors on the shared header engine/CGameScriptThing.h; its object writes the class table 0x012852CC with all 79 slots, the destructor 0x008D4740 and the deleting destructor 0x008D4720. 0x008D0250, 0x008D4740 and 0x008D4720 are thin rows of it. The constructor 0x008CFF60 had a public form with a pointer; both PDBs have `??0CGameScriptThing@@AAE@AAVCWorld@@@Z` (private, reference). Its caller 0x00704A80 calls it by that name. Both PDBs mark the destructor as compiler-generated, so the class declares none; 0x008D4740 becomes pick-any (MAY list).''',
'''**0x00699BF0, `CGameCameraManager::~CGameCameraManager`.** The row had local models of the camera classes, the containers and the def pointers, and class tables with one slot. It now stands on engine/CGameCameraManager.h and engine/CAIGameCameraBase.h: 0x0125C754 with 29 slots and 0x0125C1F4 with 25. The body is the PDBs' `Reset(0)` on the default def, as in FableWin.exe.''']
WHAT['FABLE_RETAIL_CGAMESCRIPTTHING_INITFROMTHING']='the declaration of the private function `InitFromThing` 0x008CFFE0'
