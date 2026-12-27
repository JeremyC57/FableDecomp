# C_AISTATE_5: constructors, class tables and destructors of 22 more AI state groups come from their Alloc files, 81 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

81 rows. 30 functions take another name; the others keep theirs and only call by better names. Shared headers: 15 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_AISTATE_5.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008FE094 | `@FableDestVal_008fe094@4` | `CAIStateGroup_MinionReactToCrime::~CAIStateGroup_MinionReactToCrime(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FE394 | `@FableDestVal_008fe394@4` | `CAIStateGroup_DeedReactionRoot::~CAIStateGroup_DeedReactionRoot(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FE880 | `@FableDestVal_008fe880@4` | `CAIStateGroup_ApprenticeHero::~CAIStateGroup_ApprenticeHero(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FEEAD | `void * CAIStateGroup_MinionMotherProtectFamily_CompositeScalarDeletingDestructor(void *...` | `void * CAIStateGroup_MinionMotherProtectFamily::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF5FA | `void * CAIStateGroup_NonVillageGuardPatrol_CompositeScalarDeletingDestructor(void *, in...` | `void * CAIStateGroup_NonVillageGuardPatrol::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFC12 | `void * CAIStateGroup_KidPlayHopscotch_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_KidPlayHopscotch::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090014D | `void * CAIStateGroup_StayNearFoodHall_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_StayNearFoodHall::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900B93 | `void * CAIStateGroup_MinionReactToCrimeFromSleep_ScalarDeletingDestructor(void *, int, ...` | `void * CAIStateGroup_MinionReactToCrimeFromSleep::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090119C | `void * CAIStateGroup_DeedReactionRoot_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_DeedReactionRoot::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009011CA | `void * CAIStateGroup_DeedReactionRootFromSleep_ScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_DeedReactionRootFromSleep::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090169A | `void * CAIStateGroup_CarryCrateAndFollow_ScalarDeletingDestructor(void *, int, unsigned...` | `void * CAIStateGroup_CarryCrateAndFollow::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009016B6 | `CAggregate_009016b6::~CAggregate_009016b6(void)` | `CAIStateGroup_CarryCrateAndFollow::~CAIStateGroup_CarryCrateAndFollow(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901734 | `void * CAIStateGroup_TavernServer_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_TavernServer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009017D6 | `void * CAIStateGroup_TavernKeeper_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_TavernKeeper::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009017F2 | `CAIStateGroup_CarryCrateAndFollow::~CAIStateGroup_CarryCrateAndFollow(void)` | `CAIStateGroup_TavernKeeper::~CAIStateGroup_TavernKeeper(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901892 | `void * CAIStateGroup_WhisperRetreat_CompositeScalarDeletingDestructor(void *, int, unsi...` | `void * CAIStateGroup_WhisperRetreat::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901DA9 | `void * CAIStateGroup_ApprenticeHero_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_ApprenticeHero::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901DE9 | `void * CAIStateGroup_SkillPractice_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_SkillPractice::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090292B | `bool CAIStateGroup_HoverWanderAroundThing_IsCombatStateGroup(void)` | `bool CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902ED3 | `void * CAIStateGroup_SummonerLightningAttack_ScalarDeletingDestructor(void *, int, unsi...` | `void * CAIStateGroup_SummonerLightningAttack::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902F2D | `void * CAIStateGroup_SummonerCharge_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_SummonerCharge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00903134 | `bool CAIStateGroup_HoverHornetQueen_IsCombatStateGroup(void)` | `bool CAIStateGroup_HoverHornetQueen::IsCombatStateGroup(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00903137 | `int CAIStateGroup_HoverHornetQueen_Methods::GetStateGroupType(void)` | `EAIStateGroupType CAIStateGroup_HoverHornetQueen::GetStateGroupType(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00903312 | `void * CAIStateGroup_Guildmaster_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_Guildmaster::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090332E | `CAggregate_0090332e::~CAggregate_0090332e(void)` | `CAIStateGroup_Guildmaster::~CAIStateGroup_Guildmaster(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090348F | `void * CAIStateGroup_WhisperPotionCombat_CompositeScalarDeletingDestructor(void *, int,...` | `void * CAIStateGroup_WhisperPotionCombat::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0095AA00 | `void CAIStateGroup_HoverHornetQueen::KillBossHelpers(void)` | `void CAIStateGroup_HoverHornetQueen::ClearUpBabies(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0095AB30 | `void CAIStateGroup_HoverHornetQueen_Methods::OnReplace(void)` | `void CAIStateGroup_HoverHornetQueen::OnReplace(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00966930 | `void CAIStateGroupTavernServerMethods::InitStateGroup(CWorld const &, CThingAICreature &)` | `void CAIStateGroup_TavernServer::InitStateGroup(CWorld const &, CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009685C0 | `void CAIStateGroup_TavernKeeper_Methods::InitStateGroup(CWorld const &, CThingAICreatur...` | `void CAIStateGroup_TavernKeeper::InitStateGroup(CWorld const &, CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004406D0 | `std::vector<CIntelligentPointer<CThing>>::~vector<CIntelligentPointer<CThing>>(void)` | 0x0090348F |
| 0x004AC0F0 | `CIntelligentPointer<CThing> * std::vector<CIntelligentPointer<CThing>>::erase(CIntelligentPointer<CThing> *, CIntelli...` | 0x0095AB30 |
| 0x00773C00 | `void CTCShop::SetStockState(CTCShop::ESTOCK_STATE)` | 0x009685C0 |

**Not a plain rename.** The rows of the constructors wrote their class as a small local model, so the class table in the object had fewer slots than in Fable.exe. Now the file of the `Alloc` function writes the table, on the shared header. The rows of the constructor, the deleting destructor and the destructor include it and have no code of their own. A call through a missing slot would read the bytes behind the table. The kit has 81 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 0x008FE394 0x00901178 0x0090119C 0x009011B8 0x009011CA 0x00902ACC |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 22 rows |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 18 rows |
| 0x0123E7E0 | `CIntelligentPointer<CThingAICreature>` | 1 | 1 | 0 | 1 | 0 | 0x00901783 0x009017D6 0x009017F2 0x00902BFD |
| 0x01244344 | `CIntelligentPointer<CThingBuilding>` | 1 | 1 | 0 | 1 | 0 | 18 rows |
| 0x0125A858 | `CIntelligentPointer<CThingObject>` | 1 | 1 | 0 | 1 | 0 | 9 rows |
| 0x0125A894 | `CIntelligentPointer<const CThingTrackNode>` | 1 | 1 | 0 | 1 | 0 | 0x008FF5D6 0x008FF5FA 0x00902302 |
| 0x0125AAEC | `CIntelligentPointer<const CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 0x008FEE89 0x008FEEAD 0x00901FD1 |
| 0x0125C29C | `CIntelligentPointer<const CThingGameObject>` | 1 | 1 | 0 | 1 | 0 | 0x008FE105 0x00902907 0x0090292E 0x00902E5F |
| 0x01288DCC | `CAIStateGroup_MinionGuardFollowPlayer` | 15 | 1, 15 | 0, 1 | 15 | 0 | 0x008FD38F 0x008FED9B 0x008FEDBF |
| 0x01289890 | `CAIStateGroup_WorkBase<CAIStateGroupBase>` | 14 | - | - | 14 | 0 | 0x009016D9 0x00901734 0x00901750 0x00902BE4 |
| 0x0128A1DC | `CAIStateGroup_HoverMovementBase` | 23 | 1 | 0, 1 | 23 | 0 | 0x008FE105 0x00902907 0x0090292E 0x00902E5F 0x0090310E 0x00903351 0x00903367 0x00903383 |
| 0x0128AEC4 | `CAIStateGroup_ApprenticeHero` | 15 | 1 | 1 | 15 | 0 | 0x008FE862 0x008FE880 0x008FE8A6 0x00901DA9 0x00901DC5 0x00901DE9 |
| 0x0128AF1C | `CAIStateGroup_SkillPractice` | 15 | 1, 15 | 0, 1 | 15 | 0 | 0x008FE862 0x008FE880 0x008FE8A6 0x00901DA9 0x00901DC5 0x00901DE9 |
| 0x0128B2E4 | `CAIStateGroup_MinionMotherProtectFamily` | 14 | 1 | 1 | 14 | 0 | 0x008FEE89 0x008FEEAD 0x00901FD1 |
| 0x0128B87C | `CAIStateGroup_NonVillageGuardPatrol` | 14 | 1 | 1 | 14 | 0 | 0x008FF5D6 0x008FF5FA 0x00902302 |
| 0x0128B8BC | `CAIStateGroup_EnemyCreatureBase` | 22 | - | - | 22 | 0 | 14 rows |
| 0x0128BB90 | `CAIStateGroup_KidPlayHopscotch` | 14 | 1 | 1 | 14 | 0 | 0x008FFBEE 0x008FFC12 0x0090243A |
| 0x0128BC08 | `CAIStateGroup_WorkAtSchool` | 14 | 14 | 0 | 14 | 0 | 0x008FFCF0 0x008FFD02 0x0090248A |
| 0x0128BC44 | `CAIStateGroup_TellStory` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FFCF0 0x008FFD02 0x0090248A |
| 0x0128BE88 | `CAIStateGroup_StayNearFoodHall` | 14 | 1 | 1 | 14 | 0 | 0x00900129 0x0090014D 0x0090256C |
| 0x0128C558 | `CAIStateGroup_MinionReactToCrime` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FE094 0x00900B41 0x00900B65 0x00900B81 0x00900B93 0x009028E3 |
| 0x0128C594 | `CAIStateGroup_MinionReactToCrimeFromSleep` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FE094 0x00900B41 0x00900B65 0x00900B81 0x00900B93 0x009028E3 |
| 0x0128C9C0 | `CAIStateGroup_DeedReactionRoot` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FE394 0x00901178 0x0090119C 0x009011B8 0x009011CA 0x00902ACC |
| 0x0128C9FC | `CAIStateGroup_DeedReactionRootFromSleep` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FE394 0x00901178 0x0090119C 0x009011B8 0x009011CA 0x00902ACC |
| 0x0128CCD8 | `CAIStateGroup_CarryCrateAndFollow` | 14 | 1 | 1 | 14 | 0 | 0x00901658 0x0090169A 0x009016B6 0x00902BCE |
| 0x0128CD14 | `CAIStateGroup_TavernServer` | 14 | 1 | 1 | 14 | 0 | 0x009016D9 0x00901734 0x00901750 0x00902BE4 |
| 0x0128CD50 | `CAIStateGroup_TavernKeeper` | 14 | 1 | 1 | 14 | 0 | 0x00901783 0x009017D6 0x009017F2 0x00902BFD |
| 0x0128CDCC | `CAIStateGroup_WhisperRetreat` | 22 | 1 | 1 | 22 | 0 | 0x00901867 0x00901892 0x00902C29 |
| 0x0128D1BC | `CAIStateGroup_HoverWanderAroundThing` | 23 | 1 | 0, 1 | 23 | 0 | 0x008FE105 0x00902907 0x0090292E 0x00902E5F |
| 0x0128D2A0 | `CAIStateGroup_SummonerLightningAttack` | 14 | 2 | 2 | 14 | 0 | 0x00902D03 0x00902EBD 0x00902ED3 0x00902EEF |
| 0x0128D2DC | `CAIStateGroup_SummonerCharge` | 14 | 2 | 2 | 14 | 0 | 0x00902D2F 0x00902F17 0x00902F2D 0x00902F49 |
| 0x0128D444 | `CAIStateGroup_Guildmaster` | 15 | 1 | 1 | 15 | 0 | 0x009030CB 0x009032FC 0x00903312 0x0090332E |
| 0x0128D484 | `CAIStateGroup_HoverHornetQueen` | 23 | 1 | 0, 1 | 23 | 0 | 0x0090310E 0x00903351 0x00903367 0x00903383 |
| 0x0128D5EC | `CAIStateGroup_WhisperPotionCombat` | 22 | 1 | 1 | 22 | 0 | 0x009031BA 0x00903479 0x0090348F |

**Renamed homes.** 30 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00901DA9 | `?CAIStateGroup_ApprenticeHero_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ApprenticeHero@@UAEPAXI@Z` |
| 0x00901DE9 | `?CAIStateGroup_SkillPractice_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SkillPractice@@UAEPAXI@Z` |
| 0x00900B93 | `?CAIStateGroup_MinionReactToCrimeFromSleep_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionReactToCrimeFromSleep@@UAEPAXI@Z` |
| 0x0090119C | `?CAIStateGroup_DeedReactionRoot_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_DeedReactionRoot@@UAEPAXI@Z` |
| 0x009011CA | `?CAIStateGroup_DeedReactionRootFromSleep_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_DeedReactionRootFromSleep@@UAEPAXI@Z` |
| 0x0090169A | `?CAIStateGroup_CarryCrateAndFollow_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CarryCrateAndFollow@@UAEPAXI@Z` |
| 0x00901892 | `?CAIStateGroup_WhisperRetreat_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WhisperRetreat@@UAEPAXI@Z` |
| 0x00903312 | `?CAIStateGroup_Guildmaster_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_Guildmaster@@UAEPAXI@Z` |
| 0x0090348F | `?CAIStateGroup_WhisperPotionCombat_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WhisperPotionCombat@@UAEPAXI@Z` |
| 0x00902F2D | `?CAIStateGroup_SummonerCharge_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SummonerCharge@@UAEPAXI@Z` |
| 0x00902ED3 | `?CAIStateGroup_SummonerLightningAttack_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SummonerLightningAttack@@UAEPAXI@Z` |
| 0x00901734 | `?CAIStateGroup_TavernServer_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_TavernServer@@UAEPAXI@Z` |
| 0x009017D6 | `?CAIStateGroup_TavernKeeper_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_TavernKeeper@@UAEPAXI@Z` |
| 0x008FEEAD | `?CAIStateGroup_MinionMotherProtectFamily_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionMotherProtectFamily@@UAEPAXI@Z` |
| 0x008FF5FA | `?CAIStateGroup_NonVillageGuardPatrol_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_NonVillageGuardPatrol@@UAEPAXI@Z` |
| 0x008FFC12 | `?CAIStateGroup_KidPlayHopscotch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_KidPlayHopscotch@@UAEPAXI@Z` |
| 0x0090014D | `?CAIStateGroup_StayNearFoodHall_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_StayNearFoodHall@@UAEPAXI@Z` |
| 0x008FE880 | `@FableDestVal_008fe880@4` | `??1CAIStateGroup_ApprenticeHero@@UAE@XZ` |
| 0x008FE094 | `@FableDestVal_008fe094@4` | `??1CAIStateGroup_MinionReactToCrime@@UAE@XZ` |
| 0x008FE394 | `@FableDestVal_008fe394@4` | `??1CAIStateGroup_DeedReactionRoot@@UAE@XZ` |
| 0x009016B6 | `??1CAggregate_009016b6@@QAE@XZ` | `??1CAIStateGroup_CarryCrateAndFollow@@UAE@XZ` |
| 0x0090332E | `??1CAggregate_0090332e@@QAE@XZ` | `??1CAIStateGroup_Guildmaster@@UAE@XZ` |
| 0x009017F2 | `??1CAIStateGroup_CarryCrateAndFollow@@UAE@XZ` | `??1CAIStateGroup_TavernKeeper@@UAE@XZ` |
| 0x00903134 | `?CAIStateGroup_HoverHornetQueen_IsCombatStateGroup@@YI_NXZ` | `?IsCombatStateGroup@CAIStateGroup_HoverHornetQueen@@UBE_NXZ` |
| 0x00903137 | `?GetStateGroupType@CAIStateGroup_HoverHornetQueen_Methods@@QAEHXZ` | `?GetStateGroupType@CAIStateGroup_HoverHornetQueen@@UBE?AW4EAIStateGroupType@@XZ` |
| 0x0090292B | `?CAIStateGroup_HoverWanderAroundThing_IsCombatStateGroup@@YI_NXZ` | `?IsCombatStateGroup@CAIStateGroup_HoverWanderAroundThing@@UBE_NXZ` |
| 0x0095AA00 | `?KillBossHelpers@CAIStateGroup_HoverHornetQueen@@QAEXXZ` | `?ClearUpBabies@CAIStateGroup_HoverHornetQueen@@IAEXXZ` |
| 0x0095AB30 | `?OnReplace@CAIStateGroup_HoverHornetQueen_Methods@@QAEXXZ` | `?OnReplace@CAIStateGroup_HoverHornetQueen@@UAEXXZ` |
| 0x00966930 | `?InitStateGroup@CAIStateGroupTavernServerMethods@@QAEXABVCWorld@@AAVCThingAICreature@@@Z` | `?InitStateGroup@CAIStateGroup_TavernServer@@MAEXABVCWorld@@AAVCThingAICreature@@@Z` |
| 0x009685C0 | `?InitStateGroup@CAIStateGroup_TavernKeeper_Methods@@QAEXABVCWorld@@AAVCThingAICreature@@@Z` | `?InitStateGroup@CAIStateGroup_TavernKeeper@@MAEXABVCWorld@@AAVCThingAICreature@@@Z` |

**Deleting destructors.** 17 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008FEEAD 0x008FF5FA 0x008FFC12 0x0090014D 0x00900B93 0x0090119C 0x009011CA 0x0090169A 0x00901734 0x009017D6 0x00901892 0x00901DA9 0x00901DE9 0x00902ED3 0x00902F2D 0x00903312 0x0090348F. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008FD38F | CAIStateGroupBase CAIStateGroup_MinionGuardFollowPlayer | none |
| 0x008FE094 | CAIStateGroupBase | none |
| 0x008FE394 | CAIStateGroupBase | none |
| 0x008FE862 | CAIStateGroup_ApprenticeHero | none |
| 0x008FE880 | CAIStateGroupBase FableDestHost_008fe880 | none |
| 0x008FE8A6 | CAIStateGroup_ApprenticeHero CAIStateGroup_SkillPractice | none |
| 0x008FED9B | CAIStateGroup_MinionGuardFollowPlayer | none |
| 0x008FEE89 | CAIStateGroup_MinionMotherProtectFamily | none |
| 0x008FEEAD | CAIStateGroupBase | none |
| 0x008FF5D6 | CAIStateGroup_NonVillageGuardPatrol | none |
| 0x008FF5FA | CAIStateGroupBase | none |
| 0x008FFBEE | CAIStateGroup_KidPlayHopscotch | none |
| 0x008FFC12 | CAIStateGroupBase | none |
| 0x008FFCF0 | CAIStateGroupBase CAIStateGroup_TellStory | none |
| 0x00900129 | CAIStateGroup_StayNearFoodHall | none |
| 0x0090014D | CAIStateGroupBase | none |
| 0x00900B41 | CAIStateGroupBase CAIStateGroup_MinionReactToCrime CCharString | none |
| 0x00900B81 | CAIStateGroup_MinionReactToCrime CAIStateGroup_MinionReactToCrimeFromSleep | none |
| 0x00901178 | CAIStateGroup_DeedReactionRoot | none |
| 0x009011B8 | CAIStateGroup_DeedReactionRoot CAIStateGroup_DeedReactionRootFromSleep | none |
| 0x00901658 | CAIStateGroupBase CAIStateGroup_CarryCrateAndFollow | none |
| 0x009016B6 | CAIStateGroupBase CAggregate_009016b6 | none |
| 0x009016D9 | CAIStateGroupBase CAIStateGroup_TavernServer | none |
| 0x00901734 | CAIStateGroup_TavernServer | none |
| 0x00901750 | CAIStateGroupBase CAIStateGroup_TavernServer CAIStateGroup_WorkBase CCharString CRightHandedSet | none |
| 0x00901783 | CAIStateGroupBase CAIStateGroup_TavernKeeper | none |
| 0x009017D6 | CAIStateGroup_CarryCrateAndFollow | none |
| 0x009017F2 | CAIStateGroupBase CAIStateGroup_CarryCrateAndFollow CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00901867 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_WhisperRetreat | none |
| 0x00901892 | CAIStateGroup_EnemyCreatureBase | none |
| 0x00901FD1 | CAIStateGroup_MinionMotherProtectFamily | none |
| 0x00902302 | CAIStateGroup_NonVillageGuardPatrol | none |
| 0x0090243A | CAIStateGroup_KidPlayHopscotch | none |
| 0x0090248A | CAIStateGroup_TellStory | none |
| 0x0090256C | CAIStateGroup_StayNearFoodHall | none |
| 0x00902907 | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverMovementBase CAIStateGroup_HoverWanderAroundThing | none |
| 0x0090292E | CAIStateGroupBase CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverMovementBase CAIStateGroup_HoverWanderAroundThing CCharString | none |
| 0x00902D03 | CAIStateGroupBase CAIStateGroup_SummonerLightningAttack CDefPointer | none |
| 0x00902D2F | CAIStateGroupBase CAIStateGroup_SummonerCharge CDefPointer | none |
| 0x00902ED3 | CAIStateGroup_SummonerLightningAttack | none |
| 0x00902EEF | CAIStateGroupBase CAIStateGroup_SummonerLightningAttack CCharString CDefPointeeBase CDefPointer CIVCountedPointeeBase CResource | none |
| 0x00902F2D | CAIStateGroup_SummonerCharge | none |
| 0x00902F49 | CAIStateGroupBase CAIStateGroup_SummonerCharge CCharString CDefPointeeBase CDefPointer CIVCountedPointeeBase CResource | none |
| 0x009030CB | CAIStateGroupBase CAIStateGroup_Guildmaster CRetailVector | none |
| 0x0090310E | CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverHornetQueen CAIStateGroup_HoverMovementBase _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00903137 | CAIStateGroup_HoverHornetQueen_Methods | none |
| 0x009031BA | CAIStateGroup_EnemyCreatureBase CAIStateGroup_WhisperPotionCombat _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x0090332E | CAIStateGroupBase CAggregate_0090332e | none |
| 0x00903367 | CAIStateGroup_HoverHornetQueen | none |
| 0x00903383 | CAIStateGroupBase CAIStateGroup_EnemyCreatureBase CAIStateGroup_HoverHornetQueen CAIStateGroup_HoverMovementBase allocator less map pair vector | none |
| 0x0090348F | CAIStateGroup_EnemyCreatureBase | none |
| 0x0095AA00 | CAIStateGroup_HoverHornetQueen CTCBoss CThingAICreature | none |
| 0x0095AB30 | CAIStateGroup_HoverHornetQueen_Methods CircleMarkerStorage | none |
| 0x00966930 | CAIBrain CAIStateGroupTavernServerMethods CThingCreatureSpeed | none |
| 0x009685C0 | CAIBrain CAIStateGroup_TavernKeeper_Methods CBaseIntelligentPointer CTCShop CTCShopKeeper CThing | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroup_ApprenticeHero.h | FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00901DC5 |
| engine/CAIStateGroup_CarryCrateAndFollow.h | FABLE_RETAIL_CAISTATEGROUP_CARRYCRATEANDFOLLOW_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902BCE |
| engine/CAIStateGroup_CarryCrateAndFollow.h | FABLE_RETAIL_CAISTATEGROUP_CARRYCRATEANDFOLLOW_OVERRIDES | the own virtual functions `IsRunnable`; declarations only | 0x00902BCE |
| engine/CAIStateGroup_Guildmaster.h | FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1); `PEnemy` gets the PDB type, same offset and size | 0x009032FC |
| engine/CAIStateGroup_HoverHornetQueen.h | FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1); `Things` gets the PDB type, same offset and size | 0x00903351 |
| engine/CAIStateGroup_HoverHornetQueen.h | FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ONREPLACE | `OnReplace` and `ClearUpBabies`; declarations only | 0x0095AA00 0x0095AB30 |
| engine/CAIStateGroup_HoverHornetQueen.h | FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_OVERRIDES | the own virtual functions `Initialise`, `IsTimingCritical`, `GetStateGroupType`, `OnReplace`, `IsRunnable`, `IsCombatStateGroup`; declarations only | 0x00903134 0x00903137 0x00903351 |
| engine/CAIStateGroup_HoverWanderAroundThing.h | FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902E5F |
| engine/CAIStateGroup_HoverWanderAroundThing.h | FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_OVERRIDES | the own virtual functions `IsCombatStateGroup`; declarations only | 0x0090292B 0x00902E5F |
| engine/CAIStateGroup_MinionGuardFollowPlayer.h | FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDFOLLOWPLAYER_ALLOC_UNIT | the missing members `Alloc`; declarations only | 0x008FED9B |
| engine/CAIStateGroup_MinionMotherProtectFamily.h | FABLE_RETAIL_CAISTATEGROUP_MINIONMOTHERPROTECTFAMILY_ALLOC_UNIT | the missing members `Alloc`, `Update`; declarations only | 0x00901FD1 |
| engine/CAIStateGroup_NonVillageGuardPatrol.h | FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_ALLOC_UNIT | the missing members `Alloc`, `Cleanup`, `Update`; declarations only | 0x00902302 |
| engine/CAIStateGroup_SummonerCharge.h | FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902F17 |
| engine/CAIStateGroup_SummonerLightningAttack.h | FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902EBD |
| engine/CAIStateGroup_TavernKeeper.h | FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1); `PJug` gets the PDB type, same offset and size | 0x00902BFD |
| engine/CAIStateGroup_TavernServer.h | FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902BE4 |
| engine/CAIStateGroup_TavernServer.h | FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_OVERRIDES | the own virtual functions `InitCreaturePosition`, `InitStateGroup`; declarations only | 0x00902BE4 0x00966930 |
| engine/CAIStateGroup_TellStory.h | FABLE_RETAIL_CAISTATEGROUP_TELLSTORY_ALLOC_UNIT | the missing members `Alloc`; declarations only | 0x0090248A |
| engine/CAIStateGroup_WhisperPotionCombat.h | FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1); `TrapThings` gets the PDB type, same offset and size | 0x00903479 |
| engine/CAIStateGroup_WhisperRetreat.h | FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1); `PArenaCentre` gets the PDB type, same offset and size | 0x00902C29 |

**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor's own row is a thin row of it. All 22 constructors of this kit fulfil it; the flags were read from the class records (type streams) of both PDBs.

| Class | Constructor | Ego_r.pdb | FableWin.pdb | `Alloc` row that writes it | Class table | Slot 0 | Destructor |
|---|---|---|---|---|---|---|---|
| `CAIStateGroup_ApprenticeHero` | 0x008FE862 | compiler-generated | compiler-generated | 0x00901DC5 | 0x0128AEC4 | 0x00901DA9 | 0x008FE880 |
| `CAIStateGroup_SkillPractice` | 0x008FE8A6 | compiler-generated | compiler-generated | 0x00901DC5 | 0x0128AF1C | 0x00901DE9 | expanded in slot 0 |
| `CAIStateGroup_MinionReactToCrime` | 0x00900B41 | compiler-generated | compiler-generated | 0x009028E3 | 0x0128C558 | 0x00900B65 | 0x008FE094 |
| `CAIStateGroup_MinionReactToCrimeFromSleep` | 0x00900B81 | compiler-generated | compiler-generated | 0x009028E3 | 0x0128C594 | 0x00900B93 | expanded in slot 0 |
| `CAIStateGroup_DeedReactionRoot` | 0x00901178 | compiler-generated | compiler-generated | 0x00902ACC | 0x0128C9C0 | 0x0090119C | 0x008FE394 |
| `CAIStateGroup_DeedReactionRootFromSleep` | 0x009011B8 | compiler-generated | compiler-generated | 0x00902ACC | 0x0128C9FC | 0x009011CA | expanded in slot 0 |
| `CAIStateGroup_CarryCrateAndFollow` | 0x00901658 | compiler-generated | compiler-generated | 0x00902BCE | 0x0128CCD8 | 0x0090169A | 0x009016B6 |
| `CAIStateGroup_WhisperRetreat` | 0x00901867 | compiler-generated | compiler-generated | 0x00902C29 | 0x0128CDCC | 0x00901892 | expanded in slot 0 |
| `CAIStateGroup_Guildmaster` | 0x009030CB | compiler-generated | compiler-generated | 0x009032FC | 0x0128D444 | 0x00903312 | 0x0090332E |
| `CAIStateGroup_HoverHornetQueen` | 0x0090310E | compiler-generated | compiler-generated | 0x00903351 | 0x0128D484 | 0x00903367 | 0x00903383 |
| `CAIStateGroup_WhisperPotionCombat` | 0x009031BA | compiler-generated | compiler-generated | 0x00903479 | 0x0128D5EC | 0x0090348F | expanded in slot 0 |
| `CAIStateGroup_HoverWanderAroundThing` | 0x00902907 | compiler-generated | compiler-generated | 0x00902E5F | 0x0128D1BC | 0x0090292E | expanded in slot 0 |
| `CAIStateGroup_SummonerCharge` | 0x00902D2F | compiler-generated | compiler-generated | 0x00902F17 | 0x0128D2DC | 0x00902F2D | 0x00902F49 |
| `CAIStateGroup_SummonerLightningAttack` | 0x00902D03 | compiler-generated | compiler-generated | 0x00902EBD | 0x0128D2A0 | 0x00902ED3 | 0x00902EEF |
| `CAIStateGroup_TavernServer` | 0x009016D9 | compiler-generated | compiler-generated | 0x00902BE4 | 0x0128CD14 | 0x00901734 | 0x00901750 |
| `CAIStateGroup_TavernKeeper` | 0x00901783 | compiler-generated | compiler-generated | 0x00902BFD | 0x0128CD50 | 0x009017D6 | 0x009017F2 |
| `CAIStateGroup_MinionGuardFollowPlayer` | 0x008FD38F | compiler-generated | compiler-generated | 0x008FED9B | 0x01288DCC | 0x008FEDBF | expanded in slot 0 |
| `CAIStateGroup_MinionMotherProtectFamily` | 0x008FEE89 | compiler-generated | compiler-generated | 0x00901FD1 | 0x0128B2E4 | 0x008FEEAD | expanded in slot 0 |
| `CAIStateGroup_NonVillageGuardPatrol` | 0x008FF5D6 | compiler-generated | compiler-generated | 0x00902302 | 0x0128B87C | 0x008FF5FA | expanded in slot 0 |
| `CAIStateGroup_KidPlayHopscotch` | 0x008FFBEE | compiler-generated | compiler-generated | 0x0090243A | 0x0128BB90 | 0x008FFC12 | expanded in slot 0 |
| `CAIStateGroup_TellStory` | 0x008FFCF0 | compiler-generated | compiler-generated | 0x0090248A | 0x0128BC44 | 0x008FFD02 | expanded in slot 0 |
| `CAIStateGroup_StayNearFoodHall` | 0x00900129 | compiler-generated | compiler-generated | 0x0090256C | 0x0128BE88 | 0x0090014D | expanded in slot 0 |

**Three `Alloc` files write two classes.** 0x00901DC5 (`SkillPractice`) also writes the constructor, the table and the destructor of its base `ApprenticeHero`; 0x009028E3 (`MinionReactToCrimeFromSleep`) those of `MinionReactToCrime`; 0x00902ACC (`DeedReactionRootFromSleep`) those of `DeedReactionRoot`. In size mode the compiler expands a destructor into the deleting destructor when only one uses it. Fable.exe calls these three destructors, because two deleting destructors use them; so the file of the derived class is the one that gives the bytes.

**10 destructors, implicit in their classes.** Both PDBs mark them as compiler-generated: 0x008FE880 `~CAIStateGroup_ApprenticeHero`, 0x008FE094 `~CAIStateGroup_MinionReactToCrime`, 0x008FE394 `~CAIStateGroup_DeedReactionRoot`, 0x009016B6 `~CAIStateGroup_CarryCrateAndFollow`, 0x0090332E `~CAIStateGroup_Guildmaster`, 0x00903383 `~CAIStateGroup_HoverHornetQueen`, 0x00902EEF `~CAIStateGroup_SummonerLightningAttack`, 0x00902F49 `~CAIStateGroup_SummonerCharge`, 0x00901750 `~CAIStateGroup_TavernServer`, 0x009017F2 `~CAIStateGroup_TavernKeeper`. Before, they were local structs with made-up names or, for 0x009017F2, had the name of another class: HEAD calls it `~CAIStateGroup_CarryCrateAndFollow`, but the caller is slot 0 of the table 0x0128CD50 (0x009017D6), so it is `~CAIStateGroup_TavernKeeper`. The destructor of `CarryCrateAndFollow` is 0x009016B6 (called from 0x0090169A, table 0x0128CCD8).

**17 deleting destructors get their names.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function, and Ego_r.pdb, FableWin.pdb and Ego_d.pdb all have the 17 names as public symbols.

**Seven homes of functions that the tables or these homes use.** 0x00903134 and 0x00903137 (`HoverHornetQueen::IsCombatStateGroup`, `GetStateGroupType`), 0x0090292B (`HoverWanderAroundThing::IsCombatStateGroup`), 0x0095AB30 (`HoverHornetQueen::OnReplace`), 0x00966930 (`TavernServer::InitStateGroup`) and 0x009685C0 (`TavernKeeper::InitStateGroup`) had a stand-in class or a free function; they now have the names of both PDBs and stand on the shared headers. 0x0095AA00 is `?ClearUpBabies@CAIStateGroup_HoverHornetQueen@@IAEXXZ` (both PDBs), not `KillBossHelpers`: its only caller is `OnReplace`, it only passes the job on to `CTCBoss::KillHelpers`, it stands before `OnReplace` in Ego_r.pdb as in Fable.exe, and no other method of the class without arguments and result is left for it.

**Six classes had a header, and their `Alloc` file had a local class all the same.** 0x008FED9B, 0x00901FD1, 0x00902302, 0x0090243A, 0x0090248A and 0x0090256C stand on engine/CAIStateGroup_<class>.h now. Four of these headers get the missing declarations behind a switch.

**The own virtual functions of the classes.** Some headers left out virtual functions of the class, so the table held the function of the base class in these slots. They are declared now behind a switch, with the names and the access of the PDBs.

**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>`, `<const CThing>`, `<const CThingCreatureBase>`, `<const CThingGameObject>` and `<CThingBuilding>` are speed-mode code; the `Alloc` files are size-mode code. 13 files name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in their objects equals the home.

**`~CDefPointer<const CSummonerDef>`.** 0x00902EBD and 0x00902F17 hold an unused copy of 0x008CBF90, which is speed-mode code. The two files write the destructor and `Release` out before their size-mode line, so the copies equal the homes; this is scaffolding, marked as such.

**Section alignment.** 26 rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. Multiples of 16 among them: 0x008FE880, 0x008FFCF0, 0x00901750.

**One row without an edit.** 0x008FE105 (slot 0 of HoverMovementBase) includes the file of 0x0090292E, which this kit changes. So the row is in the kit; its own file is not in the stage. 0x008FD288 (`~CAIStateGroupBase`) is not in the kit: it became a thin row of 0x008FD255 with C_AISTATE_3 and no longer includes the file of 0x008FE862.

**Three base class tables leave the object of 0x00900B65** (VT_GONE.tsv). The row had its own code on a local class; it now includes the file of 0x009028E3 and has no code of its own. That object no longer writes `??_7CAIStateGroupBase@@6B@` (0x01288C60, 14 slots), `??_7CBaseClass@@6B@` (0x01231710, 1 slot) and `??_7CBaseIntelligentPointer@@6B@` (0x0129C95C, 1 slot); the last two were wrong in it at HEAD. Three landed rows outside the kit write them, compiled unchanged and with every slot equal to Fable.exe: 0x008FD255, 0x0099A2E0 and 0x00A01C50.

**A new unused copy of 0x008FDA12.** The object of 0x00902BE4 now also holds the constructor `CAIStateGroup_WorkBase<CAIStateGroupBase>`, a class template member of 18 bytes. It equals its home 0x008FDA12 byte for byte, and nothing in the object refers to it.

**Two identity lines in `logs/HAND.tsv`.** 0x00901658 and 0x00902BCE carry the line `~CAIStateGroup_CarryCrateAndFollow` to the same name at 0x009016B6. Their object holds the destructor, which its deleting destructor calls, and until this kit lands the name belongs to 0x009017F2; without the line the build tool would compare the copy with that other function. The copy in both built objects equals 0x009016B6 in all 35 bytes and all four call targets (0x00A01C10 three times, 0x008FD288).

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Notes on the local model of a row went together with the model.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008FD38F, 0x008FE105, 0x008FE862, 0x008FE8A6, 0x008FEE89, 0x008FF5D6, 0x008FFBEE, 0x008FFCF0, 0x00900129, 0x00900B41, 0x00900B65, 0x00900B81, 0x00901178, 0x009011B8, 0x00901658, 0x009016D9, 0x00901783, 0x00901867, 0x00902907, 0x0090292E, 0x00902D03, 0x00902D2F, 0x009030CB, 0x0090310E, 0x009031BA, 0x00903367, 0x00903383.
- Slot names against the homes: all 2104 slots of the 35 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 81 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00773C00.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004406D0: 0x004E4045; 0x004AC0F0: 0x007F8B60; 0x00773C00: 0x007751A0, 0x00927DF0, 0x00927EA0, 0x00969470.
Base classes without an `Alloc` factory (`MeleeCombatNearbyBase` and others) and constructors that the PDBs mark as written follow in C_AISTATE_2.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 81.
- Behaviour tests (`logs/kit_tests.log`): 81 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 81 rows pass, 0 stop.
- Call targets (step 4c): C_AISTATE_5: 254 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_AISTATE_5: 81 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 81 row objects, 0 clashes; 75 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 26.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_AISTATE_5 renamed homes 67 call sites 31 groups to look at 0
- Local classes (`local_models.py`): 80 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 340 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 40 homes, 0x008FD38F, 0x008FE094, 0x008FE394, 0x008FE862, 0x008FE880, 0x008FEE89, 0x008FEEAD, 0x008FF5D6, 0x008FF5FA, 0x008FFBEE, 0x008FFC12, 0x008FFCF0, 0x00900129, 0x0090014D, 0x00900B93, 0x0090119C, 0x009011CA, 0x00901658, 0x0090169A, 0x009016B6, 0x009016D9, 0x00901734, 0x00901783, 0x009017D6, 0x009017F2, 0x00901867, 0x00901892, 0x00901DA9, 0x00901DE9, 0x00902907, 0x00902D03, 0x00902D2F, 0x00902ED3, 0x00902F2D, 0x009030CB, 0x0090310E, 0x009031BA, 0x00903312, 0x0090332E, 0x0090348F, go from strong to pick-any: 17 deleting destructors, 23 with the reason in HOME_CHANGE.tsv (0x008FD38F, 0x008FE094, 0x008FE394, 0x008FE862, 0x008FE880, 0x008FEE89, 0x008FF5D6, 0x008FFBEE, 0x008FFCF0, 0x00900129, 0x00901658, 0x009016B6, 0x009016D9, 0x00901783, 0x009017F2, 0x00901867, 0x00902907, 0x00902D03, 0x00902D2F, 0x009030CB, 0x0090310E, 0x009031BA, 0x0090332E).
- Full gate, all steps, on this stage: GATES_PASS on b2edc41076 (`logs/land_check.log`).

## Landing

- Queue subject: land: constructors, class tables and destructors of 22 more AI state groups come from their Alloc files, 81 rows
- Body: The default constructors of these AI state groups are compiler-generated in both PDBs, so their classes no longer declare one (rule R1). The object of an Alloc function writes the constructor, the class table with all slots of Fable.exe, the deleting destructor in slot 0 and the destructor; the rows of these functions include that file.
