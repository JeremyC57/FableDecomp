# C_OTHTAB_2: animation states and entity events write whole class tables, 61 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

61 rows. 14 functions take another name; the others keep theirs and only call by better names. Shared headers: 8 edited, 5 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_OTHTAB_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0070CAD0 | `CIVTypedPointer<C3DAnimationStateBase> CAnimSet::GetLastMeshAnim(void) const` | `CIVCountedPointer<C3DAnimationStateBase> CAnimSet::GetStartMeshAnim(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0070CC70 | `CIVTypedPointer<C3DAnimationStateBase> CAnimSet::GetStartMeshAnim(void) const` | `CIVCountedPointer<C3DAnimationStateBase> CAnimSet::GetEndMeshAnim(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007108E0 | `void * CLandscapeBackgroundPatch_vector_deleting_destructor(CLandscapeBackgroundPatch *...` | `void * C3DAnimationTransitionState::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00710900 | `CHitLocation::~CHitLocation(void)` | `C3DAnimationTransitionState::~C3DAnimationTransitionState(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00811BE0 | `NEntityEvents::CEventHitBase::~CEventHitBase(void)` | `NEntityEvents::CEventHitBase::~CEventHitBase(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00812320 | `void * CEventHitBySpecialAbility_scalar_deleting_destructor(CEventHitBySpecialAbility *...` | `void * NEntityEvents::CEventHitBySpecialAbility::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0083AF30 | `CEventHitBy::CEventHitBy(CHitParameters *)` | `NEntityEvents::CEventHitBy::CEventHitBy(CHitParameters const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0083B0F0 | `void * CEventHitBy::ScalarDeletingDestructor(unsigned int)` | `void * NEntityEvents::CEventHitBy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00982320 | `NEntityEvents::CEventVillagerInteraction::CEventVillagerInteraction(void *, CIVCountedP...` | `NEntityEvents::CEventVillagerInteraction::CEventVillagerInteraction(CThingAICreature *, CDefPointer<CVillagerInteractionsDef const> const &, long)` | FableWin.pdb, Ego_d.pdb |
| 0x009825A0 | `void * CEventVillagerInteraction_scalar_deleting_destructor(CEventVillagerInteraction *...` | `void * NEntityEvents::CEventVillagerInteraction::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009825C0 | `CEvent_009825c0::~CEvent_009825c0(void)` | `NEntityEvents::CEventVillagerInteraction::~CEventVillagerInteraction(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00A3BE70 | `C3DAnimationTransitionState::C3DAnimationTransitionState(CIVCountedPointer const &, CIV...` | `C3DAnimationTransitionState::C3DAnimationTransitionState(CIVCountedPointer<C3DAnimationStateBase> const &, CIVCountedPointer<C3DAnimationStateBase> const &, float)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A3D440 | `void * CSharedData_scalar_deleting_destructor(CSharedData *, int, unsigned int)` | `void * C3DAnimationBlendState::CSharedData::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B84070 | `void * CIVCountedPointeeBase_Derived_00b84070::`scalar deleting dtor'(unsigned int)` | `void * CEnginePrimitiveSimulationInfo::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x007BEFF0 | `CThing * NThingShot::CTCShotDefinitionBase::GetPWeapon(void) const` | 0x00811760 |
| 0x00811760 | `NEntityEvents::CEventHitBase::CEventHitBase(CHitParameters const &)` | 0x0083AF30 |
| 0x00A01B90 | `void CBaseIntelligentPointer::SetPItem(CBaseObject *)` | 0x008110A0, 0x0084AE00, 0x00982320 |
| 0x00A3D460 | `C3DAnimationBlendState::CSharedData::~CSharedData(void)` | 0x00A3D440 |
| 0x00B83DF0 | `std::vector<CCountedPointer<CEngineSimulationBase>>::~vector<CCountedPointer<CEngineSimulationBase>>(void)` | 0x00B84070 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x00915290 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x008110A0, 0x008448E0, 0x0084AE00 |
| 0x0123E7E0 | `const CIntelligentPointer<CThingAICreature>::`vftable'` | 0x00982320 |
| 0x01272FA8 | `const NEntityEvents::CEventHitBy::`vftable'` | 0x0083AF30 |
| 0x013BAC20 | `std::vector<std::_List_iterator<CAnimSet, std::_Const_traits<CAnimSet>>> `private: C3DAnimationBlendState __thiscall ...` | 0x01229630 |

**Catalog.** The class in the Module field changes for two rows (CATALOG_EDITS.tsv); no compiler flag changes: 0x00710900 CHitLocation -> C3DAnimationTransitionState, 0x009825C0 CEvent_009825c0 -> NEntityEvents::CEventVillagerInteraction.

**Not a plain rename.** Most of these rows were landed with small local classes. The base class of the entity events had one slot in them where Fable.exe has five, the animation states had one or two of six, and some callees had a made-up name. A call through a missing slot would read the bytes behind the table. The kit has 61 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122FFCC | `CAnimFilterBase` | 3 | 3 | 1 | 3 | 0 | 0x0087F3A0 |
| 0x0122FFDC | `CAnimFilterNoGroup` | 3 | 3 | 1 | 3 | 0 | 0x0087F3A0 |
| 0x012354D0 | `CIVCountedPointeeBase` | 2 | 1, 2 | 0, 1, 2 | 2 | 0 | 21 rows |
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 0x0087FED0 0x00915290 0x009156C0 |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0, 1 | 1 | 0 | 14 rows |
| 0x0123E7E0 | `CIntelligentPointer<CThingAICreature>` | 1 | - | - | 1 | 0 | 0x00982320 0x009825A0 0x009825C0 |
| 0x01249F34 | `C3DAnimationStateBase` | 6 | 1 to 6 | 0 to 6 | 6 | 0 | 15 rows |
| 0x01249F50 | `C3DAnimationState` | 6 | 1 to 6 | 0 to 6 | 6 | 0 | 13 rows |
| 0x0124F2C4 | `NEntityEvents::CEventBase` | 5 | 1, 2 | 1 | 5 | 0 | 33 rows |
| 0x0125AAF4 | `NEntityEvents::CEventDied` | 5 | 1 | 0 | 5 | 0 | 0x00669300 0x00669360 |
| 0x0125C1CC | `NEntityEvents::CEventCutSceneAnimEvent` | 5 | 1 | 0, 1 | 5 | 0 | 0x00694020 0x006957E0 |
| 0x0125C820 | `NEntityEvents::CEventItemUsed` | 5 | 1 | 0, 1 | 5 | 0 | 0x0069FE60 0x006A0750 |
| 0x01265128 | `C3DAnimationStateAlpha` | 6 | 1 to 6 | 0 to 3 | 6 | 0 | 0x00A3C3B0 0x00A3CB90 0x00A3CBE0 0x00A3CC30 0x00A3D060 0x00A3D190 0x00A3D570 0x00A9F0D0 |
| 0x01265144 | `C3DAnimationTransitionState` | 6 | 2, 6 | 1, 2 | 6 | 0 | 0x007108E0 0x00A3BE70 0x00A3BF10 |
| 0x01272344 | `NEntityEvents::CEventHitBase` | 6 | 1 | 0, 1 | 6 | 0 | 0x00811760 0x00811BE0 0x00811C30 |
| 0x01272390 | `NEntityEvents::CEventHitThing` | 5 | 1 | 1 | 5 | 0 | 0x008110A0 |
| 0x012723F0 | `NEntityEvents::CEventHitBySpecialAbility` | 6 | - | - | 6 | 0 | 0x00812320 |
| 0x01272FA8 | `NEntityEvents::CEventHitBy` | 6 | 1 | 1 | 6 | 0 | 0x0083AF30 0x0083B0F0 |
| 0x01273014 | `NEntityEvents::CEventTriggered` | 5 | 1 | 0 | 5 | 0 | 0x0083CF20 |
| 0x01274210 | `NEntityEvents::CEventReceivedMoney` | 5 | 1 | 1 | 5 | 0 | 0x0084AE00 |
| 0x01274228 | `NEntityEvents::CEventTalkedTo` | 5 | 1 | 0 | 5 | 0 | 0x0084AF90 |
| 0x01274258 | `NEntityEvents::CEventOpenedChest` | 5 | 1 | 0, 1 | 5 | 0 | 0x008448E0 0x0084B080 |
| 0x01274270 | `NEntityEvents::CEventTalkedToAnyone` | 5 | 1 | 0 | 5 | 0 | 0x0084B100 0x0084B150 |
| 0x01277B5C | `NEntityEvents::CEventKicked` | 5 | 2 | 0 | 5 | 0 | 0x0087F3A0 |
| 0x01277CA8 | `NEntityEvents::CEventKillLocked` | 5 | 1 | 0 | 5 | 0 | 0x0087FED0 |
| 0x012781B0 | `NEntityEvents::CEventHeroHasBeenSpottedPickpocketing` | 5 | 1 | 0 | 5 | 0 | 0x008AB7B0 0x008AB810 |
| 0x012781C8 | `NEntityEvents::CEventHeroHasBeenSpottedPickingLock` | 5 | 1 | 0 | 5 | 0 | 0x008AB840 0x008AB8A0 |
| 0x012781E0 | `NEntityEvents::CEventHeroHasBeenSpottedStealing` | 5 | 1 | 0 | 5 | 0 | 0x008AB8D0 0x008AB930 |
| 0x0127F2C0 | `NEntityEvents::CEventFiredShot` | 5 | 1 | 0 | 5 | 0 | 0x008BFE20 0x008BFE80 |
| 0x0128FA80 | `NEntityEvents::CEventChildHurtGoToMother` | 5 | 1 | 0, 1 | 5 | 0 | 0x00915290 0x009156C0 0x00915720 |
| 0x012995A8 | `NEntityEvents::CEventVillagerInteraction` | 5 | 1 | 1 | 5 | 0 | 0x00982320 0x009825A0 0x009825C0 |
| 0x0129D1F8 | `C3DAnimationBlendState::CSharedData` | 2 | - | - | 2 | 0 | 0x00A3D440 |
| 0x0129DC68 | `CPhysicsMesh` | 2 | 1 | 0 | 2 | 0 | 0x00A6D550 |
| 0x012A398C | `CEnginePrimitiveSimulationInfo` | 2 | 2 | 1 | 2 | 0 | 0x00B81E00 0x00B84070 |

**Renamed homes.** 14 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0070CAD0 | `?GetLastMeshAnim@CAnimSet@@QBE?AU?$CIVTypedPointer@VC3DAnimationStateBase@@@@XZ` | `?GetStartMeshAnim@CAnimSet@@QBE?AV?$CIVCountedPointer@VC3DAnimationStateBase@@@@XZ` |
| 0x0070CC70 | `?GetStartMeshAnim@CAnimSet@@QBE?AU?$CIVTypedPointer@VC3DAnimationStateBase@@@@XZ` | `?GetEndMeshAnim@CAnimSet@@QBE?AV?$CIVCountedPointer@VC3DAnimationStateBase@@@@XZ` |
| 0x007108E0 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | `??_GC3DAnimationTransitionState@@UAEPAXI@Z` |
| 0x00710900 | `??1CHitLocation@@QAE@XZ` | `??1C3DAnimationTransitionState@@UAE@XZ` |
| 0x00811BE0 | `??1CEventHitBase@NEntityEvents@@QAE@XZ` | `??1CEventHitBase@NEntityEvents@@UAE@XZ` |
| 0x00812320 | `?CEventHitBySpecialAbility_scalar_deleting_destructor@@YIPAXPAUCEventHitBySpecialAbility@@HI@Z` | `??_GCEventHitBySpecialAbility@NEntityEvents@@UAEPAXI@Z` |
| 0x0083AF30 | `??0CEventHitBy@@QAE@PAVCHitParameters@@@Z` | `??0CEventHitBy@NEntityEvents@@QAE@ABVCHitParameters@@@Z` |
| 0x0083B0F0 | `?ScalarDeletingDestructor@CEventHitBy@@QAEPAXI@Z` | `??_GCEventHitBy@NEntityEvents@@UAEPAXI@Z` |
| 0x00982320 | `??0CEventVillagerInteraction@NEntityEvents@@QAE@PAXABUCIVCountedPointer@@J@Z` | `??0CEventVillagerInteraction@NEntityEvents@@QAE@PAVCThingAICreature@@ABV?$CDefPointer@$$CBVCVillagerInteractionsDef@@@@J@Z` |
| 0x009825A0 | `?CEventVillagerInteraction_scalar_deleting_destructor@@YIPAXPAUCEventVillagerInteraction@@HI@Z` | `??_GCEventVillagerInteraction@NEntityEvents@@UAEPAXI@Z` |
| 0x009825C0 | `??1CEvent_009825c0@@QAE@XZ` | `??1CEventVillagerInteraction@NEntityEvents@@UAE@XZ` |
| 0x00A3BE70 | `??0C3DAnimationTransitionState@@QAE@ABUCIVCountedPointer@@0M@Z` | `??0C3DAnimationTransitionState@@QAE@ABV?$CIVCountedPointer@VC3DAnimationStateBase@@@@0M@Z` |
| 0x00A3D440 | `?CSharedData_scalar_deleting_destructor@@YIPAXPAUCSharedData@@HI@Z` | `??_GCSharedData@C3DAnimationBlendState@@UAEPAXI@Z` |
| 0x00B84070 | `??_GCIVCountedPointeeBase_Derived_00b84070@@UAEPAXI@Z` | `??_GCEnginePrimitiveSimulationInfo@@UAEPAXI@Z` |

**Deleting destructors.** 6 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x007108E0 0x00812320 0x0083B0F0 0x009825A0 0x00A3D440 0x00B84070. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00669300 | CEventBase CEventDied | none |
| 0x00669360 | CEventBase CEventDied | none |
| 0x00694020 | CEventBase CEventCutSceneAnimEvent | CActionEventPointer CActionEventVector CCreatureActionBase CDispatchActionEventIfActivationFrame CIsActionEventDone CMainGameComponent CSoundInit CSoundPair CTCEntityEvents CTCSoundPlayer CThing SCutSceneNode SCutSceneTree SRandomTag |
| 0x006957E0 | CCharString CEventBase CEventCutSceneAnimEvent | none |
| 0x0069FE60 | CEventBase CEventItemUsed | CCreatureActionBase CCreatureAction_UseObject CTCActionUse CTCActionUseScriptedHook CTCEntityEvents |
| 0x006A0750 | CEventBase CEventItemUsed | none |
| 0x0070BE40 | CAnimateThing | none |
| 0x0070C900 | C3DAnimationState C3DAnimationStateBase C3DAnimationTransitionState CAnimSet CIVCountedPointeeBase CIVCountedPointer CTransitionBlendAlpha _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x0070CAD0 | C3DAnimationState C3DAnimationStateBase C3DAnimationTransitionState CAlphaVector CAnimSet CIVCountedPointeeBase CIVCountedPointer CIVTypedPointer CShortVector CTransitionBlendAlpha | none |
| 0x0070CC70 | C3DAnimationState C3DAnimationStateBase C3DAnimationTransitionState CAlphaVector CAnimSet CIVCountedPointeeBase CIVCountedPointer CIVTypedPointer CShortVector CTransitionBlendAlpha | none |
| 0x00710560 | C3DAnimationStateBase C3DAnimationTransitionState CIVCountedPointeeBase CIVCountedPointer | none |
| 0x007108E0 | CLandscapeBackgroundPatch | none |
| 0x00710900 | CHitLocation CIVCountedPointeeBase CIVCountedPointer | none |
| 0x008110A0 | CBaseIntelligentPointer CEventBase_NEntityEvents CEventHitThing CIntelligentPointer | none |
| 0x00811760 | CBaseIntelligentPointer CEventBase CEventHitBase CHitParameters CIntelligentPointer CTCWeaponHolder_77 CThing | none |
| 0x00811BE0 | CCountedPointer_00811be0 CEventBase CEventHitBase SCountBlock_00811be0 | none |
| 0x00811C30 | CCountedPointer_00811c30 CEventBase CEventHitBase SCountBlock_00811c30 | none |
| 0x00812320 | CEventHitBySpecialAbility | none |
| 0x0083AF30 | CEventHitBase CEventHitBy | none |
| 0x0083B0F0 | CEventHitBy | none |
| 0x0083CF20 | CEventBase CEventTriggered | none |
| 0x008448E0 | CEventBase CEventOpenedChest CIntelligentThingPointer | CTCChest CTCEntityEvents CTCInterface8 |
| 0x0084AE00 | CBaseIntelligentPointer CEventBase_NEntityEvents CEventReceivedMoney CIntelligentPointer | none |
| 0x0084AF90 | CEventBase CEventTalkedTo | none |
| 0x0084B080 | CEventBase CEventOpenedChest | none |
| 0x0084B100 | CEventBase CEventTalkedToAnyone | none |
| 0x0084B150 | CEventBase CEventTalkedToAnyone | none |
| 0x0087FED0 | CEventBase CEventKillLocked | none |
| 0x008AB7B0 | CEventBase CEventHeroHasBeenSpottedPickpocketing | none |
| 0x008AB810 | CEventBase CEventHeroHasBeenSpottedPickpocketing | none |
| 0x008AB840 | CEventBase CEventHeroHasBeenSpottedPickingLock | none |
| 0x008AB8A0 | CEventBase CEventHeroHasBeenSpottedPickingLock | none |
| 0x008AB8D0 | CEventBase CEventHeroHasBeenSpottedStealing | none |
| 0x008AB930 | CEventBase CEventHeroHasBeenSpottedStealing | none |
| 0x008BFE20 | CEventBase CEventFiredShot | none |
| 0x008BFE80 | CEventBase CEventFiredShot | none |
| 0x00915290 | CEventBase CEventChildHurtGoToMother CIntelligentPointerConstThing | CAIBrain CAIStateGroupBase CAIStateGroupBaseW CAIStateGroup_KidHurtSelfRunToMother CFilter_Bind2 CFilter_Bind3 CIntelligentPointerThing CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CTCEntityEvents CThingKid CWorld |
| 0x009156C0 | CEventBase CEventChildHurtGoToMother | none |
| 0x00915720 | CEventBase CEventChildHurtGoToMother | none |
| 0x00982320 | CBaseIntelligentPointer CEventBase_NEntityEvents CEventVillagerInteraction CIVCountedPointeeBase CIVCountedPointer CIntelligentPointer | none |
| 0x009825A0 | CEventVillagerInteraction | none |
| 0x009825C0 | CEventBase CEvent_009825c0 CIVCountedPointeeBase CIVCountedPointer | none |
| 0x00A3BE70 | C3DAnimationStateBase C3DAnimationTransitionState CIVCountedPointeeBase CIVCountedPointer | none |
| 0x00A3C260 | C3DAnimationBlendState C3DAnimationState C3DAnimationStateBase CIVCountedPointeeBase CIVCountedPointer CSharedData | none |
| 0x00A3CB90 | C3DAnimationState C3DAnimationStateAlpha CIVCountedPointeeBase | __false_type |
| 0x00A3CBE0 | C3DAnimationState C3DAnimationStateAlpha CIVCountedPointeeBase | __false_type |
| 0x00A3CC30 | C3DAnimationState C3DAnimationStateAlpha CIVCountedPointeeBase | __false_type |
| 0x00A3D060 | C3DAnimationState C3DAnimationStateAlpha CIVCountedPointeeBase | _STLP_alloc_proxy _Vector_base __false_type allocator vector |
| 0x00A3D190 | C3DAnimationState C3DAnimationStateAlpha CIVCountedPointeeBase | _STLP_alloc_proxy _Vector_base __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag output_iterator_tag random_access_iterator_tag vector |
| 0x00A3D440 | CSharedData | none |
| 0x00A3D460 | CBlendEntry CBlendEntryVector CCountedPointerData CDeletable CIVCountedPointeeBase CIVObject CIVPointer CSharedData SCountedBlock | none |
| 0x00A3D570 | C3DAnimationState C3DAnimationStateAlpha C3DAnimationStateBase CIVCountedPointeeBase | _STLP_alloc_proxy allocator vector |
| 0x00A6D550 | CIVCountedPointeeBase | C2DLineF C3DBoundingBox C3DBoundingSphere C3DDummyObject C3DHelperPoint C3DMeshVolume C3DTriangle2 CArray CCharString CCircle CCompareString CKeyPairCompareLess CMatrix3x4 CPhysicsMesh CVectorMap _STLP_alloc_proxy _Vector_base __false_type allocator pair vector |
| 0x00A9F0D0 | C3DAnimationState C3DAnimationStateAlpha C3DAnimationStateBase CIVCountedPointeeBase | C3DAnimationBlendState C3DAnimationManager CAnimationBank CCharString CLipSyncFrameData CLipSyncPhoneme CMeshDataBank |
| 0x00B81E00 | CEnginePrimitiveSimulationInfo CIVCountedPointeeBase | none |
| 0x00B84070 | CIVCountedPointeeBase CIVCountedPointeeBase_Derived_00b84070 CListMember_00b83df0 | none |
| 0x01229630 | C3DAnimationBlendState CAnimateThing _Const_traits _List_iterator _STLP_alloc_proxy _Vector_base allocator vector | none |

**New headers** (one class each):

- engine/NEntityEvents_CEventChildHurtGoToMother.h
- engine/NEntityEvents_CEventCutSceneAnimEvent.h
- engine/NEntityEvents_CEventHeroHasBeenSpottedPickingLock.h
- engine/NEntityEvents_CEventHeroHasBeenSpottedPickpocketing.h
- engine/NEntityEvents_CEventTalkedToAnyone.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/C3DAnimationBlendState.h | FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA_ACCESS | the private class `CSharedData` can be named by the helper that makes the compiler write its destructor | 0x00A3D460 |
| engine/C3DAnimationBlendState.h | FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SKELETALMORPH_POINTER_SIZE_BODY | `ReleaseData` and the destructor of `CCountedPointer<const C3DSkeletalMorph>` as size-mode code (homes 0x005BA0CC and 0x005BA4E5) | 0x00A3D460 |
| engine/CAnimateThing.h | FABLE_RETAIL_CANIMATETHING_PROGRESSFROMALPHA_DECL | `GetProgressFromAlpha` is declared and not written in the class | 0x0070D940 |
| engine/CEnginePrimitiveSimulationInfo.h | FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL | the declaration of the constructor 0x00B81E00 | 0x00B81E00 |
| engine/NEntityEvents_CEventChildHurtGoToMother.h | FABLE_RETAIL_CEVENTCHILDHURTGOTOMOTHER_CTOR_FORCEINLINE | the constructor 0x009156C0 is expanded in 0x00915290, as in Fable.exe | 0x00915290 |
| engine/NEntityEvents_CEventDied.h | FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE | the class on the base `CEventBase` with its five slots, and its own virtual functions | 0x00669300 0x00669360 |
| engine/NEntityEvents_CEventFiredShot.h | FABLE_RETAIL_CEVENTFIREDSHOT_CANONICAL_BASE | the class on the base `CEventBase` with its five slots, and its own virtual functions | 0x008BFE20 0x008BFE80 |
| engine/NEntityEvents_CEventHeroHasBeenSpottedStealing.h | FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE | the class on the base `CEventBase` with its five slots, and its own virtual functions | 0x008AB8D0 0x008AB930 |
| engine/NEntityEvents_CEventHitBase.h | FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR | the empty destructor of `CEventBase` in the class; 0x00811BE0 and 0x009825C0 have it expanded | 0x00811760 0x00982320 |
| engine/NEntityEvents_CEventVillagerInteraction.h | FABLE_RETAIL_CEVENTVILLAGERINTERACTION_IMPLICIT_DTOR | the destructor is left to the compiler | 0x00982320 |

**Not plain renames.** These homes change their signature, their class or what they are, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x00710900 | `CHitLocation::~CHitLocation` | `C3DAnimationTransitionState::~C3DAnimationTransitionState`, reached from slot 0 of its table 0x01265144 |
| 0x0070CAD0, 0x0070CC70 | `CAnimSet::GetLastMeshAnim`, `CAnimSet::GetStartMeshAnim` | `GetStartMeshAnim`, `GetEndMeshAnim`: the first reads the previous percentage and alpha, the second the current ones, and Start stands before End in both PDBs. The debug build agrees: in ego_r.exe 0x00575DB0 (`GetStartMeshAnim`) reads +0x28 `LastPercentageComplete` and 0x00575F50 (`GetEndMeshAnim`) reads +0x24 `CurrentPercentageComplete`, as the two functions of Fable.exe do |
| 0x00811BE0 | `CEventHitBase::~CEventHitBase`, not virtual | the same, virtual (both PDBs) |
| 0x0083AF30 | `CEventHitBy(CHitParameters*)`, no namespace | `NEntityEvents::CEventHitBy(const CHitParameters&)` |
| 0x0083B0F0, 0x00812320, 0x009825A0 | plain functions that call a `Dtor` | the deleting destructors of `CEventHitBy`, `CEventHitBySpecialAbility` and `CEventVillagerInteraction`, slot 0 of tables 0x01272FA8, 0x012723F0 and 0x012995A8 |
| 0x00982320 | constructor with `void*` and a local counted pointer | the PDB form with `CThingAICreature*` and `const CDefPointer<const CVillagerInteractionsDef>&` |
| 0x009825C0 | `CEvent_009825c0::~CEvent_009825c0` | the destructor of `CEventVillagerInteraction` |

**A wrong member read, corrected.** 0x00811760, the constructor of `CEventHitBase`, read the pointer at +0x58 of `CHitParameters` as the thing that hits. The layout of the class (Ego_r.pdb, landed header) has `PThingHitting` at +0x50 and `PWeapon` at +0x58. So the constructor asks whether the weapon is a shot, and if it is, takes the weapon of the shot (`CTCShotDefinitionBase::GetPWeapon` 0x007BEFF0; the row called a made-up class `CTCWeaponHolder_77`). The bytes are the same.

**Functions of one file.** 0x0069FE60 (`CCreatureAction_UseObject::PerformAction`) has the constructor 0x006A0750 of `CEventItemUsed` expanded, and 0x008448E0 (`CCreatureAction_OpenChest::PerformAction`) that of `CEventOpenedChest`, 0x0084B080. Each pair is one unit now: the constructor is a plain function defined before its caller, the compiler expands it, and there is one strong definition. 0x00915290 (`CAIStateGroup_KidHurtSelfRunToMother::SendMessageToMother`) has the constructor 0x009156C0 of `CEventChildHurtGoToMother` expanded; that constructor is an inline member of the class (next item), so the row uses the opt-in FABLE_RETAIL_CEVENTCHILDHURTGOTOMOTHER_CTOR_FORCEINLINE, and 0x009156C0 is the copy the compiler leaves beside it. 0x00811760, 0x00811BE0 and 0x00811C30 are one unit too: the deleting destructor of `CEventHitBase` has the destructor expanded in Fable.exe.

**Homes that become pick-any (rule of 2026-12-19).** All five, and 0x00710560 (below), are on the MAY list of home_change.py.

- 0x00710900 `~C3DAnimationTransitionState`, 0x00A3D460 `~CSharedData` and 0x009825C0 `~CEventVillagerInteraction`: the type records of Ego_r.pdb and FableWin.pdb mark the destructor as made by the compiler, and the source has the implicit form.
- 0x009156C0, the constructor of `CEventChildHurtGoToMother`: a function of the class body. FableWin.pdb has the functions of the .cpp file first, up to `SendMessageToMother`, and then this constructor among the functions of the class body; Fable.exe has the same order. Nothing in Fable.exe refers to it. As a plain constructor in the .cpp file it is not expanded in 0x00915290 (129 to 141 bytes, Fable.exe has 185).
- 0x00982320, the constructor of `CEventVillagerInteraction`: a function of the class body. In FableWin.pdb it stands directly behind `AIAction_InteractWith` (0x00981410), in Fable.exe among the functions made on demand (0x00981FB0 to 0x00982390). Nothing in Fable.exe refers to it. 0x00981410 has it expanded at 0x0098165C to 0x009816A7, store by store like the home.

**A cured helper of the animation states.** 0x00A3BF10 (`C3DAnimationBlendState::CreateInterpolate`) comes into the kit for its copy of the deleting destructor of `C3DAnimationTransitionState`, which is now the body of 0x007108E0. The class table it writes was right.

**Copies in the mode Fable.exe has them.** The object of 0x00982320, which 0x009825A0 and 0x009825C0 include, writes template members of other homes beside its own functions. In Fable.exe the destructor (0x00982060) and `Release` (0x00981FB0) of `CDefPointer<const CVillagerInteractionsDef>` and the constructor 0x0050F3F0 of `CIntelligentPointer<CThingAICreature>` are speed-mode code, the deleting destructors 0x0057A502 and 0x004D6931 size-mode code. So the size pragma of the file covers one include only, engine/NEntityEvents_CEventHitBase.h, and ends directly behind it; the rest of the file, its end included, stands in the mode of the catalog flags. 0x004D6931 gets the size form from the landed switch `FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32`.

**~CCountedPointer<const C3DSkeletalMorph>.** Its home 0x005BA4E5 is a jump to `ReleaseData` 0x005BA0CC, both size-mode code; ~CSharedData (0x00A3D460) expands both. A new switch of engine/C3DAnimationBlendState.h gives the two members in the size form, so the copies in the objects of 0x00A3D440 and 0x00A3D460 equal their homes. 0x00A3D440, the deleting destructor, is a thin row of 0x00A3D460.

**Three functions of animate_thing.obj stand in one file (Option S).** Ego_r.pdb and FableWin.pdb have `CAnimSet::GetMeshAnim` (0x0070C900), `CAnimateThing::GetProgressFromAlpha` (0x0070BE40) and `CAnimateThing::CalcInterpolatedMeshAnim` (0x0070D940) in animate_thing.obj. The last one is the only caller of the other two and matches only when the compiler sees both bodies. At HEAD its file took inline copies of them from the class headers, second definitions beside the two homes. Now the file defines them before the caller, as ordinary functions (still strong), and 0x0070C900 and 0x0070BE40 are thin rows of it. The landed rows 0x0070E2A0 and 0x0070FE30 are thin rows of the same file, so they are built and proven with it; their text does not change. 0x0070E520 (`UpdateCachedAnims`, the same object file) still takes the inline copies from the headers, as at HEAD.

**One copy in that file is right now.** The compiler writes a copy of `CThing::PeekTC<const CTCSkeletalMorph>` (home 0x005BB7C4) beside `CalcCachedAnims`. The home is size-mode code, the copy was speed-mode code and unused. The file has a specialization with the body of the home, in size mode, and the existing switch `FABLE_RETAIL_CTHING_HASTC_FORCEINLINE`; the copy equals the home now, and `CalcCachedAnims` keeps its bytes with the call expanded.

**Copies that differ and stay as they are at HEAD (6, none used).** In the object of 0x00694020 a copy of 0x005812AE; in the object of 0x0087F3A0 copies of 0x00C25970, 0x00485033, 0x0048550C and 0x005CC447; in the object of 0x00A3C3B0 a copy of 0x005BA0CC. No new one comes with the kit.

**0x00A3D460 has a small unused function.** `~CSharedData` is left to the compiler. An object that only uses the destructor would hold neither the class table nor the deleting destructor 0x00A3D440, so the file creates one `CSharedData` in an unused function in an unnamed namespace, marked as scaffolding.

**0x00710560 `C3DAnimationTransitionState::SetStartState` becomes pick-any** (`HOME_CHANGE.tsv`, on the MAY list). It is a function of the class body, which stands in engine/C3DAnimationTransitionState.h. Its only caller is 0x0070D940: two calls (0x0070DADB, 0x0070DDBA) and one expansion (0x0070DBD6). The class belongs to lib_3d_animation_state.obj, where the overload over `C3DAnimationState` stands, but Ego_r.pdb (0x00578CF0) and FableWin.pdb (0x01E95F90) both have this function in animate_thing.obj. The object of 0x0070D940 held a pick-any copy of it beside the strong home; the row is a thin row of 0x0070D940 now.

**0x01229630, the `atexit` destructor of the static in 0x0070D940**, is a thin row of that file, whose object writes it. The row had a small copy of `CalcInterpolatedMeshAnim` before, a second strong definition of that name. Its symbol `_$E2` stays: the compiler numbers the exit functions of one source file, so many files have a function of this name; it is static, no other object can hold it. SELF_MULTI_OK.tsv has the line for it.

**One caller of a home of the kit has no row.** 0x00A3D190 `vector<C3DAnimationStateAlpha>::_M_fill_insert` takes its PDB name. It is called at 0x00A3D559, in the landed 0x00A3D500, by that name, and by a jump at 0x00A3D430. The function that begins there, directly behind 0x00A3D3E0, is not in the catalog.

**Eleven landed rows run with the kit.** Their own texts stay as they are, and their functions keep Fable.exe's bytes. So the checks below count 72 rows, not 61. 0x0070E2A0 and 0x0070FE30 are thin rows of 0x0070D940. The other nine include a header of this kit without its new switch, and read one more line there, the forward declaration `class CThing;`: 0x0078FD60, 0x00792460, 0x00792880, 0x00795300, 0x007978C0 and 0x00797C20 from engine/NEntityEvents_CEventDied.h, with 0x007934F0 and 0x00798330, which are thin rows of 0x0078FD60 and 0x00795300; and 0x006C6E80 from engine/NEntityEvents_CEventHeroHasBeenSpottedStealing.h, where one include also stands a few lines higher. Nothing else changes for them.

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00669300, 0x00669360, 0x00694020, 0x006957E0, 0x0069FE60, 0x006A0750, 0x0070C900, 0x0070CAD0, 0x0070CC70, 0x00710900, 0x008110A0, 0x00811760, 0x00811BE0, 0x00811C30, 0x0083AF30, 0x0083CF20, 0x008448E0, 0x0084AE00, 0x0084AF90, 0x0084B080, 0x0084B100, 0x0084B150, 0x0087F3A0, 0x0087FED0, 0x008AB7B0, 0x008AB810, 0x008AB840, 0x008AB8A0, 0x008AB8D0, 0x008AB930, 0x008BFE20, 0x008BFE80, 0x00915290, 0x009156C0, 0x00915720, 0x00982320, 0x009825C0, 0x00A3BE70, 0x00A3BF10, 0x00A3C260, 0x00A3C3B0, 0x00A3CB90, 0x00A3CBE0, 0x00A3CC30, 0x00A3D060, 0x00A3D190, 0x00A3D460, 0x00A3D570, 0x00A6D550, 0x00A9F0D0, 0x00B81E00, 0x00B84070.
- Slot names against the homes: all 789 slots of the 36 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?SetActionSpeedMultiplier@CTCHaste@@QAEXPAXM@Z` (home 0x005812AE) in 0x00694020
  - `?GetMagnitude@C3DVector@@QBEMXZ` (home 0x00C25970) in 0x0087F3A0
  - `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (home 0x00485033) in 0x0087F3A0
  - `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (home 0x0048550C) in 0x0087F3A0
  - `??$GetTC@VCTCCreatureModeManager@@@CThing@@QAE_NPAPAVCTCCreatureModeManager@@@Z` (home 0x005CC447) in 0x0087F3A0
  - `?ReleaseData@?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAEXXZ` (home 0x005BA0CC) in 0x00A3C3B0

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00A01B90: 17 rows; 0x01237F1C: 30 rows; 0x01238C6C: 66 rows; 0x0123E7E0: 0x00831F80, 0x00933280, 0x0094D480, 0x00960F80, 0x009683A0, 0x00968BC0, 0x00968E00.
0x0084B010 (constructor of `CEventExpressionPerformedTo`) and 0x009041A0 still write table 0x01274240 without `GetLifeTime` 0x00810EE0; 0x008116D0, 0x0084AEE0 and 0x00812130 hold the table of `CEventShownItem` 0x012723D8. Both classes follow in the next table kit, with 0x0084B690 and 0x0084B670.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 72.
- Behaviour tests (`logs/kit_tests.log`): 72 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 72 rows pass, 0 stop.
- Call targets (step 4c): C_OTHTAB_2: 1537 references, 0 BAD, 0 BAD VALUE, 19 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 1 funclet rows left out
- Row data (step 4d): C_OTHTAB_2: 72 rows read, 125 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 72 row objects, 0 clashes; 48 new self names, 34 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 9.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_OTHTAB_2 renamed homes 49 call sites 52 groups to look at 1
- Local classes (`local_models.py`): 61 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 729 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 11 homes, 0x00710560, 0x007108E0, 0x00710900, 0x00812320, 0x0083B0F0, 0x009156C0, 0x00982320, 0x009825A0, 0x009825C0, 0x00A3D440, 0x00A3D460, go from strong to pick-any: 5 deleting destructors, 6 with the reason in HOME_CHANGE.tsv (0x00710560, 0x00710900, 0x009156C0, 0x00982320, 0x009825C0, 0x00A3D460).
- Full gate, all steps, on this stage: GATES_PASS on b6e8726239 (`logs/land_check.log`).

## Landing

- Queue subject: land: animation states and entity events write whole class tables, 61 rows
- Body: The constructors and deleting destructors of the entity events and the functions of the animation blend state stand on the shared headers, and the class tables they write have all slots of Fable.exe.
