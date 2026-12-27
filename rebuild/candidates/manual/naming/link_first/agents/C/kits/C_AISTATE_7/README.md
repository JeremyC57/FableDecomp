# C_AISTATE_7: 9 AI state groups get their PDB classes in shared headers, and their class tables come from the Alloc files, 75 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

75 rows. 13 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 9 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_AISTATE_7.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008FDA2E | `void * CAIStateGroup_WorkBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_WorkBase<CAIStateGroupBase>::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x008FE006 | `@FableDestVal_008fe006@4` | `CAIStateGroupBehaviourBase::~CAIStateGroupBehaviourBase(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF108 | `void * CAIStateGroup_MinionReactToUnconsciousPerson_CompositeScalarDeletingDestructor(v...` | `void * CAIStateGroup_MinionReactToUnconsciousPerson::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF152 | `void * CAIStateGroup_MinionReactToEnemy_CompositeScalarDeletingDestructor(void *, int, ...` | `void * CAIStateGroup_MinionReactToEnemy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008FF2FE | `void * CAIStateGroup_MinionSitAtSchool_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_MinionSitAtSchool::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900981 | `void * CAIStateGroup_MinionBehaviourGreetCreature_CompositeScalarDeletingDestructor(voi...` | `void * CAIStateGroup_MinionBehaviourGreetCreature::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009009CE | `void * CAIStateGroupBehaviourBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroupBehaviourBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00900A91 | `void * CAIStateGroup_MinionReactToBurglary_CompositeScalarDeletingDestructor(void *, in...` | `void * CAIStateGroup_MinionReactToBurglary::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009010E8 | `void * CAIStateGroup_BoastingCrowdMember_CompositeScalarDeletingDestructor(void *, int,...` | `void * CAIStateGroup_BoastingCrowdMember::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00901841 | `void * CAIStateGroup_SleepOnFloor_CompositeScalarDeletingDestructor(void *, int, unsign...` | `void * CAIStateGroup_SleepOnFloor::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00902849 | `int CAIStateGroup_MinionBehaviourSad_GetLeafConfrontationSpeech(void)` | `EReactionSpeechType CAIStateGroup_MinionBehaviourSad::GetLeafConfrontationSpeech(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090284D | `void * CAIStateGroup_MinionBehaviourSad_CompositeScalarDeletingDestructor(void *, int, ...` | `void * CAIStateGroup_MinionBehaviourSad::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0095E870 | `long CAIStateGroup_BoastingCrowdMember::IsStillValid(void)` | `bool CAIStateGroup_BoastingCrowdMember::IsStillValid(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0082D2D0 | `CDefPointer<CSimBuildingDef const> CThingBuilding::PeekPSimDefinition(void) const` | 0x009167F0 |
| 0x00916790 | `bool CAIStateGroup_WorkBase<CAIStateGroupBase>::IsInSchoolHours(void) const` | 0x009167F0, 0x00916910 |
| 0x0097E380 | `EAIActionReturn CAIStateGroupBase::AIAction_MoveToThingProximity(EAIActionRepeat, CIntelligentPointer<CThing const>, ...` | 0x00916910 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x00916910 |

**Not a plain rename.** The classes had no shared header. Each row wrote its own small local model, so the class table in the object had fewer slots than in Fable.exe. A call through a missing slot would read the bytes behind the table. The kit has 75 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 22 rows |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 12 rows |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 10 rows |
| 0x01289890 | `CAIStateGroup_WorkBase<CAIStateGroupBase>` | 14 | 1 | 0 | 14 | 0 | 0x008FDA2E 0x008FDAC8 0x008FFE18 0x008FFE3C 0x009002A5 0x009025B1 |
| 0x01289970 | `CAIStateGroup_StayNearSchool` | 14 | 1, 14 | 0, 1 | 14 | 0 | 0x008FDA2E 0x008FDAC8 0x008FFE18 0x008FFE3C |
| 0x0128B4C4 | `CAIStateGroup_MinionReactToUnconsciousPerson` | 14 | 1 | 1 | 14 | 0 | 0x008FF0E4 0x008FF108 0x009020F6 |
| 0x0128B500 | `CAIStateGroup_MinionReactToEnemy` | 14 | 1 | 1 | 14 | 0 | 0x008FF12E 0x008FF152 0x0090210C |
| 0x0128B584 | `CAIStateGroup_MinionSitOnSeatBase` | 19 | 19 | 0 | 19 | 0 | 0x008FF2EC 0x008FF2FE 0x009021A4 |
| 0x0128B674 | `CAIStateGroup_MinionSitAtSchool` | 19 | 1, 19 | 0, 1 | 19 | 0 | 0x008FF2EC 0x008FF2FE 0x009021A4 |
| 0x0128BF84 | `CAIStateGroup_SellToBuyer` | 14 | 1 | 1 | 14 | 0 | 0x009002A5 0x009025B1 |
| 0x0128C404 | `CAIStateGroup_MinionBehaviourGreetCreature` | 14 | 1 | 1 | 14 | 0 | 0x0090095D 0x00900981 0x0090280F |
| 0x0128C444 | `CAIStateGroupBehaviourBase` | 19 | 1 | 1 | 19 | 0 | 0x008FE006 0x009009A7 0x009009CE 0x00902825 0x0090284D 0x00902E25 |
| 0x0128C4E0 | `CAIStateGroup_MinionReactToBurglary` | 14 | 1 | 1 | 14 | 0 | 0x00900A6D 0x00900A91 0x009028A1 |
| 0x0128C948 | `CAIStateGroup_BoastingCrowdMember` | 14 | 1 | 1 | 14 | 0 | 0x009010C4 0x009010E8 0x00902AA0 |
| 0x0128CD8C | `CAIStateGroup_SleepOnFloor` | 14 | 1 | 1 | 14 | 0 | 0x0090181D 0x00901841 0x00902C13 |
| 0x0128D11C | `CAIStateGroup_MinionBehaviourSad` | 19 | 1 | 1 | 19 | 0 | 0x008FE006 0x009009A7 0x009009CE 0x00902825 0x0090284D 0x00902E25 |

**Renamed homes.** 13 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008FE006 | `@FableDestVal_008fe006@4` | `??1CAIStateGroupBehaviourBase@@UAE@XZ` |
| 0x008FF108 | `?CAIStateGroup_MinionReactToUnconsciousPerson_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionReactToUnconsciousPerson@@UAEPAXI@Z` |
| 0x008FF152 | `?CAIStateGroup_MinionReactToEnemy_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionReactToEnemy@@UAEPAXI@Z` |
| 0x008FF2FE | `?CAIStateGroup_MinionSitAtSchool_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionSitAtSchool@@UAEPAXI@Z` |
| 0x00900981 | `?CAIStateGroup_MinionBehaviourGreetCreature_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionBehaviourGreetCreature@@UAEPAXI@Z` |
| 0x009009CE | `?CAIStateGroupBehaviourBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroupBehaviourBase@@UAEPAXI@Z` |
| 0x00900A91 | `?CAIStateGroup_MinionReactToBurglary_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionReactToBurglary@@UAEPAXI@Z` |
| 0x009010E8 | `?CAIStateGroup_BoastingCrowdMember_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BoastingCrowdMember@@UAEPAXI@Z` |
| 0x00901841 | `?CAIStateGroup_SleepOnFloor_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SleepOnFloor@@UAEPAXI@Z` |
| 0x00902849 | `?CAIStateGroup_MinionBehaviourSad_GetLeafConfrontationSpeech@@YIHXZ` | `?GetLeafConfrontationSpeech@CAIStateGroup_MinionBehaviourSad@@UBE?AW4EReactionSpeechType@@XZ` |
| 0x0090284D | `?CAIStateGroup_MinionBehaviourSad_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionBehaviourSad@@UAEPAXI@Z` |
| 0x0095E870 | `?IsStillValid@CAIStateGroup_BoastingCrowdMember@@QAEJXZ` | `?IsStillValid@CAIStateGroup_BoastingCrowdMember@@MBE_NXZ` |
| 0x008FDA2E | `?CAIStateGroup_WorkBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_G?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@@@UAEPAXI@Z` |

**Deleting destructors.** 10 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008FDA2E 0x008FF108 0x008FF152 0x008FF2FE 0x00900981 0x009009CE 0x00900A91 0x009010E8 0x00901841 0x0090284D. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008FD4D4 | CAIStateGroup_MinionReactToUnconsciousPerson CCharString | none |
| 0x008FD4E7 | CAIStateGroup_MinionReactToEnemy CCharString | none |
| 0x008FD5A8 | CAIStateGroup_MinionSitAtSchool CCharString | none |
| 0x008FDA2E | CAIStateGroupBase | none |
| 0x008FDAB5 | CAIStateGroup_StayNearSchool CCharString | none |
| 0x008FDAC8 | CAIStateGroupBase CAIStateGroup_StayNearSchool | none |
| 0x008FDFE0 | CAIStateGroup_MinionBehaviourGreetCreature CCharString | none |
| 0x008FDFF3 | CAIStateGroup_MinionBehaviourSad CCharString | none |
| 0x008FE006 | CAIStateGroupBase FableDestHost_008fe006 | none |
| 0x008FE036 | CAIStateGroup_MinionReactToBurglary CCharString | none |
| 0x008FE35B | CAIStateGroup_BoastingCrowdMember CCharString | none |
| 0x008FE534 | CAIStateGroup_SleepOnFloor CCharString | none |
| 0x008FF0E4 | CAIStateGroup_MinionReactToUnconsciousPerson | none |
| 0x008FF108 | CAIStateGroupBase | none |
| 0x008FF12E | CAIStateGroup_MinionReactToEnemy | none |
| 0x008FF152 | CAIStateGroupBase | none |
| 0x008FF2EC | CAIStateGroup_MinionSitAtSchool CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_UsesSeat | none |
| 0x008FFE18 | CAIStateGroup_StayNearSchool | none |
| 0x009002A5 | CAIStateGroup_SellToBuyer CAIStateGroup_WorkBase | none |
| 0x0090095D | CAIStateGroup_MinionBehaviourGreetCreature | none |
| 0x00900981 | CAIStateGroupBase | none |
| 0x009009A7 | CAIStateGroupBehaviourBase | none |
| 0x00900A6D | CAIStateGroup_MinionReactToBurglary | none |
| 0x00900A91 | CAIStateGroupBase | none |
| 0x009010C4 | CAIStateGroup_BoastingCrowdMember | none |
| 0x009010E8 | CAIStateGroupBase | none |
| 0x0090181D | CAIStateGroup_SleepOnFloor | none |
| 0x00901841 | CAIStateGroupBase | none |
| 0x009020F6 | CAIStateGroup_MinionReactToUnconsciousPerson | none |
| 0x0090210C | CAIStateGroup_MinionReactToEnemy | none |
| 0x009021A4 | CAIStateGroup_MinionSitAtSchool | none |
| 0x0090280F | CAIStateGroup_MinionBehaviourGreetCreature | none |
| 0x00902825 | CAIStateGroupBehaviourBase CAIStateGroup_MinionBehaviourSad | none |
| 0x009028A1 | CAIStateGroup_MinionReactToBurglary | none |
| 0x00902AA0 | CAIStateGroup_BoastingCrowdMember | none |
| 0x00902C13 | CAIStateGroup_SleepOnFloor | none |
| 0x00902E25 | CAIStateGroup_MinionBehaviourSad | none |
| 0x0090F7A0 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionSitAtSchool CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_UsesSeat CBaseIntelligentPointer CBaseObjectPointer CIntelligentPointer | none |
| 0x0090F7D0 | CAIStateGroupBase CAIStateGroup_MinionSitAtSchool CAIStateGroup_MinionSitOnSeatBase CAIStateGroup_UsesSeat CThingAICreature CThingCreatureBase CThingGameObject CThingObject CThingPhysical | CModeSitBase CModeSitChairStudious |
| 0x0090FC50 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionSitAtSchool CTCVillage CTCVillageMember CThingCreatureBase CThingCreatureHome | none |
| 0x0090FCD0 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionSitAtSchool CBaseIntelligentPointer CTCVillageMember CThing | none |
| 0x0090FD20 | CAIBrain CAIStateGroupBase CAIStateGroupBaseW CAIStateGroup_MinionSitAtSchool CAIStateGroup_MinionSitOnSeatBase CBaseIntelligentPointer CTCVillage CTCVillageMember | none |
| 0x0090FDB0 | C3DVector CAIBrain CAIStateGroupBase CAIStateGroup_MinionSitAtSchool CAIStateGroup_UsesSeat CCreatureActionBase CCreatureAction_PlayAnimation CMainGameComponent CSoundPair CTCVillage CTCVillageMember CThingCreatureBase CTimeOfDay CWorld | none |
| 0x009167F0 | C2DVector C3DVector CAIBrain CAIStateGroupBase CAIStateGroup_StayNearSchool CBaseIntelligentPointer CDefPointer CIntelligentPointerThing CMaterialDef CRefCounted CTCVillageMember CThing CThingBuilding CThingPos CThingSchoolKid | none |
| 0x00916910 | C2DVector C3DVector CAIBrain CAIStateGroupBase CAIStateGroup_StayNearSchool CAIStateGroup_StayNearSchoolU CDefPointer CIntelligentPointerConstThing CIntelligentPointerThing CMaterialDef CRefCounted CTCVillageMember CThing CThingBuilding CThingPos CThingSchoolKid | none |
| 0x009378F0 | CAIStateGroup_MinionReactToUnconsciousPerson | CTCDiscovery |
| 0x00937B10 | CAIStateGroup_MinionReactToUnconsciousPerson | CThingFilter_HasBeenDiscovered CThingFilter_IsAnAlly CThingFilter_IsUnconscious |
| 0x00937C20 | CAIStateGroup_MinionReactToUnconsciousPerson | CThingFilter_IsAnAlly CThingFilter_IsUnconscious |
| 0x00937D20 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionReactToUnconsciousPerson | none |
| 0x00937DA0 | CAIBrain CAIStateGroup_MinionReactToEnemy CThing CThingAICreature CThingCreatureBase CThingPhysical | none |
| 0x00937F70 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionReactToEnemy CTCEnemySource CThing | none |
| 0x009574D0 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionBehaviourGreetCreature CCharString CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair CThingAlive | none |
| 0x009575C0 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionBehaviourGreetCreature CTCGreetSource CThing | none |
| 0x00957F20 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionReactToBurglary CHomeOwner CPlayer CThingAICreature CThingBuilding CThingPos CWorld | none |
| 0x00958000 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionReactToBurglary CCharString CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair | none |
| 0x0095E790 | CAIBrain CAIStateGroup_BoastingCrowdMember CBaseIntelligentPointer CCrowdGroup CPlayer CTCBoastingCrowdControl CThingPlayerCreature | none |
| 0x0095E870 | CAIStateGroupBase CAIStateGroup_BoastingCrowdMember CTCBoastingCrowd | none |
| 0x0095E900 | C3DVector CAIBrain CAIStateGroup_BoastingCrowdMember CTCCreatureGroupBoastingCrowd CThing CThingCreatureBase pair | CTCCreatureNavigation |
| 0x0095EBF0 | CAIBrain CAIStateGroupBase CAIStateGroup_BoastingCrowdMember CTCBoastingCrowd | none |
| 0x00969A80 | CAIStateGroup_SleepOnFloor | none |
| 0x00969AE0 | CAIBrain CAIStateGroupBase CAIStateGroup_SleepOnFloor CBrainOutput CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair CTCCreatureModeManager CThingCreature | none |
| 0x00969CB0 | CAIBrain CAIStateGroup_SleepOnFloor CBrainOutput CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair CTCOccupiable CThingCreature | CModeSleepBed |
| 0x00969E70 | CAIStateGroup_SleepOnFloor | CThingFilter_IsMySleepPoint CThingFilter_IsOccupiableOccupied unary_negate |
| 0x0096F010 | CAIStateGroup_MinionBehaviourSad | none |
| 0x0096F020 | CAIStateGroup_MinionBehaviourSad CTCCreatureModeManager | none |
| 0x0096F030 | CAIStateGroup_MinionBehaviourSad CTCCreatureModeManager | none |
| 0x0096F050 | CAIBrain CAIStateGroupBehaviourBase CAIStateGroup_MinionBehaviourSad CCreatureActionBase CCreatureAction_PlayAnimation CIntelligentPointerThing CSoundPair | none |
| 0x0096F180 | C2DBoxI CAIBrain CAIStateGroupBase CAIStateGroup_MinionBehaviourSad CThingCreaturePos CThingFilter_IsDeadSpouse CThingSearchTools CWorld | none |
| 0x0096F240 | CAIStateGroup_MinionBehaviourSad | none |

**New headers** (one class each):

- engine/CAIStateGroup_BoastingCrowdMember.h
- engine/CAIStateGroup_MinionBehaviourGreetCreature.h
- engine/CAIStateGroup_MinionBehaviourSad.h
- engine/CAIStateGroup_MinionReactToBurglary.h
- engine/CAIStateGroup_MinionReactToEnemy.h
- engine/CAIStateGroup_MinionReactToUnconsciousPerson.h
- engine/CAIStateGroup_MinionSitAtSchool.h
- engine/CAIStateGroup_SleepOnFloor.h
- engine/CAIStateGroup_StayNearSchool.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroupBehaviourBase.h | FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_GETCREATUREMODEMANAGER | the protected accessor `GetCreatureModeManager`, expanded in 0x0096F020 and 0x0096F030 | 0x00902849 0x0096F010 0x0096F020 0x0096F030 0x0096F050 0x0096F180 0x0096F240 |
| engine/CAIStateGroup_SellToBuyer.h | FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_IMPLICIT_CTOR | takes the declaration of the constructor away (rule R1) | 0x009025B1 |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_SCHOOLTIMES | `GetSchoolTimes`, `IsTimeToGoToSchool` and `IsTeacherTeaching` | 0x0090FD20 0x0090FDB0 |

**9 new headers, one per class.** engine/CAIStateGroup_BoastingCrowdMember.h, engine/CAIStateGroup_MinionBehaviourGreetCreature.h, engine/CAIStateGroup_MinionBehaviourSad.h, engine/CAIStateGroup_MinionReactToBurglary.h, engine/CAIStateGroup_MinionReactToEnemy.h, engine/CAIStateGroup_MinionReactToUnconsciousPerson.h, engine/CAIStateGroup_MinionSitAtSchool.h, engine/CAIStateGroup_SleepOnFloor.h, engine/CAIStateGroup_StayNearSchool.h. Base class, own virtual functions with slot and access, members and names come from Ego_r.pdb; the slots were read from the class tables in Fable.exe by script. The offsets are those of Ego_r.pdb and of Fable.exe; FableWin.pdb has every member 4 bytes later. A static assertion holds the size. Functions that no row and no table needs are left out.

**Rule R1 (EXTRA_RULES.md, owner, 2026-12-06).** Both PDBs mark the default constructor and the destructor of these classes as compiler-generated, and each class has an `Alloc` factory. So the headers declare neither, the `Alloc` row relies on the implicit constructor, and the constructor's own row is a thin row of it. The flags were read from the class records of both PDBs.

| Class | Constructor | Ego_r.pdb | FableWin.pdb | `Alloc` row that writes it | Class table | Slot 0 |
|---|---|---|---|---|---|---|
| `CAIStateGroup_StayNearSchool` | 0x008FDAC8 | compiler-generated | compiler-generated | 0x008FFE18 | 0x01289970 | 0x008FFE3C |
| `CAIStateGroup_MinionReactToUnconsciousPerson` | 0x008FF0E4 | compiler-generated | compiler-generated | 0x009020F6 | 0x0128B4C4 | 0x008FF108 |
| `CAIStateGroup_MinionReactToEnemy` | 0x008FF12E | compiler-generated | compiler-generated | 0x0090210C | 0x0128B500 | 0x008FF152 |
| `CAIStateGroup_MinionSitAtSchool` | 0x008FF2EC | compiler-generated | compiler-generated | 0x009021A4 | 0x0128B674 | 0x008FF2FE |
| `CAIStateGroup_MinionBehaviourGreetCreature` | 0x0090095D | compiler-generated | compiler-generated | 0x0090280F | 0x0128C404 | 0x00900981 |
| `CAIStateGroup_MinionReactToBurglary` | 0x00900A6D | compiler-generated | compiler-generated | 0x009028A1 | 0x0128C4E0 | 0x00900A91 |
| `CAIStateGroup_BoastingCrowdMember` | 0x009010C4 | compiler-generated | compiler-generated | 0x00902AA0 | 0x0128C948 | 0x009010E8 |
| `CAIStateGroup_SleepOnFloor` | 0x0090181D | compiler-generated | compiler-generated | 0x00902C13 | 0x0128CD8C | 0x00901841 |
| `CAIStateGroup_MinionBehaviourSad` | 0x00902825 | compiler-generated | compiler-generated | 0x00902E25 | 0x0128D11C | 0x0090284D |

**10 deleting destructors get the names.** Slot 0 of the tables was bound to the name of its class, but the home of the function had another one, which no PDB has. The name now is the one VC7.1 gives the function; the class comes from the RTTI of the table.

**52 rows leave their local classes.** They include the shared headers of the state group, the brain, the creature and the components they read; their own functions keep their bytes.

**Deleting destructors of the pointer members.** In Fable.exe those of `CIntelligentPointer<CThing>` and `<const CThing>` are speed-mode code; the `Alloc` files are size-mode code. 6 files name the item type before engine/CIntelligentPointer_SpeedDeletingDtor.h, so the copy in their objects equals the home.

**Two functions of `MinionBehaviourSad`.** 0x00902849 is `?GetLeafConfrontationSpeech@CAIStateGroup_MinionBehaviourSad@@UBE?AW4EReactionSpeechType@@XZ` in both PDBs; the home had a free function name. 0x0096F180 `FoundDeadSpouse` calls the search 0x0096F260 with its body in view, as in the header of retail: VC7.1 then knows that the call keeps no pointer to the local variable and reads it after the constructor of the pointer object, as Fable.exe does.

**The base class `CAIStateGroupBehaviourBase`.** Slot 0 of its table 0x0128C444 (0x009009CE) and its destructor 0x008FE006 had free function names. Both are compiler-generated in the PDBs; the object of 0x00902E25 writes them, and their rows include that file. The two callers of 0x008FE006 are 0x009009CE and 0x0090284D, both in this kit.

**Constructor of the base class.** 0x009009A7 is `CAIStateGroupBehaviourBase::CAIStateGroupBehaviourBase()`. Ego_r.pdb and FableWin.pdb both mark the constructor compiler-generated, so the class declares none (the rule for all classes of 2026-12-26). The object of 0x00902E25 writes it, byte for byte; the row is a thin row of that file.

**0x008FDA2E** is the deleting destructor of `CAIStateGroup_WorkBase<CAIStateGroupBase>`; the object of 0x008FFE18 writes it, and the row is a thin row of that file.

**`CThingFilter_IsRelatedTo` stays a class of the row 0x0096F180.** `local_models.py` asks about it. There is no shared header for this filter; at HEAD the home of its operator 0x006A8880 has it as a class of its own too. Its record is the same in Ego_r.pdb and FableWin.pdb and the row follows it: 4 bytes, one member `const CThing& Thing` at +0, a written constructor from `const CThing&`, and `operator()`. The two other rows with the class (0x006A8880, 0x0096F260) are not changed; a shared header for all three is later work.

**One PDB.** `IsTeacherTeaching`, `GetVillageTime` and `GetDaySpeed` stand in FableWin.pdb only; 0x0090FDB0 expands them.

**Section alignment.** 12 rows had 16-byte alignment and have 1 now, because the files are size-mode code like the functions around them in Fable.exe. None of the addresses is a multiple of 16.

**0x009002A5, the constructor of `CAIStateGroup_SellToBuyer`, and its `Alloc` 0x009025B1.** 0x008FDA2E takes the name of the deleting destructor of `CAIStateGroup_WorkBase<CAIStateGroupBase>`. The object of 0x009002A5 had an unused copy under that name with 30 bytes instead of 28, from a local form of the template, and class tables with one slot. Both PDBs mark this constructor as compiler-generated and the class has an `Alloc` factory (rule R1), so the row is a thin row of 0x009025B1 now. A switch in engine/CAIStateGroup_SellToBuyer.h, off by default, takes the declaration of the constructor away for that file; `Alloc` still jumps to the constructor (0x009025BF). The object writes the constructor, the deleting destructor 0x009002C9, the copy of 0x008FDA2E and the class tables 0x01289890 and 0x0128BF84 as Fable.exe has them.

| Constructor | Class | Ego_r.pdb | FableWin.pdb | `Alloc` row | Place of expansion | Other functions of Fable.exe that store the class table 0x0128BF84 |
|---|---|---|---|---|---|---|
| 0x009002A5 | `CAIStateGroup_SellToBuyer` | compiler-generated | compiler-generated | 0x009025B1 | not expanded: jump to the constructor at 0x009025BF | none |

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** The head comments of 27 rows are corrected (106 lines, no line added or removed): notes such as "no engine header for this class" and "layout local" name the shared header now, old member names are the names of the headers (`PPerson` is `PUnconsciousPerson`, `PDeadSpouse` is `PSadBecauseOfThing`, `PCreatureToGreet` is `PTarget`), callees have their PDB names, and notes on the shape describe the present text. The objects of these 27 rows are the same with the old and the new comments, section by section (`objcmp.py`).

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008FDAC8, 0x008FF0E4, 0x008FF12E, 0x008FF2EC, 0x009002A5, 0x0090095D, 0x009009A7, 0x00900A6D, 0x009010C4, 0x0090181D, 0x00902825, 0x00916910.
- Slot names against the homes: all 806 slots of the 16 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x009378F0: `??$GetDef@VCMessageEventDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCMessageEventDef@@@@@Z` (home 0x007923C0, 112 bytes)
  - 0x00969E70: `??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_IsMySleepPoint@@` (home 0x00969FB0, 752 bytes)

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0082D2D0: 0x00512410, 0x0065F056, 0x007F50B0, 0x0090C2D0, 0x00917A10, 0x00946B50; 0x0097E380: 0x00911630, 0x0093A080; 0x01237F1C: 21 rows.
- The two homes 0x007923C0 and 0x007841C0 have another spelling than the PDB name that their callers in this kit use (section 4, stand-ins); they belong in a name kit.
- Three rows keep a class of their own although a shared header exists, as at HEAD. They are callees' classes, not classes of the tables of this kit:
  - 0x009378F0 `CTCDiscovery`: engine/CTCDiscovery.h has the same member at +0x0c and the same two functions, so it fits; the row was not changed for it here.
  - 0x0095E900 `CTCCreatureNavigation`: engine/CTCCreatureNavigation.h declares both functions that the row calls, `GetNearbyDirectedPosition` behind the switch `FABLE_RETAIL_CTCCREATURENAVIGATION_NEARBYDIRECTED`; not changed here either.
  - 0x00969CB0 `CModeSleepBed`: engine/NCreatureMode_CModeSleepBed.h does not fit yet. Its constructor is written inline, and Fable.exe calls 0x0084B7C0 from this row; the header needs a switch that only declares the constructor.
- The other base classes without an `Alloc` factory and the constructors that the PDBs mark as written follow in a later kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 75.
- Behaviour tests (`logs/kit_tests.log`): 75 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 75 rows pass, 0 stop.
- Call targets (step 4c): C_AISTATE_7: 478 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out. The two are calls with the PDB name whose homes still have an older spelling, as at HEAD: 0x009378F0 calls `CDefinitionManager::GetDef<CMessageEventDef>` 0x007923C0 (home `GetDef_007923c0`), and 0x0095E900 calls `CTCCreatureGroupBoastingCrowd::CurrentStateIsOffPodiumType` 0x007841C0 (home in a class `CTCCreatureGroupBoastingCrowd_Retail`). The addresses are those of Fable.exe.
- Row data (step 4d): C_AISTATE_7: 75 rows read, 35 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 75 row objects, 0 clashes; 48 new self names, 8 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 10. All ten are one call: the deleting destructors 0x009009CE and 0x0090284D, in the six objects that hold them, call `CAIStateGroupBehaviourBase::~CAIStateGroupBehaviourBase` 0x008FE006 by the name that this kit gives it; the list of landed names has the old one until the kit lands.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_AISTATE_7 renamed homes 47 call sites 20 groups to look at 0
- Local classes (`local_models.py`): 75 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 474 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 21 homes, 0x008FDA2E, 0x008FDAC8, 0x008FE006, 0x008FF0E4, 0x008FF108, 0x008FF12E, 0x008FF152, 0x008FF2FE, 0x009002A5, 0x0090095D, 0x00900981, 0x009009A7, 0x009009CE, 0x00900A6D, 0x00900A91, 0x009010C4, 0x009010E8, 0x0090181D, 0x00901841, 0x00902825, 0x0090284D, go from strong to pick-any: 10 deleting destructors, 11 with the reason in HOME_CHANGE.tsv (0x008FDAC8, 0x008FE006, 0x008FF0E4, 0x008FF12E, 0x009002A5, 0x0090095D, 0x009009A7, 0x00900A6D, 0x009010C4, 0x0090181D, 0x00902825).
- Full gate, all steps, on this stage: GATES_PASS on 620602b887 (`logs/land_check.log`).

## Landing

- Queue subject: land: 9 AI state groups get their PDB classes in shared headers, and their class tables come from the Alloc files, 75 rows
- Body: Each of these AI state groups now has one shared header with its base class, its own virtual functions and its members as in Ego_r.pdb. Every row of the class uses it. The object of the Alloc function writes the constructor, the class table with all slots of Fable.exe and the deleting destructor; the rows of these functions include that file.
