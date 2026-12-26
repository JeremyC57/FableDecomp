# E4_CALLS_1: 68 rows call 54 functions by their original names

Built at a74cb70d83 with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** These rows called a function under a made-up or wrong name (`CreateUIDef`, `CQuestManager::BuildLoadSections`, `CThingSearchTools::PeekAllThings`, ...), often through a class made up in the row. Other landed rows use the right name for the same address, so a linker sees two functions where Fable.exe has one.

**Change.** Each row calls the function by its original name, through the shared class where one exists. For each line the address the call goes to in Fable.exe was read: it is the address in the table.

| | |
|---|---|
| rows | 68 (66 with corrected names, 2 with a declaration only: 0x00818180, 0x008181E0) |
| names corrected | 88 places |
| functions called under another name | 54 |
| rows that change their own name | 20 |

## Own names that change
| row | was | is |
|---|---|---|
| 0x0045D57D | `CBase_00431ed0_Derived_0045d57d::operator=` | `CCameraManagerSetDef::operator=` |
| 0x004E6CC6 | `CBase_00431ed0_Derived_004e6cc6::operator=` | `CAreaOfEffectAttackDef::operator=` |
| 0x004DA6C8 | `CHitLocation_004da6c8::~CHitLocation_004da6c8` | `NHitLocations::CHitLocation::~CHitLocation` |
| 0x004DD7EA | `CLandscapeBackgroundPatch::VectorDeletingDtor` | the deleting destructor of `NHitLocations::CHitLocation` |
| 0x0047C250 | `Construct_PairULongDefClassInfo_0047c250` | `std::_Construct<CHeroLogBook::CQuestDesc, ...>` |
| 0x006B6670 | `N006b6670::_Construct` | `std::_Construct<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry, ...>` |
| 0x00516D90 | `CAFile::ReadVar<int>(int*, ...)` | `CAFile::ReadVar<unsigned long>(unsigned long&, ...)` |
| 0x00572672 | `CTCInventoryExperience_Methods::UpdateExternalExperienceSpendStat` | `CTCInventoryExperience::UpdateExternalExperienceSpendStat` |
| 0x006448A4 | `DrawMoralityNative::Draw` | `NPlayerGui::CDrawMorality::Draw` |
| 0x0065BE32 | `CGuiControlComboBox_0065be32::ReleaseMembers` | `CTCVillage::ClearOutInvalidTasks()` |
| 0x0066106D 0x0066107F 0x00661091 0x006610A3 0x006610B5 | `InvokeOnSelf_006603a0` and four more of that kind | `CTCVillage::ClearOutInvalidTasks<T>` for the tasks Torch, Horn, Patrol, PickCrops, SecuritySweep |
| 0x0066C630 | `CRegionMinimap_SetRegionMapExtents::SetRegionMapExtents` | `CRegionMinimap::SetRegionMapExtents` |
| 0x0066CB00 | `CRegionMinimap_Methods::InitialiseTexture` | `CRegionMinimap::InitialiseTexture` |
| 0x0066CC40 | `CRegionMinimap_Methods::InitialiseRegionMinimapSize` | `CRegionMinimap::InitialiseRegionMinimapSize` |
| 0x006D65C0 | `S::M` | `CTCHeroExperience::SetExperienceSpentOnStat` |
| 0x006E84A0 | `CCombatWheel::IsCombatRingOuterRing` (no outer class) | `CDefendingCombatantInfo::CCombatWheel::IsCombatRingOuterRing` |
All are in Ego_r.pdb or FableWin.pdb except three: 0x004DD7EA is made by the compiler, and the two `std::_Construct` instances are of the STLport template (the PDBs come from builds with another STL, where the same function template has another form). As for the landed `_Construct` rows, no descriptive line is needed.

- 0x00516D90: the retail bytes fit any 4-byte type. FableWin's world_map.obj has the instances `<unsigned long>` and `<unsigned char>` one after the other; Fable.exe has them one after the other at 0x00516D90 and 0x00516E10.
- 0x0045D57D, 0x004E6CC6: the only caller of each is the class's `Copy` (a tail jump at 0x0045D578 and 0x004E6CC1).

## Homes that change
Three functions are flagged compiler-generated in the type records of both Ego_r.pdb and FableWin.pdb. Their bodies stay written out, now as inline functions:
- Home change: 0x0045D57D becomes the pick-any home (`CCameraManagerSetDef::operator=`).
- Home change: 0x004E6CC6 becomes the pick-any home (`CAreaOfEffectAttackDef::operator=`).
- Home change: 0x004DA6C8 becomes the pick-any home (`NHitLocations::CHitLocation::~CHitLocation`). The written, empty destructor gives the same 47 bytes as 0x004DA6C8.

Copies of 0x004DA6C8 in other objects: all 162 rows that name `CHitLocation` were compiled. Three objects held a copy, none equal to 0x004DA6C8.
- 0x008181E0 and 0x00818180: their row-local class had no destructor declared, so each object got an unused 20-byte copy that calls two others. They are in this kit: the destructor is declared, and the copy is gone.
- 0x00816AC0 (`CTCHitLocations::OnInitialActivate`, not in the kit) keeps its copy; see the next paragraph.

**The unused copy in 0x00816AC0** (rule "Unused copies"; listed in `DIFFCOPY_OK.txt`).
- (a) Nothing in the object calls it or takes its address; only its own unwind record (`.debug$F`) names it.
- (b) It stands there at HEAD under exactly this name. The kit changes neither the row nor any of the 99 headers it includes.
- (c) It does the same as the home. Both release the armour pointer at +8, then the definition pointer at +4: test for null, decrement the count, call slot 1 at zero, clear the pointer. Two things differ: the home clears with `and dword ptr [esi+8],0` where the copy has `mov dword ptr [esi+8],0` (the same at +4), and the second release reads the class table into `eax` in the home and `edx` in the copy.
- (d) The home comes first: `link_order.txt` has 0x004DA6C8 at line 6543 and 0x00816AC0 at line 24024; `order_link.py 004da6c8:00816ac0` finds no pair in the wrong order. Line for `link_order_first.tsv` (the coordinator's file; this kit does not edit it): `004da6c8 / 00816ac0 / ??1CHitLocation@NHitLocations@@QAE@XZ / same / False`.
- (e) Removing it was tried: with the destructor only declared, the copy is gone, but the row calls it instead of expanding it and grows from 421 bytes (equal to Fable.exe) to 424 bytes that differ from offset 2 on.

Eight more are pick-any by the compiler's own rule, so they need no line in `HOME_CHANGE.tsv`; no place where one is expanded was found: 0x0047C250 and 0x006B6670 (function templates), 0x0066106D 0x0066107F 0x00661091 0x006610A3 0x006610B5 (template members; called from 0x0065BE39..0x0065BE65), 0x004DD7EA (deleting destructor).

## Per address: is the old name gone?
For each address the names in the compiled objects and in the sources were both checked. "Object" below means that a row's object still uses another name; "source" means that only a declaration is left that no object uses.

| address | name | rows that still have another name |
|---|---|---|
| 0x00431ED0 | `CParentDefClassBase::operator=` | object: 0x004E45F7 (C) |
| 0x0045BC09 | `vector<unsigned long>::operator=` | object: 0x00ADC120 (C) |
| 0x0049C770 | `CThingSearchTools::PeekClassList` | object: 0x0052B270 0x006CD3B0 0x00914B20 0x0093F8A0 (C), 0x004B26B0 0x0051F980 0x0051FA00 0x00783850 (not in this kit); source: 0x006698D0 0x00685EE0 0x007461C0 |
| 0x004A96F0 | `CIntelligentPointer<CThing>(CThing*)` | object: 0x004DABBC 0x004DB15E 0x0078839A 0x00789238 0x007898A3 (C), 0x00961E80 (C's plan R4_NAMES_11), 0x00961FB0 (see Left out) |
| 0x004AB8F0 | `IS_THING_ALIVE<CIntelligentPointer<CThingAICreature>>` | object: 0x0065AC83 0x0065FBE1 (C), 0x0065C36E (left out) |
| 0x004ABA70 | `_Rb_tree<CCharString, ...>::_M_erase` | object: 0x00A2D090 (its own name is made up too) |
| 0x004AC380 | `_Rb_tree<CCharString, ...>::insert_unique` | object: 0x006B94E0 0x006B9530 0x009E5420 0x009E54E0 (C) |
| 0x00514160 | `vector<long>(const vector<long>&)` | object: 0x0051C110 0x00F38410 (C) |
| 0x00661600 | `CTCPerceiveThing::IsThingPerceived` | object: 0x006D1E30 0x008645E0 0x0091DB50 (C), 0x00864250 (not in this kit) |
| 0x00661EC0 | `CThingCreatureBase::GetCombatManager() const` | object: 0x008E7040 (C) |
| 0x00661FF0 | `CThingCreatureBase::GetSex` | object: 0x0088EA50 (C) |
| 0x006B58F0 | `vector<...::CThemeWeight>(const vector&)` | object: 0x00889B20 (`struct` instead of `class` for the element) |
| 0x006E9200 | `CDefendingCombatantInfo::CCombatWheel::SetAttackerProngAsBlocked` | source: 0x006E9450 0x006E9EC0 |
| the other 41 | | none found, in objects or in sources |

## Copies and class tables
- 0x004B3060 0x004B3260 0x004B33E0 0x004B35E0 now use the shared `std::set`, so each object holds a copy of `_Rb_global<bool>::_M_increment`. It equals the home 0x004292C0.
- 0x0064A3C7 only declares the list member it calls (`push_front`), so no copy of it stands in the object.
- 0x0066CB00: the row-local `CSurface` had a made-up first virtual `v00`. It is the destructor, as in the shared header, so the class table 0x0122F84C is right now.

## Shared headers
Each new text stands behind its own new switch; without the switch nothing changes.
- `CDefendingCombatantInfo.h`: declares `IsCombatRingOuterRing` and `SetAttackerProngAsBlocked` of the combat wheel, and the inline `GetWheelRadius`.
- `CRegionMinimap.h`: declares `SetRegionMapExtents`, `InitialiseTexture`, `InitialiseRegionMinimapSize`.
- `CTCHeroExperience.h`: declares `SetExperienceSpentOnStat`.
- `CTCInventoryExperience.h`: declares `UpdateExternalExperienceSpendStat`.
- `CTCVillage.h`: declares `ClearOutInvalidTasks()` and the member template `ClearOutInvalidTasks<T>`. A second switch adds the template's body and its predicate `CIsNotValid<T>`, once for the five rows.
- `CCameraManagerSetDef.h`, `CAreaOfEffectAttackDef.h`: declare `operator=`.

## Rows that were in C's plans
- Same names as in C's plan: 0x00516D90, 0x006448A4, 0x0066CC40, 0x0045D57D, 0x004E6CC6, 0x005C14C4, 0x0066CB00.
- 0x004B3260, 0x004B35E0: C's plan corrected the tree's `_M_erase` and kept `BuildLoadSections`. Here the called 0x004B2CA0 is `CQuestManager::GetActiveQuestSectionNames`, the name in the PDBs, and the container is the shared `std::set<CCharString>`.
- 0x0065BE32: C noted that the five homes are members; so they are here (`CTCVillage::ClearOutInvalidTasks<T>`, FableWin.pdb).
- 0x0065C36E is left out (see below).
- 0x00516180 (`ReadVar`, `<int>` or `<long>`) is not touched; C decides.

## Per line
| row | name in the code at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x0045D57D | `CBase_00431ed0 & CBase_00431ed0::operator=(CBase_00431ed0 const &)` | `CParentDefClassBase & CParentDefClassBase::operator=(CParentDefClassBase const &)` | 0x00431ED0 |
| 0x004611D6 | `void BaseDef::BaseCopy(CDefClassBase const *)` | `CParentDefClassBase & CParentDefClassBase::operator=(CParentDefClassBase const &)` | 0x00431ED0 |
| 0x004E6CC6 | `CBase_00431ed0 & CBase_00431ed0::operator=(CBase_00431ed0 const &)` | `CParentDefClassBase & CParentDefClassBase::operator=(CParentDefClassBase const &)` | 0x00431ED0 |
| 0x004336BC | `void * CreateUIDef(void)` | `CDefClassBase * NUISystem::CUIDef::Alloc(void)` | 0x00433670 |
| 0x0064560D | `CWideString SScriptLine::GetText(void) const` | `CWideString NPlayerGui::CScreenMessage::GetText(void) const` | 0x004380A0 |
| 0x0064560D | `bool SScriptLine::IsHighlighted(void) const` | `bool NPlayerGui::CScreenMessage::IsHardCoded(void) const` | 0x004381B0 |
| 0x006448A4 | `PlayerGuiDefNative * PeekGuiDef(void)` | `CPlayerGuiDef const & CPlayerGui::PeekGuiDef(void)` | 0x00438570 |
| 0x0064F6DC | `GuiOracleDefView * PeekGuiDef(void)` | `CPlayerGuiDef const & CPlayerGui::PeekGuiDef(void)` | 0x00438570 |
| 0x0082BA00 | `CPlayerGuiDef * PeekGuiDef(void)` | `CPlayerGuiDef const & CPlayerGui::PeekGuiDef(void)` | 0x00438570 |
| 0x0082BE60 | `CPlayerGuiDef * PeekGuiDef(void)` | `CPlayerGuiDef const & CPlayerGui::PeekGuiDef(void)` | 0x00438570 |
| 0x00625350 | `CAssignedMember & CAssignedMember::operator=(CAssignedMember const &)` | `std::vector<unsigned long, std::allocator<unsigned long>> & std::vector<unsigned long, std::allocator<unsigned long>>::operator=(std::vector<unsigned long, std::allocator<unsigned long>> const &)` | 0x0045BC09 |
| 0x004611D6 | `void SubDef::Copy_004611f5(void const *)` | `std::vector<CObjectFamilyEntry, std::allocator<CObjectFamilyEntry>> & std::vector<CObjectFamilyEntry, std::allocator<CObjectFamilyEntry>>::operator=(std::vector<CObjectFamilyEntry, std::allocator<CObjectFamilyEntry>> const &)` | 0x004611F5 |
| 0x0074C5F0 | `void GFSerialiseVectorBinaryOutLong(CDataOutputStream *, CLongVector *)` | `void GFSerialiseVectorBinaryOut<long>(CDataOutputStream &, std::vector<long, std::allocator<long>> &)` | 0x00466A75 |
| 0x007B1F10 | `void GFSerialiseVectorBinaryOutLong(CDataOutputStream *, CLongVector *)` | `void GFSerialiseVectorBinaryOut<long>(CDataOutputStream &, std::vector<long, std::allocator<long>> &)` | 0x00466A75 |
| 0x0074C5F0 | `void GFSerialiseVectorBinaryInLong(CMemoryDataInputStream *, CLongVector *)` | `void GFSerialiseVectorBinaryIn<long>(CMemoryDataInputStream &, std::vector<long, std::allocator<long>> &)` | 0x00466AA7 |
| 0x007B1F10 | `void GFSerialiseVectorBinaryInLong(CMemoryDataInputStream *, CLongVector *)` | `void GFSerialiseVectorBinaryIn<long>(CMemoryDataInputStream &, std::vector<long, std::allocator<long>> &)` | 0x00466AA7 |
| 0x0047C250 | `CDefInfoContainer::CDefInfoContainer(CDefInfoContainer const &)` | `std::vector<CHeroLogBook::CQuestObjectiveDesc, std::allocator<CHeroLogBook::CQuestObjectiveDesc>>::vector<CHeroLogBook::CQuestObjectiveDesc, std::allocator<CHeroLogBook::CQuestObjectiveDesc>>(std::vector<CHeroLogBook::CQuestObjectiveDesc, std::allocator<CHeroLogBook::CQuestObjectiveDesc>> const &)` | 0x0047BA50 |
| 0x008E8AC0 | `CThingList * CThingSearchTools::PeekAllThings(void) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekClassList(void) const` | 0x0049C770 |
| 0x00910740 | `CThingList * CThingSearchTools::PeekAllThings(void) const` | `std::list<CClass *, std::allocator<CClass *>> const & CThingSearchTools::PeekClassList(void) const` | 0x0049C770 |
| 0x004DAEE9 | `CIntelligentPointer::CIntelligentPointer(CThing *)` | `CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(CThing *)` | 0x004A96F0 |
| 0x004DB3DB | `CIntelligentPointer_CThing::CIntelligentPointer_CThing(CThing *)` | `CIntelligentPointer<CThing>::CIntelligentPointer<CThing>(CThing *)` | 0x004A96F0 |
| 0x00658F41 | `bool IS_THING_ALIVE(CIntelligentPointer<CThingAICreature> const &)` | `bool IS_THING_ALIVE<CIntelligentPointer<CThingAICreature>>(CIntelligentPointer<CThingAICreature> const &)` | 0x004AB8F0 |
| 0x004B3060 | `void CSectionSet::Erase(CSectionNode *)` | `void std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString>>::_M_erase(std::_Rb_tree_node<CCharString> *)` | 0x004ABA70 |
| 0x004B3260 | `void CSectionSet::Erase(CSectionNode *)` | `void std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString>>::_M_erase(std::_Rb_tree_node<CCharString> *)` | 0x004ABA70 |
| 0x004B33E0 | `void CSectionSet::Erase(CSectionNode *)` | `void std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString>>::_M_erase(std::_Rb_tree_node<CCharString> *)` | 0x004ABA70 |
| 0x004B35E0 | `void CSectionSet::Erase(CSectionNode *)` | `void std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString>>::_M_erase(std::_Rb_tree_node<CCharString> *)` | 0x004ABA70 |
| 0x004B3060 | `CSectionInsertResult CSectionSet::Insert(CCharString const &)` | `std::pair<std::_Rb_tree_iterator<CCharString, std::_Nonconst_traits<CCharString>>, bool> std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString>>::insert_unique(CCharString const &)` | 0x004AC380 |
| 0x004B33E0 | `CSectionInsertResult CSectionSet::Insert(CCharString const &)` | `std::pair<std::_Rb_tree_iterator<CCharString, std::_Nonconst_traits<CCharString>>, bool> std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString>>::insert_unique(CCharString const &)` | 0x004AC380 |
| 0x004B3060 | `void CQuestManager::BuildLoadSections(CSectionSet *)` | `void CQuestManager::GetActiveQuestSectionNames(std::set<CCharString, std::less<CCharString>, std::allocator<CCharString>> &) const` | 0x004B2CA0 |
| 0x004B3260 | `void CQuestManager::BuildLoadSections(CSectionSet *)` | `void CQuestManager::GetActiveQuestSectionNames(std::set<CCharString, std::less<CCharString>, std::allocator<CCharString>> &) const` | 0x004B2CA0 |
| 0x004B33E0 | `void CQuestManager::BuildLoadSections(CSectionSet *)` | `void CQuestManager::GetActiveQuestSectionNames(std::set<CCharString, std::less<CCharString>, std::allocator<CCharString>> &) const` | 0x004B2CA0 |
| 0x004B35E0 | `void CQuestManager::BuildLoadSections(CSectionSet *)` | `void CQuestManager::GetActiveQuestSectionNames(std::set<CCharString, std::less<CCharString>, std::allocator<CCharString>> &) const` | 0x004B2CA0 |
| 0x004DD7EA | `void CLandscapeBackgroundPatch::ScalarDtor(void)` | `NHitLocations::CHitLocation::~CHitLocation(void)` | 0x004DA6C8 |
| 0x004DD7EA | `void * CLandscapeBackgroundPatch::VectorDeletingDtor(unsigned int)` | `void * NHitLocations::CHitLocation::`scalar deleting dtor'(unsigned int)` | 0x004DD7EA |
| 0x005C14C4 | `CLongVector::CLongVector(CLongVector const &)` | `std::vector<long, std::allocator<long>>::vector<long, std::allocator<long>>(std::vector<long, std::allocator<long>> const &)` | 0x00514160 |
| 0x0066CC40 | `void RegionVec::Build(CRegion *)` | `std::vector<long, std::allocator<long>>::vector<long, std::allocator<long>>(std::vector<long, std::allocator<long>> const &)` | 0x00514160 |
| 0x0051A240 | `void CAFile::ReadVar(int *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned long>(unsigned long &, CASuspendableProcess *)` | 0x00516D90 |
| 0x0051CBB0 | `void CAFile::ReadVar(int *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned long>(unsigned long &, CASuspendableProcess *)` | 0x00516D90 |
| 0x008269A0 | `void CAFile::ReadVar(int *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned long>(unsigned long &, CASuspendableProcess *)` | 0x00516D90 |
| 0x00826A00 | `void CAFile::ReadVar(int *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned long>(unsigned long &, CASuspendableProcess *)` | 0x00516D90 |
| 0x008275B0 | `void CAFile::ReadVar(int *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned long>(unsigned long &, CASuspendableProcess *)` | 0x00516D90 |
| 0x0051A240 | `void CAFile::ReadVar(unsigned char *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned char>(unsigned char &, CASuspendableProcess *)` | 0x00516E10 |
| 0x0051CBB0 | `void CAFile::ReadVar(unsigned char *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned char>(unsigned char &, CASuspendableProcess *)` | 0x00516E10 |
| 0x008269A0 | `void CAFile::ReadVar(unsigned char *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned char>(unsigned char &, CASuspendableProcess *)` | 0x00516E10 |
| 0x00826A00 | `void CAFile::ReadVar(unsigned char *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned char>(unsigned char &, CASuspendableProcess *)` | 0x00516E10 |
| 0x008275B0 | `void CAFile::ReadVar(unsigned char *, CASuspendableProcess *)` | `void CAFile::ReadVar<unsigned char>(unsigned char &, CASuspendableProcess *)` | 0x00516E10 |
| 0x005580B0 | `bool AreAllowedToCoexist(long, long)` | `bool AreAllowedToCoexist(enum EGameAction, enum EGameAction)` | 0x005578A0 |
| 0x00572672 | `CTCHeroExperience_Calls * CTCInventoryExperience_Methods::GetTCHeroExperience(void)` | `CTCHeroExperience * CTCInventoryExperience::GetTCHeroExperience(void)` | 0x0056FF3D |
| 0x005B5BE6 | `long & CSuitPartMap::operator[](long const &)` | `long & std::map<enum EClothingSuitPart, long, std::less<enum EClothingSuitPart>, std::allocator<std::pair<enum EClothingSuitPart const, long>>>::operator[](enum EClothingSuitPart const &)` | 0x005BBBF3 |
| 0x006D7CB0 | `long CTCInventoryAbilities::GetAbilityStatType(enum EHeroAbility)` | `enum EHeroExperienceStatCategory CTCInventoryAbilities::GetAbilityStatType(enum EHeroAbility) const` | 0x005EDEEB |
| 0x0064A3C7 | `void CRetailLongList::push_front(long const &)` | `void std::list<long, std::allocator<long>>::push_front(long const &)` | 0x00655ECE |
| 0x009444E0 | `bool CTCVillage::IsThereACratePutDownTask(void)` | `bool CTCVillage::IsThereACratePutDownTask(void) const` | 0x00658E09 |
| 0x0065C781 | `void CTCVillage::ReleaseInvalidTasks(void)` | `void CTCVillage::ClearOutInvalidTasks(void)` | 0x0065BE32 |
| 0x0066106D | `void CSelfTarget_006603a0::Method_006603a0(CSelfTarget_006603a0 *)` | `void std::list<CCountedPointer<CVillageTaskTorch>, std::allocator<CCountedPointer<CVillageTaskTorch>>>::remove_if<CIsNotValid<CVillageTaskTorch>>(CIsNotValid<CVillageTaskTorch>)` | 0x006603A0 |
| 0x0066107F | `void CSelfTarget_006603dd::Method_006603dd(CSelfTarget_006603dd *)` | `void std::list<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn>>>::remove_if<CIsNotValid<CVillageTaskHorn>>(CIsNotValid<CVillageTaskHorn>)` | 0x006603DD |
| 0x00661091 | `void CSelfTarget_0066041a::Method_0066041a(CSelfTarget_0066041a *)` | `void std::list<CCountedPointer<CVillageTaskPatrol>, std::allocator<CCountedPointer<CVillageTaskPatrol>>>::remove_if<CIsNotValid<CVillageTaskPatrol>>(CIsNotValid<CVillageTaskPatrol>)` | 0x0066041A |
| 0x006610A3 | `void CSelfTarget_00660457::Method_00660457(CSelfTarget_00660457 *)` | `void std::list<CCountedPointer<CVillageTaskPickCrops>, std::allocator<CCountedPointer<CVillageTaskPickCrops>>>::remove_if<CIsNotValid<CVillageTaskPickCrops>>(CIsNotValid<CVillageTaskPickCrops>)` | 0x00660457 |
| 0x006610B5 | `void CSelfTarget_00660494::Method_00660494(CSelfTarget_00660494 *)` | `void std::list<CCountedPointer<CVillageTaskSecuritySweep>, std::allocator<CCountedPointer<CVillageTaskSecuritySweep>>>::remove_if<CIsNotValid<CVillageTaskSecuritySweep>>(CIsNotValid<CVillageTaskSecuritySweep>)` | 0x00660494 |
| 0x0065BE32 | `void CGuiControlComboBox_0065be32::Release4c(CMember_0065be32 *)` | `void CTCVillage::ClearOutInvalidTasks<CVillageTaskTorch>(std::list<CCountedPointer<CVillageTaskTorch>, std::allocator<CCountedPointer<CVillageTaskTorch>>> &) const` | 0x0066106D |
| 0x0065BE32 | `void CGuiControlComboBox_0065be32::Release50(CMember_0065be32 *)` | `void CTCVillage::ClearOutInvalidTasks<CVillageTaskHorn>(std::list<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn>>> &) const` | 0x0066107F |
| 0x0065BE32 | `void CGuiControlComboBox_0065be32::Release54(CMember_0065be32 *)` | `void CTCVillage::ClearOutInvalidTasks<CVillageTaskPatrol>(std::list<CCountedPointer<CVillageTaskPatrol>, std::allocator<CCountedPointer<CVillageTaskPatrol>>> &) const` | 0x00661091 |
| 0x0065BE32 | `void CGuiControlComboBox_0065be32::Release58(CMember_0065be32 *)` | `void CTCVillage::ClearOutInvalidTasks<CVillageTaskPickCrops>(std::list<CCountedPointer<CVillageTaskPickCrops>, std::allocator<CCountedPointer<CVillageTaskPickCrops>>> &) const` | 0x006610A3 |
| 0x0065BE32 | `void CGuiControlComboBox_0065be32::Release5c(CMember_0065be32 *)` | `void CTCVillage::ClearOutInvalidTasks<CVillageTaskSecuritySweep>(std::list<CCountedPointer<CVillageTaskSecuritySweep>, std::allocator<CCountedPointer<CVillageTaskSecuritySweep>>> &) const` | 0x006610B5 |
| 0x00665E90 | `bool CTCPerceiveThing::CanSeeOrSmellPerceivedThing(void) const` | `bool CTCPerceiveThing::IsThingPerceived(void) const` | 0x00661600 |
| 0x00864D00 | `bool CTCPerceiveThing::CanSeeOrSmellPerceivedThing(void) const` | `bool CTCPerceiveThing::IsThingPerceived(void) const` | 0x00661600 |
| 0x00932990 | `bool CTCPerceiveThing::CanSeeOrSmellPerceivedThing(void) const` | `bool CTCPerceiveThing::IsThingPerceived(void) const` | 0x00661600 |
| 0x0093D800 | `bool CTCPerceiveThing::CanSeeOrSmellPerceivedThing(void)` | `bool CTCPerceiveThing::IsThingPerceived(void) const` | 0x00661600 |
| 0x006EBA60 | `CombatLists::CCombatManager * CombatLists::CThingCreatureBase::GetCombatManager(void)` | `CCombatManager const & CThingCreatureBase::GetCombatManager(void) const` | 0x00661EC0 |
| 0x00658F41 | `long CThingAICreature::GetKindQuery(void)` | `enum ESex CThingCreatureBase::GetSex(void) const` | 0x00661FF0 |
| 0x008330D0 | `enum ESex CThingAICreature::GetSex(void) const` | `enum ESex CThingCreatureBase::GetSex(void) const` | 0x00661FF0 |
| 0x006E9700 | `CCombatTypeDef const * CThingCreatureBase::GetCombatTypeDef(void) const` | `CCombatTypeDef const & CThingCreatureBase::GetCombatTypeDef(void) const` | 0x00666D10 |
| 0x006EBA60 | `CCombatTypeDef * CombatLists::CThingCreatureBase::GetCombatTypeDef(void)` | `CCombatTypeDef const & CThingCreatureBase::GetCombatTypeDef(void) const` | 0x00666D10 |
| 0x00865AC0 | `CCombatTypeDef const * CThingCreatureBase::GetCombatTypeDef(void) const` | `CCombatTypeDef const & CThingCreatureBase::GetCombatTypeDef(void) const` | 0x00666D10 |
| 0x0066CC40 | `void CRegionMinimap_Methods::SetRegionMapExtents(int)` | `void CRegionMinimap::SetRegionMapExtents(CMap const &)` | 0x0066C630 |
| 0x00829D90 | `void CRegionMinimap::InitialiseRegionMinimapSize(CWorldMap *, CWorldRegion const *)` | `void CRegionMinimap::InitialiseRegionMinimapSize(CWorldMap const &, CRegion const &)` | 0x0066CC40 |
| 0x0082BA00 | `void CRegionMinimap::InitialiseRegionMinimapSize(CWorldMap *, CRegion *)` | `void CRegionMinimap::InitialiseRegionMinimapSize(CWorldMap const &, CRegion const &)` | 0x0066CC40 |
| 0x00675C00 | `CExpressionEntryVector & CExpressionEntryVector::operator=(CExpressionEntryVector const &)` | `std::vector<std::pair<enum EExpressionType, CExpressionSet::CEntry>, std::allocator<std::pair<enum EExpressionType, CExpressionSet::CEntry>>> & std::vector<std::pair<enum EExpressionType, CExpressionSet::CEntry>, std::allocator<std::pair<enum EExpressionType, CExpressionSet::CEntry>>>::operator=(std::vector<std::pair<enum EExpressionType, CExpressionSet::CEntry>, std::allocator<std::pair<enum EExpressionType, CExpressionSet::CEntry>>> const &)` | 0x00674400 |
| 0x00675C00 | `CWoundMorphEntryVector & CWoundMorphEntryVector::operator=(CWoundMorphEntryVector const &)` | `std::vector<std::pair<enum EBodyLocation, CWoundMorphs::CEntry>, std::allocator<std::pair<enum EBodyLocation, CWoundMorphs::CEntry>>> & std::vector<std::pair<enum EBodyLocation, CWoundMorphs::CEntry>, std::allocator<std::pair<enum EBodyLocation, CWoundMorphs::CEntry>>>::operator=(std::vector<std::pair<enum EBodyLocation, CWoundMorphs::CEntry>, std::allocator<std::pair<enum EBodyLocation, CWoundMorphs::CEntry>>> const &)` | 0x00674520 |
| 0x008B8CB0 | `float CCombatActionBase::GetAnimationFraction(void)` | `float CCreatureActionBase::GetPercentageComplete(void) const` | 0x006925E0 |
| 0x008EC3F0 | `float CCombatActionBase::GetProgressRatio(void)` | `float CCreatureActionBase::GetPercentageComplete(void) const` | 0x006925E0 |
| 0x008D75D0 | `bool IsThingCarryingMeleeWeapon(CThing *)` | `bool CTCCarrying::IsThingCarryingMeleeWeapon(CThing const &)` | 0x006A15A0 |
| 0x006B6670 | `N006b6670::CThemeWeightArray::CThemeWeightArray(N006b6670::CThemeWeightArray const &)` | `std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight, std::allocator<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>>::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight, std::allocator<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>>(std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight, std::allocator<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>> const &)` | 0x006B58F0 |
| 0x007A9FE0 | `void CEnvironmentSpellEffects::RadialBlurSetCenterWorldPos(void *, C3DVector const &)` | `void CEnvironmentSpellEffectInterpolator::RadialBlurSetCenterWorldPos(void *, C3DVector const &)` | 0x006B8310 |
| 0x007A9FE0 | `void * CEnvironmentSpellEffects::RadialBlurFadeTo(float, long, float, float, float, float, float, float)` | `void * CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float, enum NScreenEffect::ScreenEffectPriority, float, float, float, float, float, float)` | 0x006B8730 |
| 0x00572672 | `void CTCHeroExperience_Calls::SetExperienceSpentOnStat(enum EHeroTrainableStatType, long)` | `void CTCHeroExperience::SetExperienceSpentOnStat(enum EHeroTrainableStatType, long)` | 0x006D65C0 |
| 0x006E9700 | `bool CCombatWheel::IsCombatRingOuterRing(CCombatTypeDef const &, long) const` | `bool CDefendingCombatantInfo::CCombatWheel::IsCombatRingOuterRing(CCombatTypeDef const &, long) const` | 0x006E84A0 |
| 0x006E9680 | `float CCombatWheel::GetRingRadius(long) const` | `float CDefendingCombatantInfo::CCombatWheel::GetRingRadius(long) const` | 0x006E8850 |
| 0x006E9D10 | `void CCombatWheel::SetAttackerProngAsBlocked(CThingCreatureBase const &, CAttackingCombatantInfo &)` | `void CDefendingCombatantInfo::CCombatWheel::SetAttackerProngAsBlocked(CThingCreatureBase const &, CAttackingCombatantInfo &)` | 0x006E9200 |

**Left out.**
- 0x0065C36E: with the shared `std::list<CIntelligentPointer<CThingAICreature> >` its object gets an unused copy of the list's destructor that differs from the home 0x005142E0 (this object is built with frame pointers). So 0x00512890 and 0x00519420, which only this row would correct here, keep other names too (0x00512890 also in 0x0065B598, held by C).
- 0x00961FB0: with the shared `CIntelligentPointer<CThing>` the compiler swaps two registers, so the row keeps its own class until another form is found.
- 0x0041CFB2: the row holds a helper copy of `CManager::ShowErrorMessage` (home 0x0041DB84) with bytes that differ. With the right parameter type the copy would get the home's exact name, so the row stays as it is until the copy itself is cured.
- 0x00857B70: needs the full header of `CThingPlayerCreature`, which clashes with the row's own classes.
- 0x0064F6DC: only its call changes here. Its own class name `DrawQuestNative` (really `NPlayerGui::CDrawQuestInfo`) stands in C's plan.
- 0x00A2D090: its own name is not known yet.

**Row-local classes.** `CDrawMorality` (0x006448A4) and `CScreenMessage` (0x0064560D) are named in their rows as the PDBs name them; no header for either exists.

**Tests.** The test of 0x006448A4 links the row, so it declares the row's symbols under their new names; its checks are unchanged. The other tests are unchanged.

**Checks.** On base a74cb70d83: strict 68 of 68 with the unchanged checks, pre-check passed, kit tests 68 of 68, call targets 779 references with 0 bad, class tables of the five objects that hold one 0 bad, objects outside the kit with an orphaned name 0, strong-definition clashes 0, home choices measured on all 68 rows: 11 change, the 3 stated and the 8 named above; no row goes from pick-any to strong. Owner link gained 0, pick-any gate passed (0 unequal copies gained). Moves 43, expected 43. No call to an unknown name is new: 16 such names stand in six of the rows, all at HEAD too. Three rows differ from the builder's own prediction (`FINDINGS.tsv`): 0x004DA6C8 and 0x0065BE32 read `catalog_standin` until the Module lines of `CATALOG_EDITS.tsv` are in, 0x006B6670 becomes `agree_std`. `ship.sh --dry` stops at two points for the coordinator: the unequal unused copy in 0x00816AC0 (5 definers, 4 equal) and the two row-local classes above. Not checked here: the full gate; it runs at landing.

## Landing
- Queue subject: `land: 68 rows call functions by their original names (E4_CALLS_1)`
- Body: `The rows call 54 functions by the names of the PDBs, through the shared classes, and 20 rows get their own original name. Three compiler-generated functions become pick-any homes. No function byte changes.`
