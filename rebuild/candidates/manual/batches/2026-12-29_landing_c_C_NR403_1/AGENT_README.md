# C_NR403_1: names of the combined order: CIntelligentPointer<T> with its real T, NInventory::CTCInventoryBase and CTextureReplacementDef by their PDB names, 29 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **9 rows keep a test that only holds a copy of the function** (they are listed in MODEL_TESTS.tsv). Such a test is no evidence for the row. In these nine rows the object differs from HEAD's object in names only: the name of the function itself, of a function it calls, or of an unused copy. The bytes are the same.
- **0x00812890, the constructor of CGroupMemberData, stands on the shared header engine/CGroupMemberData.h now and becomes a pick-any copy** (HOME_CHANGE.tsv). In the game's source it is an inline function: FableWin.pdb gives its lines in tc_creature_group.hpp, line 14. An inline function is only written into an object that uses it, so the row has a small helper template that is never called. The helper is scaffolding of ours and not from the game; the row says so.
- **0x006EF410, the copy constructor of CIntelligentPointer<CThingCreatureBase>, has no `#pragma optimize` any more.** The shared switch FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 gives the size-built deleting destructor that Fable.exe has at 0x004D6915.
- **0x00463B30, CSmallVector<CThingComponentSet::CEntry,8>::Allocate, is not a row of the order.** Its caller 0x00463AE0 now calls it as a protected function, as the PDB has it, and caller and home must have one name. Only the access of Clear, Allocate and Copy changes in it, and its Leaf line names the whole symbol. The tables reloc_bindings.tsv and self_symbols.tsv of HEAD still hold the public names of 0x00463AE0 and 0x00463B30.
- **Local classes that stay although a shared header exists:**

| Rows | Local classes | Why the header does not serve |
|---|---|---|
| 0x00463AE0 0x00463B30 | CSmallVector, CThingComponentSet, CDefString | engine/CSmallVector.h gives Allocate only with its inline body, and 0x00463AE0 calls it out of line; engine/CThingComponentSet.h only declares the constructor of CEntry, and 0x00463B30 expands it |
| 0x00469FC8 | vector, CTextureReplacementDef | tried: with the shared vector the function has 184 bytes instead of 232 |
| 0x00663F50 | CThing, CThingCreatureBase and about 20 more | not tried: one parameter type changes in this row; the move to the headers is a work of its own |
| 0x00713850 | CTCScriptedControl, CQuestManager | the headers declare neither InterruptControl nor OnEntityInterrupted |
| 0x00744D00 | CMessageEvent | the header gives GetPTarget only with its body; the function calls the one at 0x006AF520 |
| 0x00A026F0 | CHandleBasedMemoryPool | the header declares Lock only in the branch without the members |

- **Texts that differ from the prepared ones of ord/ready:**
  - 0x00463950: stands on engine/CThingBaseDef.h; the prepared text had classes of its own.
  - 0x00617BB0: is an explicit instantiation of the shared body in engine/CThingSearchTools.h, as the landed sibling 0x00617B20. Its copy of CThing::IsIncludedInThingScans has the 36 bytes of 0x0048BC40 now; before it had 33.
  - 0x00669230, 0x00712C20, 0x00712C80, 0x00713850: the pointer member is set with a plain assignment. The prepared texts had a local pointer variable and casts for it.
  - 0x00744D00: CWorld, CTCEnemy, CMessageEventManager and the event type come from the shared headers.
  - 0x00935530: stands on engine/CAIStateGroup_MinionFaceHero.h.
  - 0x00662620, 0x00712C20, 0x00712C80: stand on engine/CThingCreatureBase.h, engine/CCreatureActionBase.h and engine/CTCScriptedControl.h; the prepared texts had classes of their own.
  - 0x00812890: head comment and Leaf line written out. 0x00718650 and 0x0090E5D0: a #define that stood twice is there once.
- **Left out, 25 rows of the order's list:**
  - 18 have nothing left to do (kits that landed since have corrected them): 0x005BE119 0x005BD597 0x00606D20 0x00661FC0 0x00663E90 0x007C21A0 0x00860750 0x00860C00 0x00860E20 0x00860560 0x008ABBA0 0x0091C3D0 0x00916910 0x00933280 0x00956CE0 0x009683A0 0x00A62980 0x00BACC50.
  - 7 would have changed white space or the place of a declaration only: 0x006D0830 0x006EC850 0x006ECEA0 0x006F2A40 0x0088F570 0x008DF680 0x008EF400.
- **Three headers get a switch each, all off by default:** engine/CThingDeadCreature.h declares `SetKiller` (FABLE_RETAIL_CTHINGDEADCREATURE_SETKILLER, 0x00669230), engine/CThingCreatureBase.h declares `IsPerformingASneakingIncompatibleAction` (FABLE_RETAIL_CTHINGCREATUREBASE_SNEAKINGINCOMPATIBLE, 0x00662620), and engine/CTCScriptedControl.h gives the member PScriptHandleImp its type instead of eight plain bytes (FABLE_RETAIL_CTCSCRIPTEDCONTROL_SCRIPTHANDLE, 0x00712C20 and 0x00712C80).
- 0x009F4980 has the base class and the members of CScratchBuffer from Ego_r.pdb (Buffer, Locked, NoBytes). There is no shared header of that class, so it stays a local class.

## 1. What changes

29 rows. 14 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR403_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00456244 | `void CTextureReplacementDef::CTextureReplacementDef_Copy(CTextureReplacementDef const *)` | `void CTextureReplacementDef::Copy(CDefClassBase const *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00463AE0 | `void CSmallVector<CThingComponentSet::CEntry, 8>::Copy(CSmallVector<CThingComponentSet:...` | `void CSmallVector<CThingComponentSet::CEntry, 8>::Copy(CSmallVector<CThingComponentSet::CEntry, 8> const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00463B30 | `void CSmallVector<CThingComponentSet::CEntry, 8>::Allocate(unsigned long)` | `void CSmallVector<CThingComponentSet::CEntry, 8>::Allocate(unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00469FC8 | `void std::vector<CTextureReplacementDef::CEntry>::_M_insert_overflow(CTextureReplacemen...` | `void std::vector<CTextureReplacementDef::CEntry>::_M_insert_overflow(CTextureReplacementDef::CEntry *, CTextureReplacementDef::CEntry const &, std::__false_type const ...` | STLport 4.6 _vector.h (protected); in no PDB name set: the PDB builds use another STL |
| 0x005BC4DF | `void CTCInventoryBase_Retail::SetCanItemBeUsed(long)` | `void NInventory::CTCInventoryBase::SetCanItemBeUsed(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005BCE49 | `void CTCInventoryBase_Retail::DrawInventoryText(C2DVector, CFontBank *, CWideString *, ...` | `void NInventory::CTCInventoryBase::DrawInventoryText(C2DVector, CFontBank const &, CWideString const &, NInventory::ETextLayout, CRGBColour const &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00617BB0 | `void CThingSearchToolsMethods::GetAllThings<CThingCreatureBase, CResultList<CThingCreat...` | `void CThingSearchTools::GetAllThings<CThingCreatureBase, std::list<CThingCreatureBase const *>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>>(CFilter_Bind2<CT...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00662620 | `long CThingCreatureBase::IsPerformingASneakingIncompatibleAction(void)` | `bool CThingCreatureBase::IsPerformingASneakingIncompatibleAction(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00669230 | `void CClass_00669230::AssignTarget_00669230(CBaseObject *)` | `void CThingDeadCreature::SetKiller(CThingCreatureBase const *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00712C20 | `void CTCScriptedControl::SetLocked(CBaseObject *, long)` | `void CTCScriptedControl::SetLocked(CScriptGameResourceObjectScriptedThing &, EScriptAIPriority)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00812890 | `CGroupMemberData::CGroupMemberData(CBaseObject *, bool, unsigned long, unsigned long)` | `CGroupMemberData::CGroupMemberData(CThingAICreature const *, bool, unsigned long, unsigned long)` | FableWin.pdb, Ego_d.pdb |
| 0x009F4980 | `bool CNavSwitchableLeafNode::GetRegion(CNavRegion **)` | `bool CScratchBuffer::Lock(void **)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009F9E60 | `void CTexture_GenerateMipmaps(CTexture *, int, unsigned long, unsigned long)` | `void CTexture::GenerateMipmaps(unsigned long, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A026F0 | `void CHandleBasedMemoryPool_Lock(CHandleBasedMemoryPool *, int, long)` | `void CHandleBasedMemoryPool::Lock(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00456263 | `std::vector<CTextureReplacementDef::CEntry> & std::vector<CTextureReplacementDef::CEntry>::operator=(std::vector<CTex...` | 0x00456244 |
| 0x00469C3E | `void CPersistContext::TransferVector<CTextureReplacementDef::CEntry>(std::vector<CTextureReplacementDef::CEntry> &)` | 0x00469C2E |
| 0x005BFA8E | `void NInventory::CTCInventoryBase::ConfiscateAllItems(void)` | 0x008986D0, 0x008987E0 |
| 0x005BFAC6 | `void NInventory::CTCInventoryBase::ConfiscateAllItemsOfType(long)` | 0x00898840 |
| 0x006AF520 | `CThingCreatureBase * CMessageEvent::GetPTarget<CThingCreatureBase>(void) const` | 0x00744D00 |
| 0x01237F14 | `const CIntelligentPointer<CThingPlayerCreature const>::`vftable'` | 0x00935530 |
| 0x0125AAEC | `const CIntelligentPointer<CThingCreatureBase const>::`vftable'` | 0x00669230 |
| 0x01264BAC | `const CIntelligentPointer<CThingAICreature const>::`vftable'` | 0x00812890 |
| 0x0126552C | `const CIntelligentPointer<CScriptGameResourceObjectScriptedThing>::`vftable'` | 0x00712C20, 0x00712C80, 0x00713850 |

**Not a plain rename.** Rows were landed with helper names or with classes of their own, so that a caller and the function it calls did not have one name. The kit has 29 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F14 | `CIntelligentPointer<const CThingPlayerCreature>` | 1 | - | - | 1 | 0 | 0x00935530 |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 1 | 1 | 0 | 0x004D67A6 0x00668B60 0x006EF410 |
| 0x0125AAEC | `CIntelligentPointer<const CThingCreatureBase>` | 1 | - | - | 1 | 0 | 0x00669230 |
| 0x01264BAC | `CIntelligentPointer<const CThingAICreature>` | 1 | - | - | 1 | 0 | 0x00812890 |
| 0x0126552C | `CIntelligentPointer<CScriptGameResourceObjectScriptedThing>` | 1 | - | - | 1 | 0 | 0x00712C20 0x00712C80 0x00713850 |

**Renamed homes.** 14 homes change their name. 13 of the new names are in the PDBs. Not in this spelling in a PDB: 0x00469FC8; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x00456244 | `?CTextureReplacementDef_Copy@CTextureReplacementDef@@QAEXPBV1@@Z` | `?Copy@CTextureReplacementDef@@UAEXPBVCDefClassBase@@@Z` |
| 0x00463AE0 | `?Copy@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEXABV1@@Z` | `?Copy@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@IAEXABV1@@Z` |
| 0x00463B30 | `?Allocate@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEXK@Z` | `?Allocate@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@IAEXK@Z` |
| 0x00469FC8 | `?_M_insert_overflow@?$vector@VCEntry@CTextureReplacementDef@@@std@@QAEXPAVCEntry@CTextureReplacementDef@@ABV34@ABU__false_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@VCEntry@CTextureReplacementDef@@V?$allocator@VCEntry@CTextureReplacementDef@@@std@@@std@@IAEXPAVCEntry@CTextureReplacementDef@@ABV34@ABU__false_type@2@I_N@Z` |
| 0x005BC4DF | `?SetCanItemBeUsed@CTCInventoryBase_Retail@@QAEXJ@Z` | `?SetCanItemBeUsed@CTCInventoryBase@NInventory@@IAEXJ@Z` |
| 0x005BCE49 | `?DrawInventoryText@CTCInventoryBase_Retail@@QAEXVC2DVector@@PAVCFontBank@@PAVCWideString@@W4ETextLayout@@PAVCRGBColour@@_N@Z` | `?DrawInventoryText@CTCInventoryBase@NInventory@@QAEXVC2DVector@@ABVCFontBank@@ABVCWideString@@W4ETextLayout@2@ABVCRGBColour@@_N@Z` |
| 0x00617BB0 | `??$GetAllThings@VCThingCreatureBase@@U?$CResultList@PAVCThingCreatureBase@@@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchToolsMethods@@QAEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAU?$CResultList@PAVCThingCreatureBase@@@@@Z` | `??$GetAllThings@VCThingCreatureBase@@V?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@@Z` |
| 0x00662620 | `?IsPerformingASneakingIncompatibleAction@CThingCreatureBase@@QAEJXZ` | `?IsPerformingASneakingIncompatibleAction@CThingCreatureBase@@QBE_NXZ` |
| 0x00669230 | `?AssignTarget_00669230@CClass_00669230@@QAEXPAVCBaseObject@@@Z` | `?SetKiller@CThingDeadCreature@@QAEXPBVCThingCreatureBase@@@Z` |
| 0x00712C20 | `?SetLocked@CTCScriptedControl@@QAEXPAVCBaseObject@@J@Z` | `?SetLocked@CTCScriptedControl@@QAEXAAVCScriptGameResourceObjectScriptedThing@@W4EScriptAIPriority@@@Z` |
| 0x00812890 | `??0CGroupMemberData@@QAE@PAVCBaseObject@@_NKK@Z` | `??0CGroupMemberData@@QAE@PBVCThingAICreature@@_NKK@Z` |
| 0x009F4980 | `?GetRegion@CNavSwitchableLeafNode@@QAE_NPAPAVCNavRegion@@@Z` | `?Lock@CScratchBuffer@@QAE_NPAPAX@Z` |
| 0x009F9E60 | `?CTexture_GenerateMipmaps@@YIXPAVCTexture@@HKK@Z` | `?GenerateMipmaps@CTexture@@QAEXKK@Z` |
| 0x00A026F0 | `?CHandleBasedMemoryPool_Lock@@YIXPAVCHandleBasedMemoryPool@@HJ@Z` | `?Lock@CHandleBasedMemoryPool@@QAEXJ@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00456244 | CSub CTextureReplacementDef | none |
| 0x00463950 | CDefString CSmallVectorComponentEntries CThingBaseDef CThingComponentSet | none |
| 0x00469C2E | CPersistContext CTextureReplacementDef | none |
| 0x004D67A6 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x005BC4DF | CTCInventoryBase_Retail | none |
| 0x005BCE49 | C2DVector CFontBank CTCInventoryBase CTCInventoryBase_Retail | none |
| 0x00617BB0 | CFilter_Bind2 CFilter_Bind3 CFilter_Bind5 CFilter_Not CResultList CThing CThingCreatureBase CThingFilter_HasTC CThingFilter_InMap CThingList CThingSearchToolsMethods SNode __true_type iterator | none |
| 0x00662620 | CCreatureActionBase CThingCreatureBase | none |
| 0x00668B60 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00669230 | CBaseIntelligentPointer CClass_00669230 CIntelligentPointer | none |
| 0x006EF410 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00712C20 | CBaseIntelligentPointer CIntelligentPointer CTCScriptedControl | none |
| 0x00712C80 | CBaseIntelligentPointer CIntelligentPointer CTCScriptedControl | none |
| 0x00713850 | CBaseIntelligentPointer CIntelligentPointer CTBaseSingletonNoDefaultAlloc _List_base _List_node _List_node_base _STLP_alloc_proxy allocator list | CActionBase CQuestManager CTCScriptedControl |
| 0x00744D00 | CGameScriptThing CMessageEventManager CTCEnemy CWorld | CMessageEvent CMessageEventFilter_CanBeSeenOrHeard CMessageEventFilter_IsOfType |
| 0x00812890 | CBaseIntelligentPointer CGroupMemberData CIntelligentPointer | none |
| 0x008986D0 | CGameDefinitionManager CPlayer CThingNative CThingPlayerCreature InventoryMethods pair | none |
| 0x008987E0 | CPlayer CThingPlayerCreature Obj pair | none |
| 0x00898840 | CDefinitionManager CGameDefinitionManager CPlayer CThingNative CThingPlayerCreature HeroStatsMethods InventoryMethods pair | none |
| 0x00935530 | CAIStateGroupBase CAIStateGroup_MinionFaceHero CBaseIntelligentPointer CIntelligentPointer CWorld | none |
| 0x009F4980 | CNavSwitchableLeafNode | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CTCScriptedControl.h | FABLE_RETAIL_CTCSCRIPTEDCONTROL_SCRIPTHANDLE | CTCScriptedControl.h: PScriptHandleImp with its type; same place and size | 0x00712C20 0x00712C80 |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_SNEAKINGINCOMPATIBLE | CThingCreatureBase.h: IsPerformingASneakingIncompatibleAction, declared only | 0x00662620 |
| engine/CThingDeadCreature.h | FABLE_RETAIL_CTHINGDEADCREATURE_SETKILLER | CThingDeadCreature.h: SetKiller, declared only | 0x00669230 |

**The type of a CIntelligentPointer is read from Fable.exe.** Every constructor stores the class table of its own T. 0x0125AAEC is CIntelligentPointer<const CThingCreatureBase>, 0x0126552C the one of CScriptGameResourceObjectScriptedThing and 0x01237F14 the one of const CThingPlayerCreature.

**Tests.** Measured against Fable.exe on the built objects: `rows 29 equal to Fable.exe 29 other bytes 0 other target 0` (exe.py), and all 29 rows EQUAL (retail.sh). 19 rows change more than names or move to shared headers, and each has a test that links the object of the row: 0x00456244 0x00469C2E 0x004D67A6 0x00617BB0 0x00662620 0x00668B60 0x00669230 0x006EF410 0x00712C20 0x00712C80 0x00713850 0x00718650 0x00744D00 0x00812890 0x008986D0 0x008987E0 0x00898840 0x0090E5D0 0x00935530. 17 of these tests are written anew. The one of 0x0090E5D0 held a copy of the function and links the row now, and the one of 0x00718650 also checks the class table of the pointer member. The test of 0x009F9E60 links its row too; it returned success even when it printed FAIL, and that is corrected. Without the object of the row none of the 20 links. Each was run again with one error at a time in the row or in a shared header it expands: 287 errors, 287 found. One change was left out of the count, because it makes no difference: in 0x0090E5D0 the check `other_person.Get()==0` can never be true there. 0x005BC4DF and 0x005BCE49 only have the new names in their tests, which still hold a copy.

**Comments.** Head comments that named a helper or a local class name the function of the PDB now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x004D67A6, 0x00668B60, 0x00669230, 0x006EF410, 0x00712C20, 0x00712C80, 0x00713850, 0x00812890, 0x00935530.
- Slot names against the homes: all 82 slots of the 9 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??2@YAPAXIPAX@Z` (home 0x00405C10) in 0x00469FC8

## 3. Open work

- 0x004D67A6 keeps a bare `#pragma optimize`; a later kit looks at it.
- 0x00469FC8 has the name of STLport 4.6 for its element type. No PDB name set has it, and the kit adds no descriptive line for it; the tracker counts it as agree_std.
- The tests of 9 rows hold a copy of the function (MODEL_TESTS.tsv).
- CScratchBuffer has no shared header; 0x009F4980 and other rows keep a local class.
- With Lock declared beside the members in engine/CHandleBasedMemoryPool.h, 0x00A026F0 could stand on that header.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 29.
- Behaviour tests (`logs/kit_tests.log`): 29 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 29 rows pass, 0 stop.
- Call targets (step 4c): C_NR403_1: 237 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NR403_1: 29 rows read, 8 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 29 row objects, 0 clashes; 15 new self names, 6 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR403_1 renamed homes 15 call sites 30 groups to look at 0
- Local classes (`local_models.py`): 29 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 363 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x00812890, go from strong to pick-any: 1 with the reason in HOME_CHANGE.tsv (0x00812890).
- Full gate, all steps, on this stage: GATES_PASS on d1a62a65b5 (`logs/land_check.log`).

## Landing

- Queue subject: land: 29 rows call and are called by their PDB names: SetKiller, SetLocked, ClearLocked, ReactToAlerts, the vector of CThingComponentSet, CTCInventoryBase and CTextureReplacementDef, and CIntelligentPointer with the real pointee type (29 rows)
- Body: Work of the combined order (names and wrong copies). Callers use the name of the function that Fable.exe calls. CThingDeadCreature::SetKiller 0x00669230, CTCScriptedControl::SetLocked and ClearLocked, NInventory::CTCInventoryBase::SetCanItemBeUsed and DrawInventoryText, CTextureReplacementDef::Copy and Transfer, CScratchBuffer::Lock and CTexture::GenerateMipmaps have their PDB names. Many rows that kept a class of their own beside a shared header stand on the header now; the README lists the rows where a local class stays and why. The CIntelligentPointer rows name the class that the pointer points to, read from the class table that Fable.exe stores. No function changes its bytes.
