# C_AISTATE_4: constructors, class tables and deleting destructors of 24 more AI state groups come from their Alloc files, 81 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

81 rows. 30 functions take another name; the others keep theirs and only call by better names. Shared headers: 25 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_AISTATE_4.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00900216 | `_CAIStateGroup_SitInPub_IsStateGroupStillValid` | `bool CAIStateGroup_SitInPub::IsStateGroupStillValid(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090021B | `void * CAIStateGroup_SitInPub_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_SitInPub::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090043A | `void * CAIStateGroup_FollowPlayer_CompositeScalarDeletingDestructor(void *, int, unsign...` | `void * CAIStateGroup_FollowPlayer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900576 | `void * CAIStateGroup_BalverineJumpAtFleeingEnemy_CompositeScalarDeletingDestructor(void...` | `void * CAIStateGroup_BalverineJumpAtFleeingEnemy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009006C1 | `void * CAIStateGroup_JackDragon_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_JackDragon::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009008E9 | `void * CAIStateGroup_BriarRose_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * CAIStateGroup_BriarRose::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900937 | `void * CAIStateGroup_BriarRoseWillUse_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_BriarRoseWillUse::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900ADB | `void * CAIStateGroup_MinionReactToTrespassing_CompositeScalarDeletingDestructor(void *,...` | `void * CAIStateGroup_MinionReactToTrespassing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900E42 | `int CAIStateGroup_CreatureRangedCombat2_Methods::GetStateGroupType(void)` | `EAIStateGroupType CAIStateGroup_CreatureRangedCombat2::GetStateGroupType(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900E46 | `void * CAIStateGroup_CreatureRangedCombat2_CompositeScalarDeletingDestructor(void *, in...` | `void * CAIStateGroup_CreatureRangedCombat2::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900F27 | `void * CAIStateGroup_RangedCombatUsePreferredFirePoint_ScalarDeletingDestructor(void *,...` | `void * CAIStateGroup_RangedCombatUsePreferredFirePoint::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900F86 | `void * CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets_CompositeScalarDeletingD...` | `void * CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900FD4 | `void * CAIStateGroup_ReactToDeadLeader_CompositeScalarDeletingDestructor(void *, int, u...` | `void * CAIStateGroup_ReactToDeadLeader::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090124E | `void * CAIStateGroup_BanditKingCharge_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CAIStateGroup_BanditKingCharge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090129C | `void * CAIStateGroup_BanditKingLunge_CompositeScalarDeletingDestructor(void *, int, uns...` | `void * CAIStateGroup_BanditKingLunge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009012EA | `void * CAIStateGroup_BanditKingThrowWeapons_CompositeScalarDeletingDestructor(void *, i...` | `void * CAIStateGroup_BanditKingThrowWeapons::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901386 | `void * CAIStateGroup_IceTrollPoundGroundAttack_CompositeScalarDeletingDestructor(void *...` | `void * CAIStateGroup_IceTrollPoundGroundAttack::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009013D4 | `void * CAIStateGroup_IceTrollIcicleAssault_CompositeScalarDeletingDestructor(void *, in...` | `void * CAIStateGroup_IceTrollIcicleAssault::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009014B4 | `void * CAIStateGroup_MinionFollowThing_CompositeScalarDeletingDestructor(void *, int, u...` | `void * CAIStateGroup_MinionFollowThing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009018F3 | `void * CAIStateGroup_Thunder_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_Thunder::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090190F | `CAggregate_0090190f::~CAggregate_0090190f(void)` | `CAIStateGroup_Thunder::~CAIStateGroup_Thunder(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901EAD | `void * CAIStateGroup_SummonerSummon_CompositeScalarDeletingDestructor(void *, int, unsi...` | `void * CAIStateGroup_SummonerSummon::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00903249 | `void * CAIStateGroup_JackOfBladesStage1_ScalarDeletingDestructor(void *, int, unsigned ...` | `void * CAIStateGroup_JackOfBladesStage1::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00903265 | `CAggregate_00903265::~CAggregate_00903265(void)` | `CAIStateGroup_JackOfBladesStage1::~CAIStateGroup_JackOfBladesStage1(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00903296 | `void * CAIStateGroup_JackOfBladesStage2_CompositeScalarDeletingDestructor(void *, int, ...` | `void * CAIStateGroup_JackOfBladesStage2::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090343A | `void * CAIStateGroup_ScorpionKing_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_ScorpionKing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00903456 | `CAggregate_00903456::~CAggregate_00903456(void)` | `CAIStateGroup_ScorpionKing::~CAIStateGroup_ScorpionKing(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0091E970 | `void CAIStateGroup_CreatureRangedCombat2_Methods::InitStateGroup(CWorld const &, CThing...` | `void CAIStateGroup_CreatureRangedCombat2::InitStateGroup(CWorld const &, CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0094B730 | `bool C0094b730::M(void)` | `bool CAIStateGroup_SitInPub::IsPubTime(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00958720 | `bool CAIStateGroup_MinionReactToTrespassing_Methods::IsRunnable(void)` | `bool CAIStateGroup_MinionReactToTrespassing::IsRunnable(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004406D0 | `std::vector<CIntelligentPointer<CThing>>::~vector<CIntelligentPointer<CThing>>(void)` | 0x00903456 |
| 0x00903046 | `CAIStateGroup_JackOfBladesBase::~CAIStateGroup_JackOfBladesBase(void)` | 0x00903265 |
| 0x009580E0 | `bool CAIStateGroup_MinionReactToTrespassing::IsStillRunnable(bool)` | 0x00958720 |
| 0x00A01C10 | `CBaseIntelligentPointer::~CBaseIntelligentPointer(void)` | 0x0090190F |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00903216 /O2 /Oy /W3 /Os -> /O2 /Oy /W3.

**Not a plain rename.** 48 of the rows wrote their class as a small local model, so the class table in the object had fewer slots than in Fable.exe. Now each class has one file: the one of its `Alloc` function, on the shared header. The rows of the constructor and of the deleting destructor include it and have no code of their own. A call through a missing slot would read the bytes behind the table. The kit has 81 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01231C4C | `CIntelligentPointer<CThingPlayerCreature>` | 1 | 1 | 0 | 1 | 0 | 12 rows |
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 0x00900F5E 0x00900F86 0x0090107A 0x0090109E 0x00902A5E 0x00902A8A |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 38 rows |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 32 rows |
| 0x0123E7E0 | `CIntelligentPointer<CThingAICreature>` | 1 | - | - | 1 | 0 | 0x009006C1 0x0090269C |
| 0x0128BF04 | `CAIStateGroup_SitInPub` | 16 | 1 | 1 | 16 | 0 | 0x009001F2 0x0090021B 0x0090259B |
| 0x0128C080 | `CAIStateGroup_FollowPlayer` | 14 | 1 | 1 | 14 | 0 | 0x00900412 0x0090043A 0x00902644 |
| 0x0128C0F8 | `CAIStateGroup_BalverineJumpAtFleeingEnemy` | 14 | 1 | 1 | 14 | 0 | 0x0090054E 0x00900576 0x00902670 |
| 0x0128C170 | `CAIStateGroup_JackDragon` | 14 | - | - | 14 | 0 | 0x009006C1 0x0090269C |
| 0x0128C38C | `CAIStateGroup_BriarRose` | 14 | 1 | 1 | 14 | 0 | 0x009008C1 0x009008E9 0x009027E3 |
| 0x0128C3C8 | `CAIStateGroup_BriarRoseWillUse` | 14 | 1 | 1 | 14 | 0 | 0x0090090F 0x00900937 0x009027F9 |
| 0x0128C51C | `CAIStateGroup_MinionReactToTrespassing` | 14 | 1 | 1 | 14 | 0 | 0x00900AB7 0x00900ADB 0x009028B7 |
| 0x0128C814 | `CAIStateGroup_CreatureRangedCombat2` | 14 | 1 | 1 | 14 | 0 | 0x00900E1E 0x00900E46 0x00902A32 |
| 0x0128C854 | `CAIStateGroup_RangedCombatUsePreferredFirePoint` | 15 | 1 | 1 | 15 | 0 | 0x00900EEC 0x00900F27 0x00902A48 |
| 0x0128C894 | `CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets` | 14 | 1 | 1 | 14 | 0 | 0x00900F5E 0x00900F86 0x00902A5E |
| 0x0128C8D0 | `CAIStateGroup_ReactToDeadLeader` | 14 | 1 | 1 | 14 | 0 | 0x00900FAC 0x00900FD4 0x00902A74 |
| 0x0128C90C | `CAIStateGroup_CreatureSeekEnemyUnderground` | 14 | 1, 14 | 1, 3 | 14 | 0 | 0x0090107A 0x0090109E 0x00902A8A |
| 0x0128CA38 | `CAIStateGroup_BanditKingCharge` | 14 | 1 | 1 | 14 | 0 | 0x00901226 0x0090124E 0x00902AF0 |
| 0x0128CA74 | `CAIStateGroup_BanditKingLunge` | 14 | 1 | 1 | 14 | 0 | 0x00901274 0x0090129C 0x00902B06 |
| 0x0128CAB0 | `CAIStateGroup_BanditKingThrowWeapons` | 14 | 1 | 1 | 14 | 0 | 0x009012C2 0x009012EA 0x00902B1C |
| 0x0128CB28 | `CAIStateGroup_IceTrollPoundGroundAttack` | 14 | 1 | 1 | 14 | 0 | 0x0090135E 0x00901386 0x00902B48 |
| 0x0128CB64 | `CAIStateGroup_IceTrollIcicleAssault` | 14 | 1 | 1 | 14 | 0 | 0x009013AC 0x009013D4 0x00902B5E |
| 0x0128CC24 | `CAIStateGroup_MinionFollowThing` | 14 | 1 | 1 | 14 | 0 | 0x0090148C 0x009014B4 0x00902BB8 |
| 0x0128CE2C | `CAIStateGroup_Thunder` | 15 | 1 | 1 | 15 | 0 | 0x009018B8 0x009018F3 0x00902C3F |
| 0x0128CF44 | `CAIStateGroup_ScreamerPursueTarget` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x00901A89 0x00901AAD 0x00902CED |
| 0x0128CF80 | `CAIStateGroup_SummonerSummon` | 14 | 1 | 1 | 14 | 0 | 0x00901E85 0x00901EAD 0x00902D5B |
| 0x0128D384 | `CAIStateGroup_JackOfBladesBase` | 15 | - | - | 15 | 0 | 0x00903095 0x00903216 0x00903249 0x00903280 0x00903296 0x009034D9 |
| 0x0128D3C4 | `CAIStateGroup_JackOfBladesStage2` | 15 | 1 | 1 | 15 | 0 | 0x00903095 0x00903280 0x00903296 |
| 0x0128D5B0 | `CAIStateGroup_ScorpionKing` | 14 | 1 | 1 | 14 | 0 | 0x00903177 0x00903424 0x0090343A |
| 0x0128D6B4 | `CAIStateGroup_JackOfBladesStage1` | 15 | 1 | 0 | 15 | 0 | 0x00903216 0x00903249 0x009034D9 |

**Renamed homes.** 30 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00900216 | `_CAIStateGroup_SitInPub_IsStateGroupStillValid` | `?IsStateGroupStillValid@CAIStateGroup_SitInPub@@MBE_NXZ` |
| 0x0090021B | `?CAIStateGroup_SitInPub_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SitInPub@@UAEPAXI@Z` |
| 0x0090043A | `?CAIStateGroup_FollowPlayer_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_FollowPlayer@@UAEPAXI@Z` |
| 0x00900576 | `?CAIStateGroup_BalverineJumpAtFleeingEnemy_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BalverineJumpAtFleeingEnemy@@UAEPAXI@Z` |
| 0x009006C1 | `?CAIStateGroup_JackDragon_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_JackDragon@@UAEPAXI@Z` |
| 0x009008E9 | `?CAIStateGroup_BriarRose_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BriarRose@@UAEPAXI@Z` |
| 0x00900937 | `?CAIStateGroup_BriarRoseWillUse_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BriarRoseWillUse@@UAEPAXI@Z` |
| 0x00900ADB | `?CAIStateGroup_MinionReactToTrespassing_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionReactToTrespassing@@UAEPAXI@Z` |
| 0x00900E42 | `?GetStateGroupType@CAIStateGroup_CreatureRangedCombat2_Methods@@QAEHXZ` | `?GetStateGroupType@CAIStateGroup_CreatureRangedCombat2@@MBE?AW4EAIStateGroupType@@XZ` |
| 0x00900E46 | `?CAIStateGroup_CreatureRangedCombat2_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureRangedCombat2@@UAEPAXI@Z` |
| 0x00900F27 | `?CAIStateGroup_RangedCombatUsePreferredFirePoint_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_RangedCombatUsePreferredFirePoint@@UAEPAXI@Z` |
| 0x00900F86 | `?CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureRangedCombatFireAtSpecificTargets@@UAEPAXI@Z` |
| 0x00900FD4 | `?CAIStateGroup_ReactToDeadLeader_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ReactToDeadLeader@@UAEPAXI@Z` |
| 0x0090124E | `?CAIStateGroup_BanditKingCharge_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BanditKingCharge@@UAEPAXI@Z` |
| 0x0090129C | `?CAIStateGroup_BanditKingLunge_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BanditKingLunge@@UAEPAXI@Z` |
| 0x009012EA | `?CAIStateGroup_BanditKingThrowWeapons_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BanditKingThrowWeapons@@UAEPAXI@Z` |
| 0x00901386 | `?CAIStateGroup_IceTrollPoundGroundAttack_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_IceTrollPoundGroundAttack@@UAEPAXI@Z` |
| 0x009013D4 | `?CAIStateGroup_IceTrollIcicleAssault_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_IceTrollIcicleAssault@@UAEPAXI@Z` |
| 0x009014B4 | `?CAIStateGroup_MinionFollowThing_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionFollowThing@@UAEPAXI@Z` |
| 0x009018F3 | `?CAIStateGroup_Thunder_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_Thunder@@UAEPAXI@Z` |
| 0x00901EAD | `?CAIStateGroup_SummonerSummon_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SummonerSummon@@UAEPAXI@Z` |
| 0x00903249 | `?CAIStateGroup_JackOfBladesStage1_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_JackOfBladesStage1@@UAEPAXI@Z` |
| 0x00903296 | `?CAIStateGroup_JackOfBladesStage2_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_JackOfBladesStage2@@UAEPAXI@Z` |
| 0x0090343A | `?CAIStateGroup_ScorpionKing_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ScorpionKing@@UAEPAXI@Z` |
| 0x0091E970 | `?InitStateGroup@CAIStateGroup_CreatureRangedCombat2_Methods@@QAEXABVCWorld@@AAVCThingAICreature@@@Z` | `?InitStateGroup@CAIStateGroup_CreatureRangedCombat2@@MAEXABVCWorld@@AAVCThingAICreature@@@Z` |
| 0x0094B730 | `?M@C0094b730@@QAE_NXZ` | `?IsPubTime@CAIStateGroup_SitInPub@@ABE_NXZ` |
| 0x00958720 | `?IsRunnable@CAIStateGroup_MinionReactToTrespassing_Methods@@QAE_NXZ` | `?IsRunnable@CAIStateGroup_MinionReactToTrespassing@@UAE_NXZ` |
| 0x0090190F | `??1CAggregate_0090190f@@QAE@XZ` | `??1CAIStateGroup_Thunder@@UAE@XZ` |
| 0x00903265 | `??1CAggregate_00903265@@QAE@XZ` | `??1CAIStateGroup_JackOfBladesStage1@@UAE@XZ` |
| 0x00903456 | `??1CAggregate_00903456@@QAE@XZ` | `??1CAIStateGroup_ScorpionKing@@UAE@XZ` |

**Deleting destructors.** 24 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0090021B 0x0090043A 0x00900576 0x009006C1 0x009008E9 0x00900937 0x00900ADB 0x00900E46 0x00900F27 0x00900F86 0x00900FD4 0x0090109E 0x0090124E 0x0090129C 0x009012EA 0x00901386 0x009013D4 0x009014B4 0x009018F3 0x00901AAD 0x00901EAD 0x00903249 0x00903296 0x0090343A. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x009001F2 | CAIStateGroup_SitInPub CAIStateGroup_UsesSeat | none |
| 0x00900412 | CAIStateGroup_FollowPlayer | none |
| 0x0090043A | CAIStateGroupBase | none |
| 0x0090054E | CAIStateGroup_BalverineJumpAtFleeingEnemy | none |
| 0x00900576 | CAIStateGroupBase | none |
| 0x00900647 | CAIStateGroupBase CAIStateGroup_JackDragon | none |
| 0x009008C1 | CAIStateGroup_BriarRose | none |
| 0x009008E9 | CAIStateGroupBase | none |
| 0x0090090F | CAIStateGroup_BriarRoseWillUse | none |
| 0x00900937 | CAIStateGroupBase | none |
| 0x00900AB7 | CAIStateGroup_MinionReactToTrespassing | none |
| 0x00900ADB | CAIStateGroupBase | none |
| 0x00900E1E | CAIStateGroup_CreatureRangedCombat2 | none |
| 0x00900E42 | CAIStateGroup_CreatureRangedCombat2_Methods | none |
| 0x00900E46 | CAIStateGroupBase | none |
| 0x00900EEC | CAIStateGroupBase CAIStateGroup_RangedCombatUsePreferredFirePoint | none |
| 0x00900F5E | CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets | none |
| 0x00900F86 | CAIStateGroupBase | none |
| 0x00900FAC | CAIStateGroup_ReactToDeadLeader | none |
| 0x00900FD4 | CAIStateGroupBase | none |
| 0x0090107A | CAIStateGroup_CreatureIdleUnderground CAIStateGroup_CreatureSeekEnemyUnderground | none |
| 0x00901226 | CAIStateGroup_BanditKingCharge | none |
| 0x0090124E | CAIStateGroupBase | none |
| 0x00901274 | CAIStateGroup_BanditKingLunge | none |
| 0x0090129C | CAIStateGroupBase | none |
| 0x009012C2 | CAIStateGroup_BanditKingThrowWeapons | none |
| 0x009012EA | CAIStateGroupBase | none |
| 0x0090135E | CAIStateGroup_IceTrollPoundGroundAttack | none |
| 0x00901386 | CAIStateGroupBase | none |
| 0x009013AC | CAIStateGroup_IceTrollIcicleAssault | none |
| 0x009013D4 | CAIStateGroupBase | none |
| 0x0090148C | CAIStateGroup_MinionFollowThing | none |
| 0x009014B4 | CAIStateGroupBase | none |
| 0x009018B8 | CAIStateGroupBase CAIStateGroup_Thunder | none |
| 0x0090190F | CAIStateGroupBase CAggregate_0090190f CMember_00a01c10 | none |
| 0x00901A89 | CAIStateGroup_ScreamerPursueTarget | none |
| 0x00901E85 | CAIStateGroup_SummonerSummon | none |
| 0x00901EAD | CAIStateGroupBase | none |
| 0x00902FE8 | CAIStateGroupBase CAIStateGroup_JackOfBladesBase CRetailVector | none |
| 0x00903095 | CAIStateGroup_JackOfBladesBase CAIStateGroup_JackOfBladesStage2 | none |
| 0x00903177 | CAIStateGroupBase CAIStateGroup_ScorpionKing _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00903216 | CAIStateGroupBase CAIStateGroup_JackOfBladesBase CAIStateGroup_JackOfBladesStage1 CAIStateGroup_WorkBase CBaseIntelligentPointer CCharString CIntelligentPointer | none |
| 0x00903265 | CAggregate_00903265 CMember_00903046 | none |
| 0x00903296 | CAIStateGroup_JackOfBladesBase | none |
| 0x00903456 | CAIStateGroupBase CAggregate_00903456 CMember_004406d0 | none |
| 0x0091E970 | CAIStateGroup_CreatureRangedCombat2_Methods | none |
| 0x0094B730 | C0094b730 | none |
| 0x00958720 | CAIStateGroup_MinionReactToTrespassing_Methods | none |

**New headers** (one class each):

- engine/CIntelligentPointer_SpeedDeletingDtor.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroup_BalverineJumpAtFleeingEnemy.h | FABLE_RETAIL_CAISTATEGROUP_BALVERINEJUMPATFLEEINGENEMY_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902670 |
| engine/CAIStateGroup_BanditKingCharge.h | FABLE_RETAIL_CAISTATEGROUP_BANDITKINGCHARGE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `Player` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902AF0 |
| engine/CAIStateGroup_BanditKingLunge.h | FABLE_RETAIL_CAISTATEGROUP_BANDITKINGLUNGE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902B06 |
| engine/CAIStateGroup_BanditKingThrowWeapons.h | FABLE_RETAIL_CAISTATEGROUP_BANDITKINGTHROWWEAPONS_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902B1C |
| engine/CAIStateGroup_BriarRose.h | FABLE_RETAIL_CAISTATEGROUP_BRIARROSE_IMPLICIT_CTOR | takes the declarations of the constructor, the destructor, the copy constructor and `operator=` away (rule R1); all of them compiler-generated in both PDBs | 0x009027E3 |
| engine/CAIStateGroup_BriarRoseWillUse.h | FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009027F9 |
| engine/CAIStateGroup_BriarRoseWillUse.h | FABLE_RETAIL_CAISTATEGROUP_BRIARROSEWILLUSE_OVERRIDES | the own virtual functions `OnActivate` (slot 2, 0x00956D90), `Cleanup` (slot 9, 0x00956E00), `IsRunnable` (slot 11, 0x00956CE0); declarations only | 0x009027F9 |
| engine/CAIStateGroup_CreatureRangedCombat2.h | FABLE_RETAIL_CAISTATEGROUP_CREATURERANGEDCOMBAT2_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902A32 |
| engine/CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets.h | FABLE_RETAIL_CAISTATEGROUP_CREATURERANGEDCOMBATFIREATSPECIFICTARGETS_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902A5E |
| engine/CAIStateGroup_CreatureSeekEnemyUnderground.h | FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902A8A |
| engine/CAIStateGroup_CreatureSeekEnemyUnderground.h | FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_OVERRIDES | the own virtual functions `OnActivate` (slot 2, 0x00920990), `OnReplace` (slot 10, 0x00920DC0), `IsRunnable` (slot 11, 0x009207A0); declarations only | 0x00902A8A |
| engine/CAIStateGroup_FollowPlayer.h | FABLE_RETAIL_CAISTATEGROUP_FOLLOWPLAYER_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `Player` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902644 |
| engine/CAIStateGroup_FollowPlayer.h | FABLE_RETAIL_CAISTATEGROUP_FOLLOWPLAYER_OVERRIDES | the own virtual functions `IsRunnable` (slot 11, 0x0094EF90); declarations only | 0x00902644 |
| engine/CAIStateGroup_IceTrollIcicleAssault.h | FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEASSAULT_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PTarget` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902B5E |
| engine/CAIStateGroup_IceTrollPoundGroundAttack.h | FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PTarget` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902B48 |
| engine/CAIStateGroup_JackDragon.h | FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_IMPLICIT_CTOR | takes the declarations of the constructor and the destructor away (rule R1); both compiler-generated in both PDBs | 0x0090269C |
| engine/CAIStateGroup_JackOfBladesBase.h | FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE_CTOR_INLINE | the empty body of the constructor 0x00902FE8 in the class; both PDBs mark it as compiler-generated, and the class has no `Alloc` factory | 0x00902FE8 |
| engine/CAIStateGroup_JackOfBladesStage1.h | FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009034D9 |
| engine/CAIStateGroup_JackOfBladesStage1.h | FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_OVERRIDES | the own virtual functions `IsRunnable` (slot 11, 0x00972280); declarations only | 0x009034D9 |
| engine/CAIStateGroup_JackOfBladesStage2.h | FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE2_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00903280 |
| engine/CAIStateGroup_JackOfBladesStage2.h | FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE2_OVERRIDES | the own virtual functions `Cleanup` (slot 9, 0x00972590), `IsRunnable` (slot 11, 0x009723D0), `SetupArena` (slot 14, 0x00972F30); declarations only | 0x00903280 |
| engine/CAIStateGroup_MinionFollowThing.h | FABLE_RETAIL_CAISTATEGROUP_MINIONFOLLOWTHING_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902BB8 |
| engine/CAIStateGroup_MinionReactToTrespassing.h | FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOTRESPASSING_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009028B7 |
| engine/CAIStateGroup_MinionReactToTrespassing.h | FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOTRESPASSING_OVERRIDES | the own virtual functions `Initialise` (slot 1, 0x009580D0), `OnActivate` (slot 2, 0x00958210), `Cleanup` (slot 9, 0x00958270), `IsRunnable` (slot 11, 0x00958720); declarations only | 0x009028B7 0x00958720 |
| engine/CAIStateGroup_RangedCombatUsePreferredFirePoint.h | FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PEnemy`, `PFirePoint` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902A48 |
| engine/CAIStateGroup_ReactToDeadLeader.h | FABLE_RETAIL_CAISTATEGROUP_REACTTODEADLEADER_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PEnemy` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902A74 |
| engine/CAIStateGroup_ScorpionKing.h | FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00903424 |
| engine/CAIStateGroup_ScreamerPursueTarget.h | FABLE_RETAIL_CAISTATEGROUP_SCREAMERPURSUETARGET_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902CED |
| engine/CAIStateGroup_SitInPub.h | FABLE_RETAIL_CAISTATEGROUP_SITINPUB_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x0090259B |
| engine/CAIStateGroup_SummonerSummon.h | FABLE_RETAIL_CAISTATEGROUP_SUMMONERSUMMON_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PTarget` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902D5B |
| engine/CAIStateGroup_Thunder.h | FABLE_RETAIL_CAISTATEGROUP_THUNDER_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1), and gives `PArenaCentre`, `PTargetThing` its own type `CIntelligentPointer<...>`; same offset and size | 0x00902C3F |

**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor's own row is a thin row of it. All 24 constructors of this kit fulfil it. No `Alloc` here expands the constructor, each one jumps to it: the proof is the two flags alone. They were read from the class records (type streams) of both PDBs.

| Constructor | Class | Ego_r.pdb | FableWin.pdb | `Alloc` row, jumps to the constructor | Class table | Slot 0 |
|---|---|---|---|---|---|---|
| 0x009001F2 | `CAIStateGroup_SitInPub` | compiler-generated | compiler-generated | 0x0090259B | 0x0128BF04 | 0x0090021B |
| 0x00900412 | `CAIStateGroup_FollowPlayer` | compiler-generated | compiler-generated | 0x00902644 | 0x0128C080 | 0x0090043A |
| 0x0090054E | `CAIStateGroup_BalverineJumpAtFleeingEnemy` | compiler-generated | compiler-generated | 0x00902670 | 0x0128C0F8 | 0x00900576 |
| 0x00900647 | `CAIStateGroup_JackDragon` | compiler-generated | compiler-generated | 0x0090269C | 0x0128C170 | 0x009006C1 |
| 0x009008C1 | `CAIStateGroup_BriarRose` | compiler-generated | compiler-generated | 0x009027E3 | 0x0128C38C | 0x009008E9 |
| 0x0090090F | `CAIStateGroup_BriarRoseWillUse` | compiler-generated | compiler-generated | 0x009027F9 | 0x0128C3C8 | 0x00900937 |
| 0x00900AB7 | `CAIStateGroup_MinionReactToTrespassing` | compiler-generated | compiler-generated | 0x009028B7 | 0x0128C51C | 0x00900ADB |
| 0x00900E1E | `CAIStateGroup_CreatureRangedCombat2` | compiler-generated | compiler-generated | 0x00902A32 | 0x0128C814 | 0x00900E46 |
| 0x00900EEC | `CAIStateGroup_RangedCombatUsePreferredFirePoint` | compiler-generated | compiler-generated | 0x00902A48 | 0x0128C854 | 0x00900F27 |
| 0x00900F5E | `CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets` | compiler-generated | compiler-generated | 0x00902A5E | 0x0128C894 | 0x00900F86 |
| 0x00900FAC | `CAIStateGroup_ReactToDeadLeader` | compiler-generated | compiler-generated | 0x00902A74 | 0x0128C8D0 | 0x00900FD4 |
| 0x0090107A | `CAIStateGroup_CreatureSeekEnemyUnderground` | compiler-generated | compiler-generated | 0x00902A8A | 0x0128C90C | 0x0090109E |
| 0x00901226 | `CAIStateGroup_BanditKingCharge` | compiler-generated | compiler-generated | 0x00902AF0 | 0x0128CA38 | 0x0090124E |
| 0x00901274 | `CAIStateGroup_BanditKingLunge` | compiler-generated | compiler-generated | 0x00902B06 | 0x0128CA74 | 0x0090129C |
| 0x009012C2 | `CAIStateGroup_BanditKingThrowWeapons` | compiler-generated | compiler-generated | 0x00902B1C | 0x0128CAB0 | 0x009012EA |
| 0x0090135E | `CAIStateGroup_IceTrollPoundGroundAttack` | compiler-generated | compiler-generated | 0x00902B48 | 0x0128CB28 | 0x00901386 |
| 0x009013AC | `CAIStateGroup_IceTrollIcicleAssault` | compiler-generated | compiler-generated | 0x00902B5E | 0x0128CB64 | 0x009013D4 |
| 0x0090148C | `CAIStateGroup_MinionFollowThing` | compiler-generated | compiler-generated | 0x00902BB8 | 0x0128CC24 | 0x009014B4 |
| 0x009018B8 | `CAIStateGroup_Thunder` | compiler-generated | compiler-generated | 0x00902C3F | 0x0128CE2C | 0x009018F3 |
| 0x00901A89 | `CAIStateGroup_ScreamerPursueTarget` | compiler-generated | compiler-generated | 0x00902CED | 0x0128CF44 | 0x00901AAD |
| 0x00901E85 | `CAIStateGroup_SummonerSummon` | compiler-generated | compiler-generated | 0x00902D5B | 0x0128CF80 | 0x00901EAD |
| 0x00903095 | `CAIStateGroup_JackOfBladesStage2` | compiler-generated | compiler-generated | 0x00903280 | 0x0128D3C4 | 0x00903296 |
| 0x00903177 | `CAIStateGroup_ScorpionKing` | compiler-generated | compiler-generated | 0x00903424 | 0x0128D5B0 | 0x0090343A |
| 0x00903216 | `CAIStateGroup_JackOfBladesStage1` | compiler-generated | compiler-generated | 0x009034D9 | 0x0128D6B4 | 0x00903249 |

**24 class headers get one switch each, off by default.** The headers declare the constructor; the switch takes the declaration away for the `Alloc` row and the rows that include it. No header line outside a switch changes. 10 members that the headers hold as raw bytes get their PDB type behind the same switch, because the implicit constructor has to construct them: `CAIStateGroup_FollowPlayer::Player`, `CAIStateGroup_RangedCombatUsePreferredFirePoint::PEnemy`, `CAIStateGroup_RangedCombatUsePreferredFirePoint::PFirePoint`, `CAIStateGroup_ReactToDeadLeader::PEnemy`, `CAIStateGroup_BanditKingCharge::Player`, `CAIStateGroup_IceTrollPoundGroundAttack::PTarget`, `CAIStateGroup_IceTrollIcicleAssault::PTarget`, `CAIStateGroup_Thunder::PArenaCentre`, `CAIStateGroup_Thunder::PTargetThing`, `CAIStateGroup_SummonerSummon::PTarget`.

**22 deleting destructors get their names.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function; where no PDB lists it, the class name comes from the RTTI of the table.

**The own virtual functions of the classes.** 6 headers left some of them out, so the table held the base class's function in these slots. They are declared now behind a switch, with the names and the access of the PDBs, which are the names of their homes. 8 homes had a stand-in name and get theirs: 0x00900216 0x00900E42 0x0091E970 0x0094B730 0x00958720 0x0090190F 0x00903265 0x00903456. They stand on the shared headers now, in place of a stand-in function or class; nothing calls them but the class tables, except 0x0094B730, which 0x00900216 jumps to.

**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>`, `<const CThing>`, `<CThingBuilding>`, `<CThingPlayerCreature>` and `<const CThingPlayerCreature>` are speed-mode code; the `Alloc` files are size-mode code. 19 files name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in their objects equals the home. **The header is new.** It is the counterpart of engine/CIntelligentPointer_SizeDeletingDtor.h: the compiler gives a deleting destructor of this template the mode that stands behind the specialized default constructor, and without the header the copies in these files would be size-mode code and differ from the homes (0x004A9710 for `CThing`, 0x0048A4F0 for `const CThing`). It emits nothing for a file that does not name an item type. Rows that include it: 0x0090259B 0x00902644 0x0090269C 0x009027F9 0x009028B7 0x00902A48 0x00902A5E 0x00902A8A 0x00902AF0 0x00902B06 0x00902B1C 0x00902B48 0x00902B5E 0x00902C3F 0x00902CED 0x00902D5B 0x00903280 0x00903424 0x009034D9. The `Alloc` functions themselves are unchanged, byte for byte.

**Section alignment.** 25 rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. None of the addresses is a multiple of 16.

**Tables that leave a row (`VT_GONE.tsv`).** Three deleting destructors and constructors had local models of their base classes and so wrote their tables: 0x0090109E and 0x00901AAD those of `CAIStateGroupBase`, `CBaseClass` and `CBaseIntelligentPointer`, 0x0090107A that of `CAIStateGroup_CreatureIdleUnderground`. The `Alloc` files call the base constructor instead. The tables are written whole by these rows: `CAIStateGroupBase` by 0x00900B65, `CBaseClass` by 0x0099A2E0, `CBaseIntelligentPointer` by 0x00A01C50, `CAIStateGroup_CreatureIdleUnderground` by 0x0090103A.

**One constructor of a class without an `Alloc` factory.** 0x00902FE8 `CAIStateGroup_JackOfBladesBase::CAIStateGroup_JackOfBladesBase()` is the base constructor of the two JackOfBlades stages of this kit. Both PDBs mark it as compiler-generated. The class has no `Alloc`, so its body is written, in the class and behind `FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE_CTOR_INLINE`; it is on the MAY list. The calls in Fable.exe: 0x00903099, 0x009030BC, 0x0090321B, 0x009032CD. Table 0x0128D384, 15 slots, slot 12 pure.

**`~vector<CIntelligentPointer<CThing> >` is a call of its home 0x004406D0.** Three size-mode files, the `Alloc` rows 0x00903280, 0x00903424 and 0x009034D9, wrote a size-mode copy of this destructor, and the home is speed-mode code. They now set `FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE`. This is a switch that stlport/fable_containers.h already has at HEAD; the kit does not change that header, and there is no specialization.
   - What the switch does: `~vector();` stands as a declaration in place of the same function with its body. No other member of `vector` stands in that branch, so none changes.
   - What Fable.exe does: `CAIStateGroup_JackOfBladesBase::~CAIStateGroup_JackOfBladesBase()` 0x00903046 calls 0x004406D0 at 0x0090304C and 0x00903054, for `Pillars` and `PillarMarkers`. `CAIStateGroup_ScorpionKing::~CAIStateGroup_ScorpionKing()` 0x00903456 calls it at 0x00903464, for `TrapThings` (+0x1C).
   - Effect: the object of each file refers to the home and holds no copy. The nine rows whose objects held the copy are the three files and the six rows that include them.

**Three destructors that only rows of this kit call.** 0x0090190F `CAIStateGroup_Thunder::~CAIStateGroup_Thunder()`, 0x00903265 `CAIStateGroup_JackOfBladesStage1::~CAIStateGroup_JackOfBladesStage1()` and 0x00903456 `CAIStateGroup_ScorpionKing::~CAIStateGroup_ScorpionKing()` were landed as `CAggregate_<address>` with local structs. Their only callers are the deleting destructors 0x009018F3, 0x00903249 and 0x0090343A, which now call them by the PDB name, so the homes take that name in the same kit. Both PDBs mark all three as compiler-generated; the classes declare none. The rows are thin rows of the `Alloc` files, whose objects write the functions. 0x0094B730 `CAIStateGroup_SitInPub::IsPubTime` also gets its name in the catalog (`ORACLE_EDITS.tsv`).

**One compiler flag (`CATALOG_EDITS.tsv`).** 0x00903216 `CAIStateGroup_JackOfBladesStage1::CAIStateGroup_JackOfBladesStage1()` had `/Os` as its own flag. It now includes the file of `Alloc` 0x009034D9, which switches to size mode itself, so the flag goes and both compile alike. With the flag the deleting destructor of `CIntelligentPointer<CThing>` in its object was compiled for size and differed from its home 0x004A9710; without it the copy equals the home. The own function has the same bytes in both cases.

**Four landed rows run with the kit.** 0x009006DD and 0x00900F43 are thin rows of files that the kit changes (0x009006C1, 0x00900F27). 0x0094B720 and 0x0094B8B0 include engine/CAIStateGroup_SitInPub.h: the switch there adds two lines, and the size assertion below it takes its helper name from the line number. No text of the four rows changes, and all four keep Fable.exe's bytes. So the checks below count 85 rows, not 81.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Notes on the local model of a row went together with the model.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x009001F2, 0x00900412, 0x0090054E, 0x00900647, 0x009008C1, 0x0090090F, 0x00900AB7, 0x00900E1E, 0x00900EEC, 0x00900F5E, 0x00900FAC, 0x0090107A, 0x0090109E, 0x00901226, 0x00901274, 0x009012C2, 0x0090135E, 0x009013AC, 0x0090148C, 0x009018B8, 0x00901A89, 0x00901AAD, 0x00901E85, 0x00902FE8, 0x00903095, 0x00903177, 0x00903216.
- Slot names against the homes: all 1291 slots of the 30 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 85 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004406D0: 0x004E4045, 0x00902F71, 0x0090348F; 0x00A01C10: 18 rows.
State groups with a derived class in the same source file, groups without an `Alloc` factory and the constructors that the PDBs mark as written follow in C_AISTATE_5. The three rows of `CAIStateGroup_IceTrollIcicleAttack` (0x00901310 0x00901338 0x00902B32) come in C_AISTATE_2.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 85.
- Behaviour tests (`logs/kit_tests.log`): 85 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 85 rows pass, 0 stop.
- Call targets (step 4c): C_AISTATE_4: 269 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_AISTATE_4: 85 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 85 row objects, 0 clashes; 79 new self names, 10 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 9.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_AISTATE_4 renamed homes 78 call sites 27 groups to look at 0
- Local classes (`local_models.py`): 81 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 285 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 50 homes, 0x009001F2, 0x0090021B, 0x00900412, 0x0090043A, 0x0090054E, 0x00900576, 0x00900647, 0x009006C1, 0x009008C1, 0x009008E9, 0x0090090F, 0x00900937, 0x00900AB7, 0x00900ADB, 0x00900E1E, 0x00900E46, 0x00900EEC, 0x00900F27, 0x00900F5E, 0x00900F86, 0x00900FAC, 0x00900FD4, 0x0090107A, 0x00901226, 0x0090124E, 0x00901274, 0x0090129C, 0x009012C2, 0x009012EA, 0x0090135E, 0x00901386, 0x009013AC, 0x009013D4, 0x0090148C, 0x009014B4, 0x009018B8, 0x009018F3, 0x0090190F, 0x00901A89, 0x00901E85, 0x00901EAD, 0x00902FE8, 0x00903095, 0x00903177, 0x00903216, 0x00903249, 0x00903265, 0x00903296, 0x0090343A, 0x00903456, go from strong to pick-any: 22 deleting destructors, 28 with the reason in HOME_CHANGE.tsv (0x009001F2, 0x00900412, 0x0090054E, 0x00900647, 0x009008C1, 0x0090090F, 0x00900AB7, 0x00900E1E, 0x00900EEC, 0x00900F5E, 0x00900FAC, 0x0090107A, 0x00901226, 0x00901274, 0x009012C2, 0x0090135E, 0x009013AC, 0x0090148C, 0x009018B8, 0x0090190F, 0x00901A89, 0x00901E85, 0x00902FE8, 0x00903095, 0x00903177, 0x00903216, 0x00903265, 0x00903456).
- Full gate, all steps, on this stage: GATES_PASS on 92ef4f08f3 (`logs/land_check.log`).

## Landing

- Queue subject: land: constructors, class tables and deleting destructors of 24 more AI state groups come from their Alloc files, 81 rows
- Body: The default constructors of 24 AI state groups are compiler-generated in both PDBs, so their classes no longer declare one (rule R1). The object of each class's Alloc function writes the constructor, the class table with all slots of Fable.exe and the deleting destructor in slot 0; the rows of these two functions include that file.
