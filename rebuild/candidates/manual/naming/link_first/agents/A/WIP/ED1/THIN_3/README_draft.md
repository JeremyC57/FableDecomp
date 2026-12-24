# E1_THIN_3: 22 rows are thin rows of the file that already holds their function

Built at BASE with `respell_batch.py prep / build` (edits: `logs/edits.patch`). No function byte changes, no header changes.

**Problem.** These rows had a file of their own with an invented wrapper, a list class named by its address or an `operator delete` text around the body. In Fable.exe the compiler makes each function where a class table or a container is used, and a landed file already holds it under its real name.

**Change.** Each of the 22 rows includes that file and has no code of its own (Option S, owner ruling 2026-11-24). The file's object holds the function with the bytes and the call targets of Fable.exe. The included files do not change.

| row | name at HEAD | now | unit |
|---|---|---|---|
| 0x004302CD | `std::list_T_004302cd::~list_T_004302cd(void)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long>>, std::less<CCharString>, std::allocator<std::pair<C ...` | 0x0045433F |
| 0x004405D0 | `void CActiveFile_OnReadFinished(CActiveFile *)` | `std::_List_base<NPlayerGui::CScriptScreenText, std::allocator<NPlayerGui::CScriptScreenText>>::~_List_base<NPlayerGui::CScriptScreenText, std::allocator<NPlayerGui::C ...` | 0x0043A570 |
| 0x00440CB0 | `void CActiveFile_OnReadFinished(CActiveFile *)` | `std::list<NPlayerGui::CScriptScreenText, std::allocator<NPlayerGui::CScriptScreenText>>::~list<NPlayerGui::CScriptScreenText, std::allocator<NPlayerGui::CScriptScreen ...` | 0x0043A570 |
| 0x0045071A | `void LTextTreeWalkThrough_BuildTreeArray(CTree *, void *, Node *)` | `void std::_Rb_tree<EWorldMapNameGraphic, std::pair<EWorldMapNameGraphic const, unsigned long>, std::_Select1st<std::pair<EWorldMapNameGraphic const, unsigned long>>,  ...` | 0x00450F50 |
| 0x004519C2 | `void dtor_004519c2(CActiveFile *)` | `std::_Rb_tree<EOpinionDeedType, std::pair<EOpinionDeedType const, bool>, std::_Select1st<std::pair<EOpinionDeedType const, bool>>, std::less<EOpinionDeedType>, std::a ...` | 0x00453465 |
| 0x00457DE7 | `void * CSpecialAbilitiesSummonSpellDef_scalar_deleting_destructor(CSpecialAbilitiesSummonSpellDef *, int, unsigned int)` | `void * CSpecialAbilitiesSummonSpellDef::`scalar deleting dtor'(unsigned int)` | 0x00457DA9 |
| 0x004AD960 | `CRetailTree_erase004aa650::~CRetailTree_erase004aa650(void)` | `CBulletTimeManager::~CBulletTimeManager(void)` | 0x004A6E30 |
| 0x00512890 | `void CActiveFile_OnReadFinished(CActiveFile *)` | `std::_List_base<CIntelligentPointer<CThingAICreature>, std::allocator<CIntelligentPointer<CThingAICreature>>>::~_List_base<CIntelligentPointer<CThingAICreature>, std: ...` | 0x006DDB80 |
| 0x005142E0 | `void CActiveFile_OnReadFinished(CActiveFile *)` | `std::list<CIntelligentPointer<CThingAICreature>, std::allocator<CIntelligentPointer<CThingAICreature>>>::~list<CIntelligentPointer<CThingAICreature>, std::allocator<C ...` | 0x006DDB80 |
| 0x00550800 | `T::~T(void)` | `CIVCountedPointeeBase::~CIVCountedPointeeBase(void)` | 0x004664FF |
| 0x0056A320 | `CRetailTree_erase00569a80::~CRetailTree_erase00569a80(void)` | `std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::pair<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity const, std::vector<std::pair<float, CWi ...` | 0x0056A580 |
| 0x0057988C | `std::list_T_0057988c::~list_T_0057988c(void)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, unsigned long>, std::_Select1st<std::pair<CCharString const, unsigned long>>, std::less<CCharString>, std::all ...` | 0x00579B0A |
| 0x005938D5 | `std_pair_dtor` form of its own file | `void * std::pair<long, CDefPointer<CContextSensitiveItemDef const>>::`scalar deleting dtor'(unsigned int)` | 0x00594697 |
| 0x00743960 | `void * CModeDragonStrafe_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDragonStrafe::`scalar deleting dtor'(unsigned int)` | 0x007438A0 |
| 0x00743A40 | `void * CModeIntangiblePointer_00743a40::`scalar deleting dtor'(unsigned int)` | `void * NCreatureMode::CModeDragonStrafeBurninate::`scalar deleting dtor'(unsigned int)` | 0x00743990 |
| 0x00746CE0 | `void * CTCBed_scalar_deleting_destructor(CTCBed *, int, unsigned int)` | `void * CTCBed::`scalar deleting dtor'(unsigned int)` | 0x00746820 |
| 0x0078AFA0 | `void * CTCHeroRangedAttacks_scalar_deleting_destructor(CTCHeroRangedAttacks *, int, unsigned int)` | `void * CTCHeroRangedAttacks::`scalar deleting dtor'(unsigned int)` | 0x00789BB0 |
| 0x007B9D10 | `void * CTCTavernTable_scalar_deleting_destructor(CTCTavernTable *, int, unsigned int)` | `void * CTCTavernTable::`scalar deleting dtor'(unsigned int)` | 0x007B8710 |
| 0x007E48C0 | `void * CTCWillResponse_scalar_deleting_destructor(CTCWillResponse *, int, unsigned int)` | `void * CTCWillResponse::`scalar deleting dtor'(unsigned int)` | 0x007E3C70 |
| 0x007E4C50 | `void * CTCCreditsUI_scalar_deleting_destructor(CTCCreditsUI *, int, unsigned int)` | `void * CTCCreditsUI::`scalar deleting dtor'(unsigned int)` | 0x007E4A50 |
| 0x008E36B0 | `void * CModeRockTrollVulnerable_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeRockTrollVulnerable::`scalar deleting dtor'(unsigned int)` | 0x008D7DE0 |
| 0x008E39D0 | `void * CModeConversation_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeConversation::`scalar deleting dtor'(unsigned int)` | 0x008D9220 |


**Names.** The new name of a row is the name the compiler gives the function in the unit. Other landed rows still call four of these functions by another spelling: 0x004302CD (0x004E4552), 0x004519C2 (0x00456D43), 0x00512890 (0x0065B598, 0x0065C36E) and 0x005142E0 (0x006D58F0, 0x007BB630). This kit does not touch them.

**Selection.** The rows turn from strong to pick-any. For the template functions, the template classes' members and the deleting destructors that is what the compiler always makes. Two destructors of ordinary classes are in HOME_CHANGE.tsv:

- 0x004AD960 ~CBulletTimeManager: compiler-generated in Ego_r.pdb and FableWin.pdb (`tpi_flags.py`), no class table stored. The class's one member with a destructor is `BulletTimeInfoMap` at +0x00, so the code is that of the map's destructor. Why it is the class's: Fable.exe has this code three times over the same tree (all three call 0x004AA650), and the other two names are landed: 0x004AC4E0 is `~_Rb_tree` and 0x004AD1D0 is `~map` of `map<void *, CBulletTimeManager::CBulletTimeInfo>`. The linker keeps one copy for each name, so the third is another function. FableWin.pdb has `??1CBulletTimeManager@@QAE@XZ` in world.obj, beside the code of CWorld, and the compiler emits exactly these three out of line for CWorld::Init (0x004A6E30). Fable.exe has no call of 0x004AD960 (nor of the other two): the only user has it inline, `boost::checked_delete<CBulletTimeManager>` 0x004AE080, which CWorld's destructor calls at 0x004A6CAD with its member PBulletTimeManager (+0x68). All three landed objects that hold a copy equal Fable.exe.
- 0x00550800 ~CIVCountedPointeeBase: written in the source, but inline in its header: FableWin.pdb has it from definition_manager.obj, which has nothing to do with the class, and Fable.exe has the body (the store of the class table 0x012354D0) inside 0x004C2F50, the deleting destructor of CEngineMeshEffect. 108 landed objects hold a copy, and all 108 equal Fable.exe.

**Copies in other landed objects** (all landed objects that define the 22 functions were compiled and compared with Fable.exe): equal, except five that no function of their object uses: 0x004302CD in 0x004304E0, 0x004317D0, 0x006768F0 and 0x009D4E90, and 0x0057988C in 0x009CE180. The five rows are the same at HEAD.

**Left out.** 0x0065D8D0: its unit 0x00660587 is also the user of a copy that differs (0x00659800 has the same one). 0x00428D39 (NUISystem::CAction's deleting destructor) and 0x0042D191 (an assignment of a map): used copies in 0x005CD074, and in 0x0053B321 and 0x0053CD69, differ from the home; they have to be cured first. 0x00C45030 and 0x00C55660: the sound range belongs to C. 0x007CBC20: its unit 0x007CA8E0 has a short class table, which the row would repeat.

**Compiler flags.** A thin row is compiled as its unit is. One catalogue line changes for that (CATALOG_EDITS.tsv): 0x004AD960 gets `/Gr`. The other 21 rows had the unit's flags already.

**Tests.** The tests of 0x00512890 and 0x005142E0 linked the old free function by name. They now link the row's object and call the row's own function: a list with two nodes (each element destroyed with flags 0, both nodes and the head freed in this order) and an empty list. They run the real `clear`, which was a stub before.

**Checks.** CHECKS

## Landing
- Queue subject: `land: 22 rows are thin rows of the file that already holds their function (E1_THIN_3)`
- Body: `Option S thin rows: template members, deleting destructors and two inline destructors, compiled from the file that uses them. No function byte changes.`
