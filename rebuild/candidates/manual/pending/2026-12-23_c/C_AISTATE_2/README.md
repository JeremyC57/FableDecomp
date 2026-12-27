# C_AISTATE_2: 27 AI state groups write whole class tables, 73 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

73 rows. 28 functions take another name; the others keep theirs and only call by better names. Shared headers: 10 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_AISTATE_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008FD8D7 | `@FableDestVal_008fd8d7@4` | `CAIStateGroup_MeleeCombatNearbyBase::~CAIStateGroup_MeleeCombatNearbyBase(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FE477 | `@FableDestVal_008fe477@4` | `CAIStateGroup_VersusEnemyBase::~CAIStateGroup_VersusEnemyBase(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FE5DD | `@FableDestVal_008fe5dd@4` | `CAIStateGroup_EatAtTable::~CAIStateGroup_EatAtTable(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF22B | `void * CAIStateGroup_UsesSeat_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_UsesSeat::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF972 | `void * CAIStateGroup_MeleeCombatNearbyBase_ScalarDeletingDestructor(void *, int, unsign...` | `void * CAIStateGroup_MeleeCombatNearbyBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF9A4 | `void * CAIStateGroup_MeleeCombatNearby2_ScalarDeletingDestructor(void *, int, unsigned ...` | `void * CAIStateGroup_MeleeCombatNearby2::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF9D6 | `void * CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose_ScalarDeletingDestructor(void...` | `void * CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FFAF4 | `void * CAIStateGroup_VillageTaskPickCrops_CompositeScalarDeletingDestructor(void *, int...` | `void * CAIStateGroup_VillageTaskPickCrops::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901152 | `void * CAIStateGroup_OpinionReactionRoot_CompositeScalarDeletingDestructor(void *, int,...` | `void * CAIStateGroup_OpinionReactionRoot::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901338 | `void * CAIStateGroup_IceTrollIcicleAttack_CompositeScalarDeletingDestructor(void *, int...` | `void * CAIStateGroup_IceTrollIcicleAttack::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901422 | `void * CAIStateGroup_VersusEnemyBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_VersusEnemyBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901466 | `void * CAIStateGroup_VersusScorpionKing_CompositeScalarDeletingDestructor(void *, int, ...` | `void * CAIStateGroup_VersusScorpionKing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090157A | `void * CAIStateGroup_StealStealableItem_ScalarDeletingDestructor(void *, int, unsigned ...` | `void * CAIStateGroup_StealStealableItem::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901596 | `CAggregate_00901596::~CAggregate_00901596(void)` | `CAIStateGroup_StealStealableItem::~CAIStateGroup_StealStealableItem(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901619 | `void * CAIStateGroup_RecoverStealableItem_ScalarDeletingDestructor(void *, int, unsigne...` | `void * CAIStateGroup_RecoverStealableItem::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901635 | `CAggregate_00901635::~CAggregate_00901635(void)` | `CAIStateGroup_RecoverStealableItem::~CAIStateGroup_RecoverStealableItem(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009019CE | `void * CAIStateGroup_EatAtTable_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_EatAtTable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009019FC | `void * CAIStateGroup_EatAtTavern_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_EatAtTavern::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902352 | `void * CAIStateGroup_MeleeCombatNearby_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_MeleeCombatNearby::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902B86 | `void * CAIStateGroup_VersusRockTroll_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_VersusRockTroll::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902C67 | `void * CAIStateGroup_EatAtHome_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_EatAtHome::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00918F30 | `void * CAIStateGroup_GazeOutside_scalar_deleting_destructor(CAIStateGroup_GazeOutside *...` | `void * CAIStateGroup_GazeOutside::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00918F70 | `void * CAIStateGroup_GazeAtHome_scalar_deleting_destructor(CAIStateGroup_GazeAtHome *, ...` | `void * CAIStateGroup_GazeAtHome::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00918F90 | `void * CAIStateGroup_GazeAtWork_scalar_deleting_destructor(CAIStateGroup_GazeAtWork *, ...` | `void * CAIStateGroup_GazeAtWork::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00927BE0 | `void _Dest_val(SymPair *, void *)` | `CAIStateGroup_GazeAtWork::~CAIStateGroup_GazeAtWork(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00927DA0 | `void * CAIStateGroup_ShopkeeperWatchPlayer::ScalarDeletingDestructor(unsigned int)` | `void * CAIStateGroup_ShopkeeperWatchPlayer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009643D0 | `bool CAIStateGroup_StealStealableItem_Adapter::IsStillValid(void)` | `bool CAIStateGroup_StealStealableItem::IsStillValid(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00965520 | `bool CAIStateGroup_RecoverStealableItem_Adapter::IsStillValid(void)` | `bool CAIStateGroup_RecoverStealableItem::IsStillValid(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00918150 | `CAIStateGroup_Gaze::~CAIStateGroup_Gaze(void)` | 0x00918F30, 0x00918F70, 0x00918F90 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x009009EA, 0x0090151A |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x0090151A |
| 0x0128B0B8 | `const CIntelligentPointer<CVillageTaskCrowd>::`vftable'` | 0x009009EA |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x009621F0 - -> /O2 /Oy /W3 /d2inlT160.

**Not a plain rename.** The constructors wrote their class as a small local model with one or two virtual functions, so the class table in the object had one or two slots where Fable.exe has 14 to 18. The deleting destructors were hand-written functions with a made-up name. Four implicit destructors stood under stand-in names: `FableDestVal_008fe477`, `CAggregate_00901596`, `CAggregate_00901635` and `_Dest_val(SymPair*)` (0x00927BE0). A call through a missing slot would read the bytes behind the table. The kit has 73 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 13 rows |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 31 rows |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 21 rows |
| 0x0125A858 | `CIntelligentPointer<CThingObject>` | 1 | 1 | 0 | 1 | 0 | 0x008FD544 0x008FF1F8 0x008FF22B |
| 0x0128AA1C | `CAIStateGroup_ServeFood` | 17 | 1 | 1 | 17 | 0 | 0x008FE616 0x008FE65C 0x00901A18 |
| 0x0128AA7C | `CAIStateGroup_ServeFoodAtTavern` | 17 | 1 | 1 | 17 | 0 | 0x008FE65C |
| 0x0128B0A0 | `CIntelligentPointer<CVillageTaskPickCrops>` | 1 | 1 | 0 | 1 | 0 | 0x008FFAD0 0x008FFAF4 0x009023F8 |
| 0x0128B0B8 | `CIntelligentPointer<CVillageTaskCrowd>` | 1 | 1 | 0 | 1 | 0 | 0x009009EA 0x00900A2E 0x00900A51 0x00902873 0x00902885 0x00902E3B |
| 0x0128B0C0 | `CIntelligentPointer<const CMessageEvent>` | 1 | 1 | 0 | 1 | 0 | 0x009009EA 0x00900A2E 0x00900A51 0x00902873 0x00902885 0x00902E3B |
| 0x0128B53C | `CAIStateGroup_UsesSeat` | 16 | 1 | 1 | 16 | 0 | 0x008FD544 0x008FF1F8 0x008FF22B |
| 0x0128B584 | `CAIStateGroup_MinionSitOnSeatBase` | 19 | 1, 19 | 0, 1 | 19 | 0 | 0x008FD56A 0x008FF247 0x008FF271 0x0090215C |
| 0x0128B5D4 | `CAIStateGroup_MinionSitAtWork` | 19 | 19 | 0 | 19 | 0 | 0x008FD56A 0x008FF247 0x008FF271 0x0090215C |
| 0x0128B954 | `CAIStateGroup_MeleeCombatNearbyBase` | 16 | 1 | 1 | 16 | 0 | 9 rows |
| 0x0128B99C | `CAIStateGroup_MeleeCombatNearby2` | 16 | 1 | 1 | 16 | 0 | 0x008FF98E 0x008FF9A4 |
| 0x0128B9E4 | `CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose` | 16 | 1 | 1 | 16 | 0 | 0x008FF9C0 0x008FF9D6 |
| 0x0128BADC | `CAIStateGroup_VillageTaskPickCrops` | 14 | 1 | 1 | 14 | 0 | 0x008FFAD0 0x008FFAF4 0x009023F8 |
| 0x0128C494 | `CAIStateGroup_MinionBehaviourCrowdBase` | 18 | 1, 18 | 0, 1 | 18 | 0 | 0x009009EA 0x00900A2E 0x00900A51 0x00902873 0x00902885 0x00902E3B |
| 0x0128C984 | `CAIStateGroup_OpinionReactionRoot` | 14 | 1 | 1 | 14 | 0 | 0x0090110E 0x00901152 |
| 0x0128CAEC | `CAIStateGroup_IceTrollIcicleAttack` | 14 | 1 | 1 | 14 | 0 | 0x00901310 0x00901338 0x00902B32 |
| 0x0128CBA4 | `CAIStateGroup_VersusEnemyBase` | 15 | 1 | 1 | 15 | 0 | 0x008FE477 0x009013FA 0x00901422 0x0090143E 0x00901466 0x00902B74 0x00902B86 0x00902BA2 |
| 0x0128CBE4 | `CAIStateGroup_VersusScorpionKing` | 15 | 1 | 1 | 15 | 0 | 0x0090143E 0x00901466 0x00902BA2 |
| 0x0128CC60 | `CAIStateGroup_StealStealableItem` | 14 | 1 | 0 | 14 | 0 | 0x0090151A 0x0090157A 0x00901596 |
| 0x0128CC9C | `CAIStateGroup_RecoverStealableItem` | 14 | 1 | 1 | 14 | 0 | 0x009015B9 0x00901619 0x00901635 |
| 0x0128CE6C | `CAIStateGroup_EatAtTable` | 16 | 1, 16 | 0, 1 | 16 | 0 | 9 rows |
| 0x0128CEB4 | `CAIStateGroup_EatAtTavern` | 16 | 1, 16 | 0, 1 | 16 | 0 | 0x008FE5DD 0x009019AA 0x009019CE 0x009019EA 0x009019FC 0x00902C83 |
| 0x0128CEFC | `CAIStateGroup_ServeFoodAtHome` | 17 | 1 | 1 | 17 | 0 | 0x00901A18 |
| 0x0128D05C | `CAIStateGroup_MeleeCombatNearby` | 16 | 1 | 1 | 16 | 0 | 0x008FD8D7 0x008FF94E 0x008FF972 0x0090233C 0x00902352 |
| 0x0128D16C | `CAIStateGroup_MinionBehaviourPodiumEmoteNeutral` | 18 | 1, 18 | 0, 1 | 18 | 0 | 0x00900A2E 0x00900A51 0x00902873 0x00902885 0x00902E3B |
| 0x0128D21C | `CAIStateGroup_VersusRockTroll` | 15 | 1 | 1 | 15 | 0 | 0x008FE477 0x00901422 0x00902B74 0x00902B86 |
| 0x0128D25C | `CAIStateGroup_EatAtHome` | 16 | 1, 16 | 0, 1 | 16 | 0 | 0x00902C55 0x00902C67 0x00902E99 |
| 0x0128D384 | `CAIStateGroup_JackOfBladesBase` | 15 | 15 | 0 | 15 | 0 | 0x00903079 0x009030B9 0x009032BC 0x009032E0 |
| 0x0128D404 | `CAIStateGroup_JackOfBladesStage3` | 15 | 1, 15 | 0, 1 | 15 | 0 | 0x00903079 0x009030B9 0x009032BC 0x009032E0 |
| 0x0128FE34 | `CAIStateGroup_GazeOutside` | 16 | 1 | 1 | 16 | 0 | 0x00918230 0x00918F30 |
| 0x0128FE7C | `CAIStateGroup_GazeAtHome` | 16 | 1 | 1 | 16 | 0 | 0x009182B0 0x00918F70 |
| 0x0128FEC4 | `CAIStateGroup_GazeAtWork` | 16 | 1 | 1 | 16 | 0 | 0x009182D0 0x00918F90 |
| 0x01291784 | `CAIStateGroup_ShopkeeperWatchPlayer` | 16 | 1 | 1 | 16 | 0 | 0x00927BE0 0x00927C00 0x00927DA0 |
| 0x012960C4 | `CCreatureAction_IceTrollIcicleAttack` | 81 | 13 | 13 | 81 | 0 | 0x009621F0 |

**Renamed homes.** 29 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008FE477 | `@FableDestVal_008fe477@4` | `??1CAIStateGroup_VersusEnemyBase@@UAE@XZ` |
| 0x008FF22B | `?CAIStateGroup_UsesSeat_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_UsesSeat@@UAEPAXI@Z` |
| 0x008FFAF4 | `?CAIStateGroup_VillageTaskPickCrops_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VillageTaskPickCrops@@UAEPAXI@Z` |
| 0x00901152 | `?CAIStateGroup_OpinionReactionRoot_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_OpinionReactionRoot@@UAEPAXI@Z` |
| 0x00901338 | `?CAIStateGroup_IceTrollIcicleAttack_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_IceTrollIcicleAttack@@UAEPAXI@Z` |
| 0x00901422 | `?CAIStateGroup_VersusEnemyBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VersusEnemyBase@@UAEPAXI@Z` |
| 0x00901466 | `?CAIStateGroup_VersusScorpionKing_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VersusScorpionKing@@UAEPAXI@Z` |
| 0x0090157A | `?CAIStateGroup_StealStealableItem_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_StealStealableItem@@UAEPAXI@Z` |
| 0x00901596 | `??1CAggregate_00901596@@QAE@XZ` | `??1CAIStateGroup_StealStealableItem@@UAE@XZ` |
| 0x00901619 | `?CAIStateGroup_RecoverStealableItem_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_RecoverStealableItem@@UAEPAXI@Z` |
| 0x00901635 | `??1CAggregate_00901635@@QAE@XZ` | `??1CAIStateGroup_RecoverStealableItem@@UAE@XZ` |
| 0x00902B86 | `?CAIStateGroup_VersusRockTroll_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_VersusRockTroll@@UAEPAXI@Z` |
| 0x00918F30 | `?CAIStateGroup_GazeOutside_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_GazeOutside@@HI@Z` | `??_GCAIStateGroup_GazeOutside@@UAEPAXI@Z` |
| 0x00918F70 | `?CAIStateGroup_GazeAtHome_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_GazeAtHome@@HI@Z` | `??_GCAIStateGroup_GazeAtHome@@UAEPAXI@Z` |
| 0x00918F90 | `?CAIStateGroup_GazeAtWork_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_GazeAtWork@@HI@Z` | `??_GCAIStateGroup_GazeAtWork@@UAEPAXI@Z` |
| 0x00927BE0 | `?_Dest_val@@YIXPAUSymPair@@PAX@Z` | `??1CAIStateGroup_GazeAtWork@@UAE@XZ` |
| 0x00927DA0 | `?ScalarDeletingDestructor@CAIStateGroup_ShopkeeperWatchPlayer@@QAEPAXI@Z` | `??_GCAIStateGroup_ShopkeeperWatchPlayer@@UAEPAXI@Z` |
| 0x008FF972 | `?CAIStateGroup_MeleeCombatNearbyBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MeleeCombatNearbyBase@@UAEPAXI@Z` |
| 0x008FF9A4 | `?CAIStateGroup_MeleeCombatNearby2_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MeleeCombatNearby2@@UAEPAXI@Z` |
| 0x008FF9D6 | `?CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@UAEPAXI@Z` |
| 0x00902352 | `?CAIStateGroup_MeleeCombatNearby_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MeleeCombatNearby@@UAEPAXI@Z` |
| 0x009019CE | `?CAIStateGroup_EatAtTable_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_EatAtTable@@UAEPAXI@Z` |
| 0x009019FC | `?CAIStateGroup_EatAtTavern_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_EatAtTavern@@UAEPAXI@Z` |
| 0x00902C67 | `?CAIStateGroup_EatAtHome_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_EatAtHome@@UAEPAXI@Z` |
| 0x008FD8D7 | `@FableDestVal_008fd8d7@4` | `??1CAIStateGroup_MeleeCombatNearbyBase@@UAE@XZ` |
| 0x008FE5DD | `@FableDestVal_008fe5dd@4` | `??1CAIStateGroup_EatAtTable@@UAE@XZ` |
| 0x0095EDE0 | `?CAIStateGroup_OpinionReactionRoot_GetDebugText@@YIPBVCCharString@@PAUS@@@Z` | `?GetDebugText@CAIStateGroup_OpinionReactionRoot@@UBEPBVCCharString@@XZ` |
| 0x009643D0 | `?IsStillValid@CAIStateGroup_StealStealableItem_Adapter@@QAE_NXZ` | `?IsStillValid@CAIStateGroup_StealStealableItem@@UBE_NXZ` |
| 0x00965520 | `?IsStillValid@CAIStateGroup_RecoverStealableItem_Adapter@@QAE_NXZ` | `?IsStillValid@CAIStateGroup_RecoverStealableItem@@UBE_NXZ` |

**Deleting destructors.** 5 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008FFAF4 0x00901338 0x00901422 0x00901466 0x00902B86. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008FD8D7 | CAIStateGroupBase FableDestHost_008fd8d7 | none |
| 0x008FE477 | CAIStateGroupBase | none |
| 0x008FE5DD | CAIStateGroupBase | none |
| 0x008FE616 | CAIStateGroupBase CAIStateGroup_ServeFood | none |
| 0x008FE65C | CAIStateGroupBase CAIStateGroup_ServeFoodAtTavern | none |
| 0x008FF1F8 | CAIStateGroup_UsesSeat | none |
| 0x008FF247 | CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_UsesSeat | none |
| 0x008FF94E | CAIStateGroup_MeleeCombatNearbyBase | none |
| 0x008FF98E | CAIStateGroup_MeleeCombatNearby2 CAIStateGroup_MeleeCombatNearbyBase | none |
| 0x008FF9C0 | CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose CAIStateGroup_MeleeCombatNearbyBase | none |
| 0x008FFAD0 | CAIStateGroup_VillageTaskPickCrops | none |
| 0x008FFAF4 | CAIStateGroupBase | none |
| 0x009009EA | CAIStateGroupBase CAIStateGroup_MinionBehaviourCrowdBase CIntelligentPointerOfCrowd CIntelligentPointerOfThing | none |
| 0x0090110E | CAIStateGroupBase CAIStateGroup_OpinionReactionRoot | none |
| 0x00901152 | CAIStateGroupBase | none |
| 0x00901310 | CAIStateGroup_IceTrollIcicleAttack | none |
| 0x00901338 | CAIStateGroupBase | none |
| 0x009013FA | CAIStateGroup_VersusEnemyBase | none |
| 0x0090143E | CAIStateGroupBase CAIStateGroup_VersusEnemyBase CAIStateGroup_VersusScorpionKing CCharString | none |
| 0x0090151A | CAIStateGroupBase CAIStateGroup_StealStealableItem CIntelligentPointerConstThing CIntelligentPointerThing | none |
| 0x00901596 | CAIStateGroupBase CAggregate_00901596 | none |
| 0x009015B9 | CAIStateGroupBase CAIStateGroup_RecoverStealableItem | none |
| 0x00901635 | CAIStateGroupBase CAggregate_00901635 | none |
| 0x009019AA | CAIStateGroup_EatAtTable | none |
| 0x009019EA | CAIStateGroup_EatAtTable CAIStateGroup_EatAtTavern | none |
| 0x00901A18 | CAIStateGroupBase CAIStateGroup_ServeFoodAtHome | none |
| 0x0090233C | CAIStateGroup_MeleeCombatNearby CAIStateGroup_MeleeCombatNearbyBase | none |
| 0x00902873 | CAIStateGroup_MinionBehaviourCrowdBase CAIStateGroup_MinionBehaviourPodiumEmoteNeutral | none |
| 0x00902B74 | CAIStateGroup_VersusEnemyBase CAIStateGroup_VersusRockTroll | none |
| 0x00902C55 | CAIStateGroup_EatAtHome CAIStateGroup_EatAtTable | none |
| 0x009030B9 | CAIStateGroup_JackOfBladesBase CAIStateGroup_JackOfBladesStage3 | none |
| 0x00918230 | CAIStateGroupBase CAIStateGroup_Gaze CAIStateGroup_GazeAtWork CAIStateGroup_GazeOutside CBaseIntelligentPointer CCharString CDefinitionManager CGameDefinitionManager CIntelligentPointer | none |
| 0x009182B0 | CAIStateGroup_Gaze CAIStateGroup_GazeAtHome | none |
| 0x009182D0 | CAIStateGroupBase CAIStateGroup_Gaze CAIStateGroup_GazeAtWork CBaseIntelligentPointer CCharString CDefinitionManager CGameDefinitionManager CIntelligentPointer | none |
| 0x00918F30 | CAIStateGroup_GazeOutside | none |
| 0x00918F70 | CAIStateGroup_GazeAtHome | none |
| 0x00918F90 | CAIStateGroup_GazeAtWork | none |
| 0x00927BE0 | SymPair | none |
| 0x00927C00 | CAIStateGroupBase CAIStateGroup_Gaze CAIStateGroup_GazeAtWork CAIStateGroup_ShopkeeperWatchPlayer CBaseIntelligentPointer CCharString CDefinitionManager CGameDefinitionManager CIntelligentPointer | none |
| 0x00927DA0 | CAIStateGroup_ShopkeeperWatchPlayer | none |
| 0x0095EDE0 | Elem40 S | none |
| 0x009621F0 | CAIBrain CAIStateGroupBase CAIStateGroup_IceTrollIcicleAttack CBrainOutput CCombatActionBase CCreatureActionBase CCreatureAction_IceTrollIcicleAttack CCreatureAction_PlayCombatAnimation CCreatureAction_RiseUp CSoundPair CTCCreatureModeManager CTCStealth CThingCreatureBase | none |
| 0x009643D0 | CAIStateGroup_StealStealableItem_Adapter CEventBase CEventHitBySpecialAbility CTCAIScratchpad EventNode | none |
| 0x00965520 | CAIStateGroup_RecoverStealableItem_Adapter CEventBase CEventHitBySpecialAbility CTCAIScratchpad EventNode | none |

**New headers** (one class each):

- engine/CAIStateGroup_ShopkeeperWatchPlayer.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroup_GazeAtWork.h | FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_INITCREATUREPOSITION | the override of slot 3, InitCreaturePosition 0x00918B50 | 0x009182D0 0x00927C00 |
| engine/CAIStateGroup_IceTrollIcicleAttack.h | FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902B32 |
| engine/CAIStateGroup_OpinionReactionRoot.h | FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_VIRTUALS | the overrides of slots 2, 6, 10, 11 and 13 | 0x0090110E 0x0095EDE0 |
| engine/CAIStateGroup_RecoverStealableItem.h | FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_VIRTUALS | the overrides of slots 5 and 11, IsStillValid 0x00965520 and IsRunnable 0x00965320 | 0x009015B9 0x00965520 |
| engine/CAIStateGroup_StealStealableItem.h | FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_VIRTUALS | the override of slot 5, IsStillValid 0x009643D0 | 0x0090151A 0x009643D0 |
| engine/CAIStateGroup_VersusScorpionKing.h | FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x00902BA2 |
| engine/CAIStateGroup_VillageTaskPickCrops.h | FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKPICKCROPS_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1); the tracked pointer gets its real type, CIntelligentPointer<CVillageTaskPickCrops> | 0x009023F8 |
| engine/NEntityEvents_CEventHitBy.h | FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_ISABILITYAGGRESSIVE | declares CEventHitBySpecialAbility::IsAbilityAggressive, public and const (both PDBs) | 0x009643D0 0x00965520 |

**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06), 13 constructors.** For a class with an `Alloc` factory whose default constructor both PDBs mark as compiler-generated, the class declares none, the `Alloc` row relies on the implicit one, and the constructor's own row is a thin row of it. The flags were read from the class records of both PDBs, the places in Fable.exe from the code section.

| Constructor | Class | Ego_r.pdb | FableWin.pdb | `Alloc` row | Class table stored at |
|---|---|---|---|---|---|
| 0x008FE65C | `CAIStateGroup_ServeFoodAtTavern` | compiler-generated | compiler-generated | 0x00901A49 | 0x00901A61 |
| 0x00901A18 | `CAIStateGroup_ServeFoodAtHome` | compiler-generated | compiler-generated | 0x00902CB8 | 0x00902CD0 |
| 0x00902873 | `CAIStateGroup_MinionBehaviourPodiumEmoteNeutral` | compiler-generated | compiler-generated | 0x00902E3B | 0x00902E53 |
| 0x009030B9 | `CAIStateGroup_JackOfBladesStage3` | compiler-generated | compiler-generated | 0x009032BC | 0x009032D4 |
| 0x00902B74 | `CAIStateGroup_VersusRockTroll` | compiler-generated | compiler-generated | 0x00902E75 | 0x00902E8D |
| 0x0090143E | `CAIStateGroup_VersusScorpionKing` | compiler-generated | compiler-generated | 0x00902BA2 | not expanded: jump to the constructor at 0x00902BB0 |
| 0x008FFAD0 | `CAIStateGroup_VillageTaskPickCrops` | compiler-generated | compiler-generated | 0x009023F8 | not expanded: jump to the constructor at 0x00902406 |
| 0x00901310 | `CAIStateGroup_IceTrollIcicleAttack` | compiler-generated | compiler-generated | 0x00902B32 | not expanded: jump to the constructor at 0x00902B40 |
| 0x008FF98E | `CAIStateGroup_MeleeCombatNearby2` | compiler-generated | compiler-generated | 0x0090236E | 0x00902384 |
| 0x008FF9C0 | `CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose` | compiler-generated | compiler-generated | 0x00902392 | 0x009023A8 |
| 0x009019EA | `CAIStateGroup_EatAtTavern` | compiler-generated | compiler-generated | 0x00902C83 | 0x00902C99 |
| 0x0090233C | `CAIStateGroup_MeleeCombatNearby` | compiler-generated | compiler-generated | 0x00902DB9 | 0x00902DCF |
| 0x00902C55 | `CAIStateGroup_EatAtHome` | compiler-generated | compiler-generated | 0x00902E99 | 0x00902EAF |

**Six base classes without an `Alloc` factory.** Ego_r.pdb and FableWin.pdb both mark the constructor compiler-generated, so the class declares none (the rule for all classes of 2026-12-26): ServeFood (0x008FE616), MinionBehaviourCrowdBase (0x009009EA) and VersusEnemyBase (0x009013FA) stand on the shared headers; MinionSitOnSeatBase (0x008FF247), MeleeCombatNearbyBase (0x008FF94E) and EatAtTable (0x009019AA) are thin rows of an `Alloc` file whose object writes them. The landed rows had local models with a written empty body; the kit takes it out. The constructors of the derived classes call them in Fable.exe too. 0x009013FA is pick-any at HEAD already, the others change with this kit (HOME_CHANGE.tsv). A has it on the MAY list by rule R1.

| Constructor | Class | Ego_r.pdb | FableWin.pdb | Slots of the class table | Calls in Fable.exe |
|---|---|---|---|---|---|
| 0x008FE616 | `CAIStateGroup_ServeFood` | compiler-generated | compiler-generated | 0x0128AA1C, 17, slots 14 to 16 pure | none; the two flags alone are the proof |
| 0x009009EA | `CAIStateGroup_MinionBehaviourCrowdBase` | compiler-generated | compiler-generated | 0x0128C494, 18, slots 14 to 17 pure | 0x00902876, 0x00902E4C |
| 0x009013FA | `CAIStateGroup_VersusEnemyBase` | compiler-generated | compiler-generated | 0x0128CBA4, 15, slot 12 pure | 0x00901442, 0x00902B77, 0x00902E86 |
| 0x008FF247 | `CAIStateGroup_MinionSitOnSeatBase` | compiler-generated | compiler-generated | 0x0128B584, slot 16 pure | 12, in the constructors and `Alloc` functions of MinionSitAtWork, -AtInn, -AtSchool, -AtHome, -OnSeat and -Outside |
| 0x008FF94E | `CAIStateGroup_MeleeCombatNearbyBase` | compiler-generated | compiler-generated | 0x0128B954, slot 12 pure | 0x008FF991, 0x008FF9C3, 0x0090233F, 0x0090237F, 0x009023A3, 0x00902DCA |
| 0x009019AA | `CAIStateGroup_EatAtTable` | compiler-generated | compiler-generated | 0x0128CE6C, slots 14 and 15 pure | 0x009019ED, 0x00902C58, 0x00902C94, 0x00902EAA |

**Deleting destructors and one destructor.** 0x008FFAF4, 0x00901338, 0x00901422, 0x00901466 and 0x00902B86 are slot 0 of 0x0128BADC, 0x0128CAEC, 0x0128CBA4, 0x0128CBE4 and 0x0128D21C; they are thin rows of an `Alloc` file whose object writes them. The first two names stand in FableWin.pdb, the others in Ego_d.pdb. 0x008FE477, ~CAIStateGroup_VersusEnemyBase, is called by the last three and by nothing else in Fable.exe (0x00901425, 0x00901473, 0x00902B89); both PDBs mark it compiler-generated.

**Section alignment.** 0x008FFAD0 and 0x00901310 had 16-byte alignment and have 1 now, because their files are size-mode code like the functions around them. Both addresses are a multiple of 16; the owner's rule of 2026-12-26 for such a start holds ("accept spacing rule as long as it doesnt cause the code to be different from retail"; leafeq.py R1d, rebuild/oracles/size_stretch.tsv). Size, bytes, relocations, every other section flag and the step-4 grade of the two rows are the same as at HEAD; only the alignment goes from 16 to 1. The three conditions: no filler byte stands before the function, at least ten starts off 16 without a filler byte lie on each side of it (0x008FD21F to 0x009034EF has 1,048 functions and no filler at all), and the function has alignment 1 in FableWin.pdb and 16 in neither PDB.

**Five `Alloc` rows are edited.** 0x009023F8 takes the implicit constructor. 0x00902B32, 0x00902BA2, 0x00902E3B and 0x009032BC take it too, and the right mode for the deleting destructor of the tracked pointers they write: speed-mode code for `CThing` (0x004A9710) and `const CThing`, size-mode code for `CThingCreatureBase` (0x004D6915). The `Alloc` functions themselves are unchanged, byte for byte.

**Scaffolding.** The rows of the three base constructors hold a small local class over the abstract base. It exists only so that the compiler writes the constructor of the base out of line; it has no class table.

**0x009621F0 and the table 0x012960C4.** `CAIStateGroup_IceTrollIcicleAttack::Update()` builds a `CCreatureAction_IceTrollIcicleAttack` in place, and its local copy of that class wrote a table with 13 slots in place of 81. The row now takes every class from its shared header, so the table 0x012960C4 is right in every object that holds it. The constructor 0x00962920 has its body in the class, and Fable.exe expands it here (table store at 0x0096238A). With whole classes the compiler leaves it a call at its default threshold; `/d2inlT160` in `CATALOG_EDITS.tsv` gives retail's bytes without a keyword (82, 95, 110 and 130 were tried and leave the call).

**Eight written constructors.** Both PDBs mark these constructors as written, so they stay declared and keep their body; they stand on the shared headers now, and each object writes the whole class table and the deleting destructor of slot 0 (a thin row).

| Constructor | Class | Class table | Deleting destructor |
|---|---|---|---|
| 0x008FF1F8 (protected) | `CAIStateGroup_UsesSeat` | 0x0128B53C | 0x008FF22B |
| 0x0090110E | `CAIStateGroup_OpinionReactionRoot` | 0x0128C984 | 0x00901152 |
| 0x0090151A | `CAIStateGroup_StealStealableItem` | 0x0128CC60 | 0x0090157A |
| 0x009015B9 | `CAIStateGroup_RecoverStealableItem` | 0x0128CC9C | 0x00901619 |
| 0x00918230 | `CAIStateGroup_GazeOutside` | 0x0128FE34 | 0x00918F30 |
| 0x009182B0 | `CAIStateGroup_GazeAtHome` | 0x0128FE7C | 0x00918F70 |
| 0x009182D0 | `CAIStateGroup_GazeAtWork` | 0x0128FEC4 | 0x00918F90 |
| 0x00927C00 | `CAIStateGroup_ShopkeeperWatchPlayer` | 0x01291784 | 0x00927DA0 |

**Three implicit destructors.** Both PDBs mark ~CAIStateGroup_StealStealableItem (0x00901596), ~CAIStateGroup_RecoverStealableItem (0x00901635) and ~CAIStateGroup_GazeAtWork (0x00927BE0) as compiler-generated, so the classes declare none; the homes change from strong to pick-any. Each has one call in Fable.exe, in a deleting destructor: 0x0090157D in 0x0090157A, 0x0090161C in 0x00901619, 0x00927DA3 in 0x00927DA0.

**Why 0x00927BE0 is the destructor of GazeAtWork.** Its one caller 0x00927DA0 is the deleting destructor of the derived class ShopkeeperWatchPlayer (slot 0 of 0x01291784), and both destructors are implicit. ShopkeeperWatchPlayer has no member of its own, so its destructor adds nothing and the compiler leaves it out: in the object of 0x00927C00, built from the class as the PDBs have it, the deleting destructor of ShopkeeperWatchPlayer calls `??1CAIStateGroup_GazeAtWork@@UAE@XZ` and there is no destructor of ShopkeeperWatchPlayer. Fable.exe shows the same relation one class higher: the deleting destructor of GazeAtWork itself, 0x00918F90 (slot 0 of 0x0128FEC4), calls ~CAIStateGroup_Gaze (0x00918150), because GazeAtWork adds no member to Gaze. Ego_r.pdb has the function name for neither class; FableWin.pdb and Ego_d.pdb have both.

**A new header, engine/CAIStateGroup_ShopkeeperWatchPlayer.h.** The base (CAIStateGroup_GazeAtWork), the one override (IsRunnable, slot 11, 0x00927C80), the written constructor and `Alloc` come from the PDBs, the slots from Fable.exe. The implicit destructor is not declared. No row of the kit keeps a local copy of the class.

**Seven more deleting destructors and two destructors under their right names.** They were hand-written functions with made-up names; now each is a thin row of an `Alloc` file whose object writes it. All names stand in both PDBs.

| Row | Class | Slot 0 of | Calls |
|---|---|---|---|
| 0x008FF972 | `CAIStateGroup_MeleeCombatNearbyBase` | 0x0128B954 | 0x008FD8D7 |
| 0x008FF9A4 | `CAIStateGroup_MeleeCombatNearby2` | 0x0128B99C | 0x008FD8D7 |
| 0x008FF9D6 | `CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose` | 0x0128B9E4 | 0x008FD8D7 |
| 0x00902352 | `CAIStateGroup_MeleeCombatNearby` | 0x0128D05C | 0x008FD8D7 |
| 0x009019CE | `CAIStateGroup_EatAtTable` | 0x0128CE6C | 0x008FE5DD |
| 0x009019FC | `CAIStateGroup_EatAtTavern` | 0x0128CEB4 | 0x008FE5DD |
| 0x00902C67 | `CAIStateGroup_EatAtHome` | 0x0128D25C | 0x008FE5DD |

0x008FD8D7 is ~CAIStateGroup_MeleeCombatNearbyBase and 0x008FE5DD is ~CAIStateGroup_EatAtTable. Nothing else in Fable.exe calls them. Both PDBs mark both as compiler-generated, so the classes declare none and the homes change from strong to pick-any (HOME_CHANGE.tsv). The derived classes add no member, so their deleting destructors call the destructor of the base.

**Three virtual functions under their right names.** Tables of this kit point to them, and their rows had stand-in names: 0x0095EDE0 is OpinionReactionRoot::GetDebugText (slot 6 of 0x0128C984), 0x009643D0 is StealStealableItem::IsStillValid (slot 5 of 0x0128CC60) and 0x00965520 is RecoverStealableItem::IsStillValid (slot 5 of 0x0128CC9C). The names and the `const` stand in both PDBs. IsStillValid is const and writes `NeedsCleanup`, so the member is `mutable` in the two headers. `CEventHitBySpecialAbility::IsAbilityAggressive`, public and const in both PDBs, comes into engine/NEntityEvents_CEventHitBy.h behind a switch. GetDebugText reads the array `Behaviours` at its own address 0x013BB748.

**A data reference that changes its name and its offset together (0x0095EDE0, `DATA_ADDEND.tsv`).** GetDebugText returns the address of the member `Name` of an entry of the array `Behaviours`. HEAD named the address of the first `Name` itself, `g_dbgtable` at 0x013BB768; the row now names the array at 0x013BB748 and the compiler adds +0x20, the offset of `Name`: the same address. The full symbol, with type and access, `?Behaviours@CAIStateGroup_OpinionReactionRoot@@0QBVCOpinionReactionBehaviour@@B`, is a symbol of its own in Ego_r.pdb, and it stands inside the names of the initializer (`??__E?Behaviours@...@@YAXXZ`) in FableWin.pdb and Ego_d.pdb (read in the raw PDB files). The landed row 0x01221D20 binds it at 0x013BB748. This is the case R-B2-1 of EXTRA_RULES.md: every other byte is equal, and the step 4 grade is RELOCATION_MATCH as at HEAD. The build tool has no such form, so the row is staged by handown.py. **Two old names go from 0x013BB768.** `?g_dbgtable@@3PAUElem40@@A` was the name 0x0095EDE0 used. `?g_AutoTinyReverseLoopObjects_013bb768@@3PAUAutoTinyReverseLoopTarget@@A` was bound for 0x0122A460 and is left over from an older form of that row: it is a thin row of 0x01221D20 now, its object refers to `~CCharString` and `Behaviours` only, in Fable.exe it loads 0x013BC3C0 and not 0x013BB768, and no landed source, header or test has the name. Only the binding line goes (TABLE_CHANGES.tsv); no file of 0x0122A460 changes. No name is left on 0x013BB768, a word inside the first entry of `Behaviours`, so the address leaves the tracker's list (EXPECTED_MOVES.tsv: `split_unknown` to `-`). Its line in rebuild/oracles/reloc_audit.tsv still speaks of the old form; the kit does not touch that file.

**Four rows that carry no new name (0x0090215C, 0x00902C83, 0x00902E99, 0x008FF271).** The first three are the `Alloc` files of MinionSitAtWork, EatAtTavern and EatAtHome, which nine rows of the kit include. Their functions stay byte for byte. In Fable.exe the deleting destructors of `CIntelligentPointer<CThing>` (0x004A9710) and `<const CThing>` (0x0048A4F0) are speed-mode code; these files are size-mode code and wrote the short form (Fable.exe pops the argument of operator delete with `add esp, 4` at both addresses). At HEAD two of the used copies in the kit's objects differ from their homes, in the built objects none. They now name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, and so do the files of 0x0090110E, 0x0090151A and 0x009015B9; the copies in all their objects equal the homes. 0x008FF271 has no edit: it includes the file of 0x0090215C.

**0x008FD56A without an edit.** `~CAIStateGroup_MinionSitOnSeatBase` has no code of its own: its file includes the one of 0x008FF271, and that one includes 0x0090215C, which this kit changes. So the row is compiled and checked with the kit.

**Two call groups that callkit.py could not read (0x008FF1F8, 0x008FF247).** The census has no entry for the twelve rows that call these two constructors. Both keep the name they have at HEAD, and reloc_bindings.tsv has only that name at each address, so no caller holds an old name.

**Tests.** The test of 0x00927BE0 is new: the old one used the stand-in `_Dest_val`, which is gone, and did not link. The other tests are unchanged. Every row's test was run with the new text and passes.

**Comments.** The head comments of 0x008FE616, 0x009009EA and 0x009013FA are new and name the class table, the callees and the class header. The six rows with a new name got new head comments. Notes on the local model of a row went together with the model. The `Alloc` rows and the rows of the derived classes keep theirs, with the `// Leaf:` line where it was missing.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008FE616, 0x008FE65C, 0x008FF1F8, 0x008FF247, 0x008FF94E, 0x008FF98E, 0x008FF9C0, 0x008FFAD0, 0x009009EA, 0x0090110E, 0x00901310, 0x009013FA, 0x0090143E, 0x0090151A, 0x009015B9, 0x009019AA, 0x009019EA, 0x00901A18, 0x0090233C, 0x00902873, 0x00902B74, 0x00902C55, 0x009030B9, 0x00918230, 0x009182B0, 0x009182D0, 0x00927C00, 0x009621F0.
- Slot names against the homes: all 1908 slots of the 37 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 73 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x01237F1C: 18 rows; 0x01238C6C: 59 rows.
The other state groups whose header declares a compiler-generated constructor follow in kits of their own.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 73.
- Behaviour tests (`logs/kit_tests.log`): 73 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 73 rows pass, 0 stop.
- Call targets (step 4c): C_AISTATE_2: 274 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_AISTATE_2: 73 rows read, 17 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 73 row objects, 0 clashes; 56 new self names, 72 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 47.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_AISTATE_2 renamed homes 50 call sites 48 groups to look at 2
- Local classes (`local_models.py`): 65 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 460 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 35 homes, 0x008FD8D7, 0x008FE477, 0x008FE5DD, 0x008FE616, 0x008FE65C, 0x008FF22B, 0x008FF972, 0x008FF9A4, 0x008FF9D6, 0x008FFAD0, 0x008FFAF4, 0x009009EA, 0x00901152, 0x00901310, 0x00901338, 0x00901422, 0x0090143E, 0x00901466, 0x0090157A, 0x00901596, 0x00901619, 0x00901635, 0x009019CE, 0x009019FC, 0x00901A18, 0x00902352, 0x00902873, 0x00902B86, 0x00902C67, 0x009030B9, 0x00918F30, 0x00918F70, 0x00918F90, 0x00927BE0, 0x00927DA0, go from strong to pick-any: 20 deleting destructors, 15 with the reason in HOME_CHANGE.tsv (0x008FD8D7, 0x008FE477, 0x008FE5DD, 0x008FE616, 0x008FE65C, 0x008FFAD0, 0x009009EA, 0x00901310, 0x0090143E, 0x00901596, 0x00901635, 0x00901A18, 0x00902873, 0x009030B9, 0x00927BE0).
- Full gate, all steps, on this stage: GATES_PASS on 661777b680 (`logs/land_check.log`).

## Landing

- Queue subject: land: 27 AI state groups write whole class tables, 73 rows
- Body: The default constructors of CAIStateGroup_ServeFood, _MinionBehaviourCrowdBase and _VersusEnemyBase, of six classes over them and _JackOfBladesBase, and of _VillageTaskPickCrops and _IceTrollIcicleAttack stand on the shared headers, and the class tables they write have all slots of Fable.exe. Eight written constructors (OpinionReactionRoot, StealStealableItem, RecoverStealableItem, UsesSeat, three Gaze groups and ShopkeeperWatchPlayer) and more implicit ones join them. Deleting destructors and implicit destructors of these classes get their real names.
