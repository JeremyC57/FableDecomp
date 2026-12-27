# C_AISTATE_3: constructors, class tables and deleting destructors of 28 more AI state groups come from their Alloc files, 105 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

105 rows. 34 functions take another name; the others keep theirs and only call by better names. Shared headers: 32 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_AISTATE_3.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008FD29B | `void * CAIStateGroupBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroupBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FDA12 | `CAIStateGroup_WorkBase::CAIStateGroup_WorkBase(void)` | `CAIStateGroup_WorkBase<CAIStateGroupBase>::CAIStateGroup_WorkBase<CAIStateGroupBase>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x008FDA24 | `_Forward` | `CAIStateGroup_WorkBase<CAIStateGroupBase>::~CAIStateGroup_WorkBase<CAIStateGroupBase>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x008FECD0 | `void * CAIStateGroup_MinionReactToCriminal_ScalarDeletingDestructor(void *, int, unsign...` | `void * CAIStateGroup_MinionReactToCriminal::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FED2B | `void * CAIStateGroup_MinionGuardReactToCriminal_CompositeScalarDeletingDestructor(void ...` | `void * CAIStateGroup_MinionGuardReactToCriminal::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FED75 | `void * CAIStateGroup_MinionGuardReactToBribe_CompositeScalarDeletingDestructor(void *, ...` | `void * CAIStateGroup_MinionGuardReactToBribe::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FEEF7 | `void * CAIStateGroup_MinionKidAnnoy_CompositeScalarDeletingDestructor(void *, int, unsi...` | `void * CAIStateGroup_MinionKidAnnoy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FEFDD | `void * CAIStateGroup_MinionFaceHero_CompositeScalarDeletingDestructor(void *, int, unsi...` | `void * CAIStateGroup_MinionFaceHero::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF074 | `void * CAIStateGroup_MinionWatchFires_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_MinionWatchFires::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF3B2 | `void * CAIStateGroup_SitRoundCampfire_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_SitRoundCampfire::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF43C | `void * CAIStateGroup_MinionGuardReactToPlayerWithWeapon_CompositeScalarDeletingDestruct...` | `void * CAIStateGroup_MinionGuardReactToPlayerWithWeapon::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF514 | `void * CAIStateGroup_SeekEnemy_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * CAIStateGroup_SeekEnemy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF562 | `void * CAIStateGroup_SeekScriptTarget_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_SeekScriptTarget::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF5B0 | `void * CAIStateGroup_StealthSeekEnemy_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_StealthSeekEnemy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFA16 | `void * CAIStateGroup_VillageTaskTorch_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_VillageTaskTorch::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFA60 | `void * CAIStateGroup_VillageTaskPatrol_CompositeScalarDeletingDestructor(void *, int, u...` | `void * CAIStateGroup_VillageTaskPatrol::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFAAA | `void * CAIStateGroup_VillageTaskSecuritySweep_CompositeScalarDeletingDestructor(void *,...` | `void * CAIStateGroup_VillageTaskSecuritySweep::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFB3E | `void * CAIStateGroup_VillageTaskHorn_CompositeScalarDeletingDestructor(void *, int, uns...` | `void * CAIStateGroup_VillageTaskHorn::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFD5E | `void * CAIStateGroup_WorkInWarehouse_CompositeScalarDeletingDestructor(void *, int, uns...` | `void * CAIStateGroup_WorkInWarehouse::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFDA8 | `void * CAIStateGroup_WorkSawingWood_CompositeScalarDeletingDestructor(void *, int, unsi...` | `void * CAIStateGroup_WorkSawingWood::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFDF2 | `void * CAIStateGroup_WorkHammerAnvil_CompositeScalarDeletingDestructor(void *, int, uns...` | `void * CAIStateGroup_WorkHammerAnvil::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFF98 | `void * CAIStateGroup_SitForMeal_CompositeScalarDeletingDestructor(void *, int, unsigned...` | `void * CAIStateGroup_SitForMeal::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFFE2 | `void * CAIStateGroup_PrepareMeal_CompositeScalarDeletingDestructor(void *, int, unsigne...` | `void * CAIStateGroup_PrepareMeal::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009000EF | `bool CAIStateGroup_WanderAroundShops_AllowPriorityOverlap(void)` | `bool CAIStateGroup_WanderAroundShops::AllowPriorityOverlap(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009000F2 | `void * CAIStateGroup_WanderAroundShops_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_WanderAroundShops::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00918EE0 | `void * CAIStateGroup_Gaze_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_Gaze::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0091A570 | `void * CAIStateGroup_BuyFromSeller::ScalarDeletingDestructor(unsigned int)` | `void * CAIStateGroup_BuyFromSeller::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00932980 | `bool CAIStateGroup_MinionGuardReactToCriminal_IsStillValid(S *)` | `bool CAIStateGroup_MinionGuardReactToCriminal::IsStillValid(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00933300 | `void CAIStateGroup_MinionGuardReactToBribe_Methods::InitStateGroup(int, int)` | `void CAIStateGroup_MinionGuardReactToBribe::InitStateGroup(CWorld const &, CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009445B0 | `void CAIStateGroup_WorkSawingWood_Methods::InitStateGroup(int, int)` | `void CAIStateGroup_WorkSawingWood::InitStateGroup(CWorld const &, CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009445F0 | `void CAIStateGroup_WorkSawingWood_Methods::OnActivate(void)` | `void CAIStateGroup_WorkSawingWood::OnActivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00944690 | `void CAIStateGroup_WorkSawingWood_Methods::OnReplace(void)` | `void CAIStateGroup_WorkSawingWood::OnReplace(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00944CD0 | `void CAIStateGroup_WorkHammerAnvil_Methods::InitStateGroup(CWorld const &, CThingAICrea...` | `void CAIStateGroup_WorkHammerAnvil::InitStateGroup(CWorld const &, CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00944D10 | `void CAIStateGroup_WorkHammerAnvil_Methods::OnActivate(void)` | `void CAIStateGroup_WorkHammerAnvil::OnActivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x008FCF40 | `void CAIStateGroupBase::Terminate(void)` | 0x009445F0, 0x00944D10 |
| 0x008FD1B0 | `void CAIStateGroupBase::DestroyItem(CCharString const &)` | 0x00944690 |
| 0x008FD288 | `CAIStateGroupBase::~CAIStateGroupBase(void)` | 0x008FDA24 |
| 0x01289890 | `const CAIStateGroup_WorkBase<CAIStateGroupBase>::`vftable'` | 0x008FDA12 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x009000BC /O2 /Oy /W3 /Os -> /O2 /Oy /W3, 0x009000F2 /O2 /Oy /W3 /Os -> /O2 /Oy /W3, 0x0090010E /O2 /Oy /W3 /Os -> /O2 /Oy /W3.

**Not a plain rename.** 61 of the rows wrote their class as a small local model, so the class table in the object had fewer slots than in Fable.exe. Now each class has one file: the one of its `Alloc` function, on the shared header. The rows of the constructor and of the deleting destructor include it and have no code of their own. A call through a missing slot would read the bytes behind the table. The kit has 105 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01231C4C | `CIntelligentPointer<CThingPlayerCreature>` | 1 | 1 | 0 | 1 | 0 | 13 rows |
| 0x01237F14 | `CIntelligentPointer<const CThingPlayerCreature>` | 1 | 1 | 0 | 1 | 0 | 0x008FEFB9 0x008FEFDD 0x0090209E |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 26 rows |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 9 rows |
| 0x0123E7E0 | `CIntelligentPointer<CThingAICreature>` | 1 | 1 | 0 | 1 | 0 | 0x00900173 0x009001D6 0x00902582 |
| 0x01244344 | `CIntelligentPointer<CThingBuilding>` | 1 | 1 | 0 | 1 | 0 | 13 rows |
| 0x0125A858 | `CIntelligentPointer<CThingObject>` | 1 | 1 | 0 | 1 | 0 | 15 rows |
| 0x0127B4D8 | `CIntelligentPointer<CThingGameObject>` | 1 | 1 | 0 | 1 | 0 | 0x00918190 0x00918EE0 |
| 0x01288C60 | `CAIStateGroupBase` | 14 | 1, 2 | 1, 2 | 14 | 0 | 9 rows |
| 0x01289890 | `CAIStateGroup_WorkBase<CAIStateGroupBase>` | 14 | 1 | 0 | 14 | 0 | 0x008FDA12 0x008FDA24 0x009000BC 0x009000F2 0x0090010E 0x00902556 0x00919A40 0x0091A570 |
| 0x01289970 | `CAIStateGroup_StayNearSchool` | 14 | - | - | 14 | 0 | 0x008FDA24 |
| 0x0128B080 | `CIntelligentPointer<CThingDeadCreature>` | 1 | 1 | 0 | 1 | 0 | 0x008FF09A 0x008FF0BE 0x009020E0 |
| 0x0128B088 | `CIntelligentPointer<CVillageTaskTorch>` | 1 | 1 | 0 | 1 | 0 | 0x008FF9F2 0x008FFA16 0x009023B6 |
| 0x0128B090 | `CIntelligentPointer<CVillageTaskPatrol>` | 1 | 1 | 0 | 1 | 0 | 0x008FFA3C 0x008FFA60 0x009023CC |
| 0x0128B098 | `CIntelligentPointer<CVillageTaskSecuritySweep>` | 1 | 1 | 0 | 1 | 0 | 0x008FFA86 0x008FFAAA 0x009023E2 |
| 0x0128B0A8 | `CIntelligentPointer<CVillageTaskHorn>` | 1 | 1 | 0 | 1 | 0 | 0x008FFB1A 0x008FFB3E 0x0090240E |
| 0x0128B0B0 | `CIntelligentPointer<CVillageTaskCarryCrate>` | 1 | 1 | 0 | 1 | 0 | 0x008FFD3A 0x008FFD5E 0x009024AE |
| 0x0128B17C | `CAIStateGroup_MinionFindPersonalSpace` | 14 | 1, 2 | 1 | 14 | 0 | 0x008FEC21 0x008FEC45 0x00901F31 |
| 0x0128B1F4 | `CAIStateGroup_MinionReactToCriminal` | 14 | 1 | 1 | 14 | 0 | 0x008FEC9C 0x008FECD0 0x008FECEC 0x00901F6B |
| 0x0128B230 | `CAIStateGroup_MinionGuardReactToCriminal` | 14 | 1 | 1 | 14 | 0 | 0x008FED07 0x008FED2B 0x00901F81 |
| 0x0128B26C | `CAIStateGroup_MinionGuardReactToBribe` | 14 | 1 | 1 | 14 | 0 | 0x008FED51 0x008FED75 0x00901F97 |
| 0x0128B320 | `CAIStateGroup_MinionKidAnnoy` | 14 | 1 | 1 | 14 | 0 | 0x008FEED3 0x008FEEF7 0x00901FE7 |
| 0x0128B3D4 | `CAIStateGroup_MinionFaceHero` | 14 | 1 | 1 | 14 | 0 | 0x008FEFB9 0x008FEFDD 0x0090209E |
| 0x0128B410 | `CAIStateGroup_MinionPutOutFires` | 14 | 1 | 0, 1 | 14 | 0 | 0x008FF003 0x008FF027 0x009020B4 |
| 0x0128B44C | `CAIStateGroup_MinionWatchFires` | 14 | 1 | 1 | 14 | 0 | 0x008FF04D 0x008FF074 0x009020CA |
| 0x0128B488 | `CAIStateGroup_MinionReactToCorpse` | 14 | 1, 5 | 1, 4 | 14 | 0 | 0x008FF09A 0x008FF0BE 0x009020E0 |
| 0x0128B714 | `CAIStateGroup_SitRoundCampfire` | 14 | 1 | 1 | 14 | 0 | 0x008FF38B 0x008FF3B2 0x0090221D |
| 0x0128B750 | `CAIStateGroup_MinionGuardReactToPlayerWithWeapon` | 14 | 1 | 1 | 14 | 0 | 0x008FF418 0x008FF43C 0x00902294 |
| 0x0128B78C | `CAIStateGroup_BanditSitRoundCampfire` | 14 | 1 | 0, 1 | 14 | 0 | 0x008FF4A2 0x008FF4C6 0x009022AA |
| 0x0128B7C8 | `CAIStateGroup_SeekEnemy` | 14 | 1 | 1 | 14 | 0 | 0x008FF4EC 0x008FF514 0x009022C0 |
| 0x0128B804 | `CAIStateGroup_SeekScriptTarget` | 14 | 1 | 1 | 14 | 0 | 0x008FF53A 0x008FF562 0x009022D6 |
| 0x0128B840 | `CAIStateGroup_StealthSeekEnemy` | 14 | 1 | 1 | 14 | 0 | 0x008FF588 0x008FF5B0 0x009022EC |
| 0x0128BA28 | `CAIStateGroup_VillageTaskTorch` | 14 | 1 | 1 | 14 | 0 | 0x008FF9F2 0x008FFA16 0x009023B6 |
| 0x0128BA64 | `CAIStateGroup_VillageTaskPatrol` | 14 | 1 | 1 | 14 | 0 | 0x008FFA3C 0x008FFA60 0x009023CC |
| 0x0128BAA0 | `CAIStateGroup_VillageTaskSecuritySweep` | 14 | 1 | 1 | 14 | 0 | 0x008FFA86 0x008FFAAA 0x009023E2 |
| 0x0128BB18 | `CAIStateGroup_VillageTaskHorn` | 14 | 1 | 1 | 14 | 0 | 0x008FFB1A 0x008FFB3E 0x0090240E |
| 0x0128BB54 | `CAIStateGroup_KidWatchHopscotch` | 14 | 1, 5 | 1, 4 | 14 | 0 | 0x008FFBA4 0x008FFBC8 0x00902424 |
| 0x0128BBCC | `CAIStateGroup_KidReactToBlockage` | 14 | 1, 5 | 1, 4 | 14 | 0 | 0x008FFC78 0x008FFC9C 0x00902450 |
| 0x0128BC80 | `CAIStateGroup_WorkInWarehouse` | 14 | 1 | 1 | 14 | 0 | 0x008FFD3A 0x008FFD5E 0x009024AE |
| 0x0128BCBC | `CAIStateGroup_WorkSawingWood` | 14 | 1 | 1 | 14 | 0 | 0x008FFD84 0x008FFDA8 0x009024C4 |
| 0x0128BCF8 | `CAIStateGroup_WorkHammerAnvil` | 14 | 1 | 1 | 14 | 0 | 0x008FFDCE 0x008FFDF2 0x009024DA |
| 0x0128BD34 | `CAIStateGroup_SitForMeal` | 16 | 1 | 1 | 16 | 0 | 0x008FFF74 0x008FFF98 0x009024F0 |
| 0x0128BD7C | `CAIStateGroup_PrepareMeal` | 15 | 1 | 1 | 15 | 0 | 0x008FFFBE 0x008FFFE2 0x00902506 |
| 0x0128BE4C | `CAIStateGroup_WanderAroundShops` | 14 | 1 | 0 | 14 | 0 | 0x008FDA12 0x009000BC 0x009000F2 0x0090010E 0x00902556 |
| 0x0128BEC4 | `CAIStateGroup_GoToPub` | 14 | 1 | 0 | 14 | 0 | 0x00900173 0x009001D6 0x00902582 |
| 0x0128F9BC | `CAIStateGroup_FlyingThingBase` | 14 | 2 | 1 | 14 | 0 | 0x009126C0 0x00913490 |
| 0x0128FDEC | `CAIStateGroup_Gaze` | 16 | 2 | 2 | 16 | 0 | 0x00918190 0x00918EE0 |
| 0x0128FF0C | `CAIStateGroup_BuyFromSeller` | 14 | 1 | 0 | 14 | 0 | 0x00919A40 0x0091A570 |

**Renamed homes.** 34 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008FD29B | `?CAIStateGroupBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroupBase@@UAEPAXI@Z` |
| 0x008FDA12 | `??0CAIStateGroup_WorkBase@@QAE@XZ` | `??0?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@@@QAE@XZ` |
| 0x008FDA24 | `_Forward` | `??1?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@@@UAE@XZ` |
| 0x008FECD0 | `?CAIStateGroup_MinionReactToCriminal_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionReactToCriminal@@UAEPAXI@Z` |
| 0x008FED2B | `?CAIStateGroup_MinionGuardReactToCriminal_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionGuardReactToCriminal@@UAEPAXI@Z` |
| 0x008FED75 | `?CAIStateGroup_MinionGuardReactToBribe_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionGuardReactToBribe@@UAEPAXI@Z` |
| 0x008FEEF7 | `?CAIStateGroup_MinionKidAnnoy_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionKidAnnoy@@UAEPAXI@Z` |
| 0x008FEFDD | `?CAIStateGroup_MinionFaceHero_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionFaceHero@@UAEPAXI@Z` |
| 0x008FF074 | `?CAIStateGroup_MinionWatchFires_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionWatchFires@@UAEPAXI@Z` |
| 0x008FF3B2 | `?CAIStateGroup_SitRoundCampfire_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SitRoundCampfire@@UAEPAXI@Z` |
| 0x008FF43C | `?CAIStateGroup_MinionGuardReactToPlayerWithWeapon_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAEPAXI@Z` |
| 0x008FF514 | `?CAIStateGroup_SeekEnemy_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SeekEnemy@@UAEPAXI@Z` |
| 0x008FF562 | `?CAIStateGroup_SeekScriptTarget_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SeekScriptTarget@@UAEPAXI@Z` |
| 0x008FF5B0 | `?CAIStateGroup_StealthSeekEnemy_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_StealthSeekEnemy@@UAEPAXI@Z` |
| 0x008FFA16 | `?CAIStateGroup_VillageTaskTorch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VillageTaskTorch@@UAEPAXI@Z` |
| 0x008FFA60 | `?CAIStateGroup_VillageTaskPatrol_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VillageTaskPatrol@@UAEPAXI@Z` |
| 0x008FFAAA | `?CAIStateGroup_VillageTaskSecuritySweep_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VillageTaskSecuritySweep@@UAEPAXI@Z` |
| 0x008FFB3E | `?CAIStateGroup_VillageTaskHorn_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VillageTaskHorn@@UAEPAXI@Z` |
| 0x008FFD5E | `?CAIStateGroup_WorkInWarehouse_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WorkInWarehouse@@UAEPAXI@Z` |
| 0x008FFDA8 | `?CAIStateGroup_WorkSawingWood_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WorkSawingWood@@UAEPAXI@Z` |
| 0x008FFDF2 | `?CAIStateGroup_WorkHammerAnvil_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WorkHammerAnvil@@UAEPAXI@Z` |
| 0x008FFF98 | `?CAIStateGroup_SitForMeal_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SitForMeal@@UAEPAXI@Z` |
| 0x008FFFE2 | `?CAIStateGroup_PrepareMeal_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_PrepareMeal@@UAEPAXI@Z` |
| 0x009000EF | `?CAIStateGroup_WanderAroundShops_AllowPriorityOverlap@@YI_NXZ` | `?AllowPriorityOverlap@CAIStateGroup_WanderAroundShops@@UAE_NXZ` |
| 0x009000F2 | `?CAIStateGroup_WanderAroundShops_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WanderAroundShops@@UAEPAXI@Z` |
| 0x00918EE0 | `?CAIStateGroup_Gaze_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_Gaze@@UAEPAXI@Z` |
| 0x0091A570 | `?ScalarDeletingDestructor@CAIStateGroup_BuyFromSeller@@QAEPAXI@Z` | `??_GCAIStateGroup_BuyFromSeller@@UAEPAXI@Z` |
| 0x00932980 | `?CAIStateGroup_MinionGuardReactToCriminal_IsStillValid@@YI_NPAUS@@@Z` | `?IsStillValid@CAIStateGroup_MinionGuardReactToCriminal@@UBE_NXZ` |
| 0x00933300 | `?InitStateGroup@CAIStateGroup_MinionGuardReactToBribe_Methods@@QAEXHH@Z` | `?InitStateGroup@CAIStateGroup_MinionGuardReactToBribe@@UAEXABVCWorld@@AAVCThingAICreature@@@Z` |
| 0x009445B0 | `?InitStateGroup@CAIStateGroup_WorkSawingWood_Methods@@QAEXHH@Z` | `?InitStateGroup@CAIStateGroup_WorkSawingWood@@MAEXABVCWorld@@AAVCThingAICreature@@@Z` |
| 0x009445F0 | `?OnActivate@CAIStateGroup_WorkSawingWood_Methods@@QAEXXZ` | `?OnActivate@CAIStateGroup_WorkSawingWood@@MAEXXZ` |
| 0x00944690 | `?OnReplace@CAIStateGroup_WorkSawingWood_Methods@@QAEXXZ` | `?OnReplace@CAIStateGroup_WorkSawingWood@@MAEXXZ` |
| 0x00944CD0 | `?InitStateGroup@CAIStateGroup_WorkHammerAnvil_Methods@@QAEXABVCWorld@@AAVCThingAICreature@@@Z` | `?InitStateGroup@CAIStateGroup_WorkHammerAnvil@@MAEXABVCWorld@@AAVCThingAICreature@@@Z` |
| 0x00944D10 | `?OnActivate@CAIStateGroup_WorkHammerAnvil_Methods@@QAEXXZ` | `?OnActivate@CAIStateGroup_WorkHammerAnvil@@MAEXXZ` |

**Deleting destructors.** 27 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008FEC45 0x008FECD0 0x008FED2B 0x008FED75 0x008FEEF7 0x008FEFDD 0x008FF027 0x008FF074 0x008FF0BE 0x008FF3B2 0x008FF43C 0x008FF4C6 0x008FF514 0x008FF562 0x008FF5B0 0x008FFA16 0x008FFA60 0x008FFAAA 0x008FFB3E 0x008FFBC8 0x008FFC9C 0x008FFDA8 0x008FFDF2 0x008FFF98 0x008FFFE2 0x009000F2 0x009001D6. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008FD29B | CAIStateGroupBase | none |
| 0x008FDA12 | CAIStateGroupBase CAIStateGroup_WorkBase | none |
| 0x008FEC21 | CAIStateGroup_MinionFindPersonalSpace | none |
| 0x008FEC9C | CAIStateGroupBase CAIStateGroup_MinionReactToCriminal | none |
| 0x008FED07 | CAIStateGroup_MinionGuardReactToCriminal | none |
| 0x008FED2B | CAIStateGroupBase | none |
| 0x008FED51 | CAIStateGroup_MinionGuardReactToBribe | none |
| 0x008FED75 | CAIStateGroupBase | none |
| 0x008FEED3 | CAIStateGroup_MinionKidAnnoy | none |
| 0x008FEEF7 | CAIStateGroupBase | none |
| 0x008FEFB9 | CAIStateGroup_MinionFaceHero | none |
| 0x008FEFDD | CAIStateGroupBase | none |
| 0x008FF003 | CAIStateGroup_MinionPutOutFires | none |
| 0x008FF04D | CAIStateGroup_MinionWatchFires | none |
| 0x008FF074 | CAIStateGroupBase | none |
| 0x008FF09A | CAIStateGroup_MinionReactToCorpse | none |
| 0x008FF38B | CAIStateGroup_SitRoundCampfire | none |
| 0x008FF3B2 | CAIStateGroupBase | none |
| 0x008FF418 | CAIStateGroup_MinionGuardReactToPlayerWithWeapon | none |
| 0x008FF43C | CAIStateGroupBase | none |
| 0x008FF4A2 | CAIStateGroup_BanditSitRoundCampfire | none |
| 0x008FF4EC | CAIStateGroup_SeekEnemy | none |
| 0x008FF514 | CAIStateGroupBase | none |
| 0x008FF53A | CAIStateGroup_SeekScriptTarget | none |
| 0x008FF562 | CAIStateGroupBase | none |
| 0x008FF588 | CAIStateGroup_StealthSeekEnemy | none |
| 0x008FF5B0 | CAIStateGroupBase | none |
| 0x008FF9F2 | CAIStateGroup_VillageTaskTorch | none |
| 0x008FFA16 | CAIStateGroupBase | none |
| 0x008FFA3C | CAIStateGroup_VillageTaskPatrol | none |
| 0x008FFA60 | CAIStateGroupBase | none |
| 0x008FFA86 | CAIStateGroup_VillageTaskSecuritySweep | none |
| 0x008FFAAA | CAIStateGroupBase | none |
| 0x008FFB1A | CAIStateGroup_VillageTaskHorn | none |
| 0x008FFB3E | CAIStateGroupBase | none |
| 0x008FFBA4 | CAIStateGroup_KidWatchHopscotch | none |
| 0x008FFC78 | CAIStateGroup_KidReactToBlockage | none |
| 0x008FFD3A | CAIStateGroup_MoveGoodsBase CAIStateGroup_WorkBase CAIStateGroup_WorkInWarehouse | none |
| 0x008FFD5E | CAIStateGroupBase | none |
| 0x008FFD84 | CAIStateGroup_WorkSawingWood | none |
| 0x008FFDA8 | CAIStateGroupBase | none |
| 0x008FFDCE | CAIStateGroup_WorkHammerAnvil | none |
| 0x008FFDF2 | CAIStateGroupBase | none |
| 0x008FFF74 | CAIStateGroup_SitForMeal CAIStateGroup_UsesSeat | none |
| 0x008FFFBE | CAIStateGroup_PrepareMeal | none |
| 0x008FFFE2 | CAIStateGroupBase | none |
| 0x009000BC | CAIStateGroupBase CAIStateGroup_JackOfBladesBase CAIStateGroup_WanderAroundShops CAIStateGroup_WorkBase CBaseIntelligentPointer CCharString CIntelligentPointer | none |
| 0x00900173 | CAIStateGroupBase CAIStateGroup_GoToPub CRightHandedSet | none |
| 0x00902294 | CAIStateGroup_MinionGuardReactToPlayerWithWeapon | none |
| 0x009126C0 | CAIStateGroupBase CAIStateGroup_FlyingThingBase CCharString | none |
| 0x00918190 | CAIStateGroupBase CAIStateGroup_Gaze CCharString CDefinitionManager CGameDefinitionManager | none |
| 0x00918EE0 | CCharString | none |
| 0x00919A40 | CAIStateGroupBase CAIStateGroup_BuyFromSeller CCharString | none |
| 0x0091A570 | CAIStateGroup_BuyFromSeller | none |
| 0x00932980 | S | none |
| 0x00933300 | CAIStateGroup_MinionGuardReactToBribe_Methods | none |
| 0x009445B0 | CAIStateGroup_WorkSawingWood_Methods | none |
| 0x009445F0 | CAIBrain CAIStateGroup_WorkSawingWood_Methods CTCUserActionPointBase | none |
| 0x00944690 | CAIBrain CAIStateGroup_WorkSawingWood_Methods CTCUserActionPointBase | none |
| 0x00944CD0 | CAIStateGroup_WorkHammerAnvil_Methods | none |
| 0x00944D10 | CAIBrain CAIStateGroup_WorkHammerAnvil_Methods CTCUserActionPointBase | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroupBase.h | FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR | leaves the declaration of the constructor 0x008FD255 out; both PDBs mark it as compiler-generated | 0x008FD255 0x009126C0 0x00918190 0x00919A40 |
| engine/CAIStateGroup_BanditSitRoundCampfire.h | FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009022AA |
| engine/CAIStateGroup_BanditSitRoundCampfire.h | FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_OVERRIDES | the own virtual functions `OnReplace` (slot 10, 0x0093AFC0), `IsRunnable` (slot 11, 0x0093AE80); declarations only | 0x009022AA |
| engine/CAIStateGroup_BuyFromSeller.h | FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS | the overrides Cleanup 0x00919A00 and IsRunnable 0x0091A390, public in both PDBs | 0x00919A40 |
| engine/CAIStateGroup_Gaze.h | FABLE_RETAIL_CAISTATEGROUP_GAZE_CTOR_DECL | the declaration of the constructor 0x00918190, written and public in both PDBs | 0x00918190 |
| engine/CAIStateGroup_GoToPub.h | FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902582 |
| engine/CAIStateGroup_GoToPub.h | FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_OVERRIDES | the own virtual functions `InitCreaturePosition` (slot 3, 0x00948060), `OnReplace` (slot 10, 0x009498B0), `InitStateGroup` (slot 13, 0x00947DB0); declarations only | 0x00902582 |
| engine/CAIStateGroup_KidReactToBlockage.h | FABLE_RETAIL_CAISTATEGROUP_KIDREACTTOBLOCKAGE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902450 |
| engine/CAIStateGroup_KidWatchHopscotch.h | FABLE_RETAIL_CAISTATEGROUP_KIDWATCHHOPSCOTCH_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902424 |
| engine/CAIStateGroup_MinionFaceHero.h | FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x0090209E |
| engine/CAIStateGroup_MinionFaceHero.h | FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_OVERRIDES | the own virtual functions `Cleanup` (slot 9, 0x00935530); declarations only | 0x0090209E |
| engine/CAIStateGroup_MinionFindPersonalSpace.h | FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00901F31 |
| engine/CAIStateGroup_MinionFindPersonalSpace.h | FABLE_RETAIL_CAISTATEGROUP_MINIONFINDPERSONALSPACE_OVERRIDES | the own virtual functions `IsRunnable` (slot 11, 0x0092E950); declarations only | 0x00901F31 |
| engine/CAIStateGroup_MinionGuardReactToBribe.h | FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOBRIBE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00901F97 |
| engine/CAIStateGroup_MinionGuardReactToCriminal.h | FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PHero` its own type `CIntelligentPointer<...>`; same offset and size | 0x00901F81 0x00932980 |
| engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h | FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902294 |
| engine/CAIStateGroup_MinionKidAnnoy.h | FABLE_RETAIL_CAISTATEGROUP_MINIONKIDANNOY_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PTarget` its own type `CIntelligentPointer<...>`; same offset and size | 0x00901FE7 |
| engine/CAIStateGroup_MinionPutOutFires.h | FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009020B4 |
| engine/CAIStateGroup_MinionPutOutFires.h | FABLE_RETAIL_CAISTATEGROUP_MINIONPUTOUTFIRES_OVERRIDES | the own virtual functions `Cleanup` (slot 9, 0x00935A80); declarations only | 0x009020B4 |
| engine/CAIStateGroup_MinionReactToCorpse.h | FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCORPSE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009020E0 |
| engine/CAIStateGroup_MinionReactToCriminal.h | FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00901F6B |
| engine/CAIStateGroup_MinionReactToCriminal.h | FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL_OVERRIDES | the own virtual functions `OnActivate` (slot 2, 0x00930DC0), `OnReplace` (slot 10, 0x00930E20), `IsRunnable` (slot 11, 0x00931010); declarations only | 0x00901F6B |
| engine/CAIStateGroup_MinionWatchFires.h | FABLE_RETAIL_CAISTATEGROUP_MINIONWATCHFIRES_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PBuildingOnFire` its own type `CIntelligentPointer<...>`; same offset and size | 0x009020CA |
| engine/CAIStateGroup_PrepareMeal.h | FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902506 |
| engine/CAIStateGroup_PrepareMeal.h | FABLE_RETAIL_CAISTATEGROUP_PREPAREMEAL_OVERRIDES | the own virtual functions `InitCreaturePosition` (slot 3, 0x009460C0), `Cleanup` (slot 9, 0x00946100), `IsRunnable` (slot 11, 0x00946400), `IsStillRunnable` (slot 14, 0x00946330); declarations only | 0x00902506 |
| engine/CAIStateGroup_SeekEnemy.h | FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PEnemy` its own type `CIntelligentPointer<...>`; same offset and size | 0x009022C0 |
| engine/CAIStateGroup_SeekScriptTarget.h | FABLE_RETAIL_CAISTATEGROUP_SEEKSCRIPTTARGET_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009022D6 |
| engine/CAIStateGroup_SeekScriptTarget.h | FABLE_RETAIL_CAISTATEGROUP_SEEKSCRIPTTARGET_OVERRIDES | the own virtual functions `Cleanup` (slot 9, 0x0093C230), `IsRunnable` (slot 11, 0x0093BEF0), `InitStateGroup` (slot 13, 0x0093BEA0); declarations only | 0x009022D6 |
| engine/CAIStateGroup_SitForMeal.h | FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009024F0 |
| engine/CAIStateGroup_SitForMeal.h | FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_OVERRIDES | the own virtual functions `InitCreaturePosition` (slot 3, 0x00945CB0), `Cleanup` (slot 9, 0x00945620), `IsRunnable` (slot 11, 0x00945B90), `InitStateGroup` (slot 13, 0x009454B0), `IsStateGroupStillValid` (slot 14, 0x00945610); declarations only | 0x009024F0 |
| engine/CAIStateGroup_SitRoundCampfire.h | FABLE_RETAIL_CAISTATEGROUP_SITROUNDCAMPFIRE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PCampfire` its own type `CIntelligentPointer<...>`; same offset and size | 0x0090221D |
| engine/CAIStateGroup_StealthSeekEnemy.h | FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PEnemy` its own type `CIntelligentPointer<...>`; same offset and size | 0x009022EC |
| engine/CAIStateGroup_VillageTaskHorn.h | FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKHORN_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x0090240E |
| engine/CAIStateGroup_VillageTaskPatrol.h | FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPATROL_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009023CC |
| engine/CAIStateGroup_VillageTaskSecuritySweep.h | FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009023E2 |
| engine/CAIStateGroup_VillageTaskSecuritySweep.h | FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKSECURITYSWEEP_OVERRIDES | the own virtual functions `Initialise` (slot 1, 0x0093FC70), `IsStillValid` (slot 5, 0x0093FAD0), `Cleanup` (slot 9, 0x0093FB30), `IsRunnable` (slot 11, 0x0093FBC0); declarations only | 0x009023E2 |
| engine/CAIStateGroup_VillageTaskTorch.h | FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKTORCH_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009023B6 |
| engine/CAIStateGroup_WanderAroundShops.h | FABLE_RETAIL_CAISTATEGROUP_WANDERAROUNDSHOPS_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902556 |
| engine/CAIStateGroup_WorkBase.h | FABLE_RETAIL_CAISTATEGROUP_WORKBASE_CTOR_DECL | the declaration of the template constructor 0x008FDA12, for the one row that writes it out (scaffolding) | 0x00919A40 |
| engine/CAIStateGroup_WorkHammerAnvil.h | FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_ACTIONPOINTRHSET | `ActionPointRHSet` in its PDB type `CRightHandedSet`; same offset | 0x00944D10 |
| engine/CAIStateGroup_WorkHammerAnvil.h | FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009024DA |
| engine/CAIStateGroup_WorkHammerAnvil.h | FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_OVERRIDES | the own virtual functions `OnActivate` (slot 2, 0x00944D10), `OnReplace` (slot 10, 0x00944DB0), `IsRunnable` (slot 11, 0x00944E80), `InitStateGroup` (slot 13, 0x00944CD0); declarations only | 0x009024DA 0x00944CD0 0x00944D10 |
| engine/CAIStateGroup_WorkInWarehouse.h | FABLE_RETAIL_CAISTATEGROUP_WORKINWAREHOUSE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009024AE |
| engine/CAIStateGroup_WorkSawingWood.h | FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_ACTIONPOINTRHSET | `ActionPointRHSet` in its PDB type `CRightHandedSet`; same offset | 0x009445F0 0x00944690 |
| engine/CAIStateGroup_WorkSawingWood.h | FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009024C4 |
| engine/CAIStateGroup_WorkSawingWood.h | FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_OVERRIDES | the own virtual functions `OnActivate` (slot 2, 0x009445F0), `OnReplace` (slot 10, 0x00944690), `IsRunnable` (slot 11, 0x00944730), `InitStateGroup` (slot 13, 0x009445B0); declarations only | 0x009024C4 0x009445B0 0x009445F0 0x00944690 |

**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor's own row is a thin row of it. All 28 constructors of this kit fulfil it. No `Alloc` here expands the constructor, each one jumps to it: the proof is the two flags alone. They were read from the class records (type streams) of both PDBs.

| Constructor | Class | Ego_r.pdb | FableWin.pdb | `Alloc` row, jumps to the constructor | Class table | Slot 0 |
|---|---|---|---|---|---|---|
| 0x008FEC21 | `CAIStateGroup_MinionFindPersonalSpace` | compiler-generated | compiler-generated | 0x00901F31 | 0x0128B17C | 0x008FEC45 |
| 0x008FEC9C | `CAIStateGroup_MinionReactToCriminal` | compiler-generated | compiler-generated | 0x00901F6B | 0x0128B1F4 | 0x008FECD0 |
| 0x008FED07 | `CAIStateGroup_MinionGuardReactToCriminal` | compiler-generated | compiler-generated | 0x00901F81 | 0x0128B230 | 0x008FED2B |
| 0x008FED51 | `CAIStateGroup_MinionGuardReactToBribe` | compiler-generated | compiler-generated | 0x00901F97 | 0x0128B26C | 0x008FED75 |
| 0x008FEED3 | `CAIStateGroup_MinionKidAnnoy` | compiler-generated | compiler-generated | 0x00901FE7 | 0x0128B320 | 0x008FEEF7 |
| 0x008FEFB9 | `CAIStateGroup_MinionFaceHero` | compiler-generated | compiler-generated | 0x0090209E | 0x0128B3D4 | 0x008FEFDD |
| 0x008FF003 | `CAIStateGroup_MinionPutOutFires` | compiler-generated | compiler-generated | 0x009020B4 | 0x0128B410 | 0x008FF027 |
| 0x008FF04D | `CAIStateGroup_MinionWatchFires` | compiler-generated | compiler-generated | 0x009020CA | 0x0128B44C | 0x008FF074 |
| 0x008FF09A | `CAIStateGroup_MinionReactToCorpse` | compiler-generated | compiler-generated | 0x009020E0 | 0x0128B488 | 0x008FF0BE |
| 0x008FF38B | `CAIStateGroup_SitRoundCampfire` | compiler-generated | compiler-generated | 0x0090221D | 0x0128B714 | 0x008FF3B2 |
| 0x008FF418 | `CAIStateGroup_MinionGuardReactToPlayerWithWeapon` | compiler-generated | compiler-generated | 0x00902294 | 0x0128B750 | 0x008FF43C |
| 0x008FF4A2 | `CAIStateGroup_BanditSitRoundCampfire` | compiler-generated | compiler-generated | 0x009022AA | 0x0128B78C | 0x008FF4C6 |
| 0x008FF4EC | `CAIStateGroup_SeekEnemy` | compiler-generated | compiler-generated | 0x009022C0 | 0x0128B7C8 | 0x008FF514 |
| 0x008FF53A | `CAIStateGroup_SeekScriptTarget` | compiler-generated | compiler-generated | 0x009022D6 | 0x0128B804 | 0x008FF562 |
| 0x008FF588 | `CAIStateGroup_StealthSeekEnemy` | compiler-generated | compiler-generated | 0x009022EC | 0x0128B840 | 0x008FF5B0 |
| 0x008FF9F2 | `CAIStateGroup_VillageTaskTorch` | compiler-generated | compiler-generated | 0x009023B6 | 0x0128BA28 | 0x008FFA16 |
| 0x008FFA3C | `CAIStateGroup_VillageTaskPatrol` | compiler-generated | compiler-generated | 0x009023CC | 0x0128BA64 | 0x008FFA60 |
| 0x008FFA86 | `CAIStateGroup_VillageTaskSecuritySweep` | compiler-generated | compiler-generated | 0x009023E2 | 0x0128BAA0 | 0x008FFAAA |
| 0x008FFB1A | `CAIStateGroup_VillageTaskHorn` | compiler-generated | compiler-generated | 0x0090240E | 0x0128BB18 | 0x008FFB3E |
| 0x008FFBA4 | `CAIStateGroup_KidWatchHopscotch` | compiler-generated | compiler-generated | 0x00902424 | 0x0128BB54 | 0x008FFBC8 |
| 0x008FFC78 | `CAIStateGroup_KidReactToBlockage` | compiler-generated | compiler-generated | 0x00902450 | 0x0128BBCC | 0x008FFC9C |
| 0x008FFD84 | `CAIStateGroup_WorkSawingWood` | compiler-generated | compiler-generated | 0x009024C4 | 0x0128BCBC | 0x008FFDA8 |
| 0x008FFDCE | `CAIStateGroup_WorkHammerAnvil` | compiler-generated | compiler-generated | 0x009024DA | 0x0128BCF8 | 0x008FFDF2 |
| 0x008FFF74 | `CAIStateGroup_SitForMeal` | compiler-generated | compiler-generated | 0x009024F0 | 0x0128BD34 | 0x008FFF98 |
| 0x008FFFBE | `CAIStateGroup_PrepareMeal` | compiler-generated | compiler-generated | 0x00902506 | 0x0128BD7C | 0x008FFFE2 |
| 0x009000BC | `CAIStateGroup_WanderAroundShops` | compiler-generated | compiler-generated | 0x00902556 | 0x0128BE4C | 0x009000F2 |
| 0x00900173 | `CAIStateGroup_GoToPub` | compiler-generated | compiler-generated | 0x00902582 | 0x0128BEC4 | 0x009001D6 |
| 0x008FFD3A | `CAIStateGroup_WorkInWarehouse` | compiler-generated | compiler-generated | 0x009024AE | 0x0128BC80 | 0x008FFD5E |

**28 class headers get one switch each, off by default.** The headers declare the constructor; the switch takes the declaration away for the `Alloc` row and the rows that include it. No header line outside a switch changes. 6 members that the headers hold as raw bytes get their PDB type behind the same switch, because the implicit constructor has to construct them: `CAIStateGroup_MinionGuardReactToCriminal::PHero`, `CAIStateGroup_MinionKidAnnoy::PTarget`, `CAIStateGroup_MinionWatchFires::PBuildingOnFire`, `CAIStateGroup_SitRoundCampfire::PCampfire`, `CAIStateGroup_SeekEnemy::PEnemy`, `CAIStateGroup_StealthSeekEnemy::PEnemy`.

**21 deleting destructors get their names.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function; where no PDB lists it, the class name comes from the RTTI of the table.

**The own virtual functions of the classes.** 12 headers left some of them out, so the table held the base class's function in these slots. They are declared now behind a switch, with the names and the access of the PDBs, which are the names of their homes. 8 homes had a stand-in name and get theirs: 0x009000EF 0x00932980 0x00933300 0x009445B0 0x009445F0 0x00944690 0x00944CD0 0x00944D10. They stand on the shared headers now, in place of a stand-in function or class; nothing calls them but the class tables.

**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>`, `<const CThing>`, `<CThingBuilding>`, `<CThingPlayerCreature>` and `<const CThingPlayerCreature>` are speed-mode code; the `Alloc` files are size-mode code. 15 files name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in their objects equals the home. The `Alloc` functions themselves are unchanged, byte for byte.

**Section alignment.** 30 rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. None of the addresses is a multiple of 16.

**The base class writes its whole table.** The constructor of `CAIStateGroupBase` (0x008FD255) wrote the class table 0x01288C60 with one slot in place of 14, and the deleting destructor in it differed from Fable.exe's. The row uses the member list of engine/CAIStateGroupBase.h now and is size-mode code like the functions around it. Its object holds the three functions that stand together in Fable.exe: the constructor, the implicit destructor 0x008FD288 and the deleting destructor 0x008FD29B. The last two are thin rows of it. 0x008FD288 was a thin row of 0x008FE862 (ApprenticeHero) before; 0x008FD29B had a made-up name. Both PDBs mark the constructor (attribute 0x103) and the destructor (0x107) as compiler-generated. The class therefore declares neither in this file: the new switch `FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR` of engine/CAIStateGroupBase.h leaves the declaration of the constructor out, and the written empty body is gone. The switch is off by default; 1,659 landed rows reach the headers of this kit and the text of none outside the kit changes. Fable.exe has 214 direct calls and jumps to the constructor and 175 to the destructor; the names and the selection (pick-any) of both stay as they are.

**Tables that leave a row (`VT_GONE.tsv`).** Six deleting destructors (0x008FEC45 0x008FF027 0x008FF0BE 0x008FF4C6 0x008FFBC8 0x008FFC9C) had local models of the base classes and so wrote their tables, too short or with a wrong slot. The `Alloc` files call the base constructor instead. The tables are written whole by these rows: `CAIStateGroupBase` by 0x008FD255, `CBaseClass` by 0x0099A2E0, `CBaseIntelligentPointer` by 0x00A01C50.

**`CAIStateGroup_WorkBase<CAIStateGroupBase>`.** The object of 0x00902556 (WanderAroundShops) writes the class table 0x01289890 of this base template, and its slot 0 is 0x008FDA2E, which C_AISTATE_7 names. 0x008FDA12 (constructor) is a thin row of 0x00902556 now and has the name of FableWin.pdb; it was bound to a class `CAIStateGroup_WorkBase` that is no template. It is a member of a class template, pick-any by the compiler's rule. Fable.exe has no direct call of it.

**Three compiler flags (`CATALOG_EDITS.tsv`).** 0x009000BC, 0x009000F2 and 0x0090010E had `/Os` as their own flag. 0x009000BC and 0x009000F2 now include the file of `Alloc` 0x00902556, and 0x0090010E includes that of 0x009000F2. The `Alloc` file switches to size mode itself, so the flag goes and all four rows compile alike.

**Four constructors that also write the base's class table (0x009126C0, 0x00913490, 0x00918190, 0x00919A40).** The kit gives the deleting destructor 0x008FD29B its real name, `??_GCAIStateGroupBase@@UAEPAXI@Z`, and four landed objects held a copy of that function which differed from it: 30, 30, 40 and 30 bytes, built for speed. Slot 0 of the class table 0x01288C60 in those objects refers to the copy, so the four rows are in the kit. Fable.exe has the function once, 28 bytes, built for size (`pop ecx` after the delete call). The class definitions stand under `#pragma optimize("s", on)` now, and the option goes back to the catalog's before the constructor, which is speed code in Fable.exe. All four objects are on the shared headers, every class table in them has all its slots, and every function of the base classes in them equals its home.
  - 0x009126C0 uses engine/CAIStateGroupBase.h and engine/CAIStateGroup_FlyingThingBase.h; its class table 0x0128F9BC comes out with all 14 slots. The compiler makes the base's destructor itself there, as in Fable.exe, and would write it into the deleting destructor. An unused class over the base, the same as in the file of 0x008FD255 and marked as scaffolding, makes it write the call that Fable.exe has.
  - 0x00913490 is a thin row of 0x009126C0 and is not edited.
  - 0x00918190 (`CAIStateGroup_Gaze`) and 0x00919A40 (`CAIStateGroup_BuyFromSeller`): the next two paragraphs.

**0x00918190, `CAIStateGroup_Gaze`.** The local class copies give way to engine/CAIStateGroup_Gaze.h. Its new switch `FABLE_RETAIL_CAISTATEGROUP_GAZE_CTOR_DECL` declares the constructor, which is written and public in both PDBs. The tables 0x01288C60 (14 slots) and 0x0128FDEC (16 slots) are whole. The copy of the class's deleting destructor in the object had 40 bytes with a call of ~CAIStateGroupBase, and its own class table uses it; Fable.exe has 48 bytes at 0x00918EE0 with that destructor expanded. The object has the 48 bytes now, and 0x00918EE0 is a thin row of it under its PDB name. An unused call of the destructor in the file, marked as scaffolding, makes the compiler expand it. The call brings in a pick-any copy of ~CAIStateGroup_Gaze, equal to its home 0x00918150 (27 bytes); the calling function and the helper class are local to the file.

**0x00919A40, `CAIStateGroup_BuyFromSeller`.** The row uses engine/CAIStateGroup_BuyFromSeller.h with the template `CAIStateGroup_WorkBase<CAIStateGroupBase>` between the class and the base, as the PDBs have it. The form is account A's (agents/A/for_c/BUYFROMSELLER; A's entry of 2026-12-27 04:01 UTC in COORDINATION_LOG.md). The kit needs no record in VT_ACCEPT.tsv: every class table in the objects of 0x00918190 and 0x00919A40 is whole. Every function in the object equals Fable.exe, bytes and call targets:

| Function | Address | Bytes |
|---|---|---|
| constructor of BuyFromSeller | 0x00919A40 | 39 |
| its deleting destructor, calls 0x008FDA24 | 0x0091A570 | 30 |
| constructor of the template, stores 0x01289890 | 0x008FDA12 | 18 |
| destructor of the template, a jump to 0x008FD288 | 0x008FDA24 | 5 |
| deleting destructor of the template, calls 0x008FD288 | 0x008FDA2E | 28 |
| constructor of the base | 0x008FD255 | 26 |
| destructor of the base | 0x008FD288 | 19 |
| deleting destructor of the base | 0x008FD29B | 28 |

The three class tables 0x01288C60, 0x01289890 and 0x0128FF0C have 14 slots each. Two lines are scaffolding and say so in the file:
  - The template's constructor is written out for `CAIStateGroupBase`, though the PDBs mark it as compiler-generated. The compiler's own one takes the speed option of the constructor that uses it and comes out with 26 to 32 bytes; the written one keeps the size option of its place. The switch `FABLE_RETAIL_CAISTATEGROUP_WORKBASE_CTOR_DECL` of engine/CAIStateGroup_WorkBase.h declares it for this row only.
  - `#pragma inline_depth(1)` stands before the row's constructor. With it 0x0091A570 calls 0x008FDA24, as in Fable.exe; without it it calls 0x008FD288. The constructor does not change.

The switch `FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS` adds the two other overrides, `Cleanup` (0x00919A00) and `IsRunnable` (0x0091A390), public in both PDBs. Two things of A's trial are left out: the base's destructor declared without a body, and the base's constructor written with an empty body. The compiler's own ones come out equal, and both PDBs mark the two as compiler-generated.

**Two rows that join with their names.** 0x0091A570 is a thin row of 0x00919A40 now; it had a stand-in class. 0x008FDA24 is ~CAIStateGroup_WorkBase<CAIStateGroupBase>, a jump to ~CAIStateGroupBase, and a thin row of CAIStateGroup_StayNearSchool::Alloc 0x008FFE18; it was called `_Forward`. FableWin.pdb and Ego_d.pdb have the destructor of the template under this name; Ego_r.pdb has it not.

**0x008FD288 is in two kits.** This kit makes `~CAIStateGroupBase` a thin row of 0x008FD255. C_AISTATE_5 has the row without an edit, because the file it includes at HEAD (0x008FE862) changes there. If C_AISTATE_5 lands first, this kit is compared with the new head again before its gate. The objects of 0x008FDD72 (landed with C_AISTATE_1) and 0x00902BE4 (C_AISTATE_5) hold a copy of 0x008FDA12 under its new name; both have the 18 bytes of the home.

**Why WorkInWarehouse is in this kit.** At HEAD the object of its constructor (0x008FFD3A) holds an unused copy of ~CAIStateGroup_WorkBase<CAIStateGroupBase> that differs from 0x008FDA24: 19 bytes with the base's destructor expanded, in place of the jump of 5 bytes. The copy came from a local class. 0x008FDA24 gets this name here and becomes pick-any, so the row, its `Alloc` 0x009024AE and the deleting destructor 0x008FFD5E come along; the object of the `Alloc` file has the 5 bytes.

**Two counts of section 4.** "3 stand-in" (step 4c): 0x009445F0 and 0x00944D10 call `CTCUserActionPointBase::IsActionPointFree` (0x007FEBF0), and 0x00944690 calls `CAIStateGroupBase::DestroyItem` (0x008FD1B0), both by their PDB names. The rows of these two homes are outside the kit and still have a stand-in class (`?Free@C@@QAE_NXZ`, `CAIStateGroupBase_Methods`). "1 group to look at" (`callkit.py`): the callers of 0x008FD255 have no entry in the census, most of them because they landed after it was made. That function keeps its name `??0CAIStateGroupBase@@QAE@XZ`, so no caller is affected.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Notes on the local model of a row went together with the model.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008FD255, 0x008FD288, 0x008FDA12, 0x008FEC21, 0x008FEC45, 0x008FEC9C, 0x008FED07, 0x008FED51, 0x008FEED3, 0x008FEFB9, 0x008FF003, 0x008FF027, 0x008FF04D, 0x008FF09A, 0x008FF0BE, 0x008FF38B, 0x008FF418, 0x008FF4A2, 0x008FF4C6, 0x008FF4EC, 0x008FF53A, 0x008FF588, 0x008FF9F2, 0x008FFA3C, 0x008FFA86, 0x008FFB1A, 0x008FFBA4, 0x008FFBC8, 0x008FFC78, 0x008FFC9C, 0x008FFD3A, 0x008FFD84, 0x008FFDCE, 0x008FFF74, 0x008FFFBE, 0x009000BC, 0x00900173, 0x009001D6, 0x009126C0, 0x00913490, 0x00918190, 0x00919A40.
- Slot names against the homes: all 1669 slots of the 48 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x008FD1B0.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x008FCF40: 0x00911F00; 0x008FD1B0: 0x00917BB0, 0x0092A8A0, 0x0093A5C0, 0x0093A8C0, 0x00944DB0.
Nothing of this kit. State groups with a derived class in the same source file, groups without an `Alloc` factory and the constructors that the PDBs mark as written follow in C_AISTATE_5. VillageTaskPickCrops (0x008FFAD0, 0x008FFAF4, 0x009023F8) stays as it is at HEAD and comes with the kit of the constructors whose section alignment changes at an address that is a multiple of 16.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 105.
- Behaviour tests (`logs/kit_tests.log`): 105 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 105 rows pass, 0 stop.
- Call targets (step 4c): C_AISTATE_3: 331 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_AISTATE_3: 105 rows read, 3 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 105 row objects, 0 clashes; 92 new self names, 54 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 1.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_AISTATE_3 renamed homes 90 call sites 242 groups to look at 1
- Local classes (`local_models.py`): 103 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 392 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 54 homes, 0x008FD29B, 0x008FDA12, 0x008FDA24, 0x008FEC21, 0x008FEC9C, 0x008FECD0, 0x008FED07, 0x008FED2B, 0x008FED51, 0x008FED75, 0x008FEED3, 0x008FEEF7, 0x008FEFB9, 0x008FEFDD, 0x008FF003, 0x008FF04D, 0x008FF074, 0x008FF09A, 0x008FF38B, 0x008FF3B2, 0x008FF418, 0x008FF43C, 0x008FF4A2, 0x008FF4EC, 0x008FF514, 0x008FF53A, 0x008FF562, 0x008FF588, 0x008FF5B0, 0x008FF9F2, 0x008FFA16, 0x008FFA3C, 0x008FFA60, 0x008FFA86, 0x008FFAAA, 0x008FFB1A, 0x008FFB3E, 0x008FFBA4, 0x008FFC78, 0x008FFD3A, 0x008FFD5E, 0x008FFD84, 0x008FFDA8, 0x008FFDCE, 0x008FFDF2, 0x008FFF74, 0x008FFF98, 0x008FFFBE, 0x008FFFE2, 0x009000BC, 0x009000F2, 0x00900173, 0x00918EE0, 0x0091A570, go from strong to pick-any: 24 deleting destructors, 2 members of class templates (0x008FDA12, 0x008FDA24), 28 with the reason in HOME_CHANGE.tsv (0x008FEC21, 0x008FEC9C, 0x008FED07, 0x008FED51, 0x008FEED3, 0x008FEFB9, 0x008FF003, 0x008FF04D, 0x008FF09A, 0x008FF38B, 0x008FF418, 0x008FF4A2, 0x008FF4EC, 0x008FF53A, 0x008FF588, 0x008FF9F2, 0x008FFA3C, 0x008FFA86, 0x008FFB1A, 0x008FFBA4, 0x008FFC78, 0x008FFD3A, 0x008FFD84, 0x008FFDCE, 0x008FFF74, 0x008FFFBE, 0x009000BC, 0x00900173).
- Full gate, all steps, on this stage: GATES_PASS on 6376ea585e (`logs/land_check.log`).

## Landing

- Queue subject: land: constructors, class tables and deleting destructors of 28 more AI state groups come from their Alloc files, 105 rows
- Body: The default constructors of 28 AI state groups are compiler-generated in both PDBs, so their classes no longer declare one (rule R1). The object of each class's Alloc function writes the constructor, the class table with all slots of Fable.exe and the deleting destructor in slot 0; the rows of these two functions include that file.
