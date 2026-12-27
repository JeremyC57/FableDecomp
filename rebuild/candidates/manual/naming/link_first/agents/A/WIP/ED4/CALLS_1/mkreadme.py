import os
E=os.environ['KEEP']+'/CALLS_1/'; per=open(os.environ['L']+'/perline.txt').read()
T='''# E4_CALLS_1: 68 rows call 54 functions by their original names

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
'''+per+'''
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
'''
open(E+'README_draft.md','w').write(T)
