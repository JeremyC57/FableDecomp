# C_ACTION_5: 39 class tables of the creature actions get their whole list of functions, second part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

59 rows. 10 functions take another name; the others keep theirs and only call by better names. Shared headers: 20 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_5.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0069F1F0 | `CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::CCreatureAction_UnsheatheIte...` | `CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::CCreatureAction_UnsheatheItemFromInventoryWithHasteAction(void *, CThingCreatureBase &, CCharString const &,...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006A08D0 | `void * CCreatureAction_UnsheatheItemFromInventoryWithHasteAction_scalar_deleting_destru...` | `void * CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006DF970 | `void * CBase_005cc091_Derived_006df970::`scalar deleting dtor'(unsigned int)` | `void * CCreatureAction_UnsheatheToShowToSheatheTrophy::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007186E0 | `void * CCreatureAction_AimMissileWeapon_CompositeScalarDeletingDestructor(void *, int, ...` | `void * CCreatureAction_AimMissileWeapon::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007ED450 | `CCreatureAction_GiveMoneyToThing::CCreatureAction_GiveMoneyToThing(CThingCreatureBase *...` | `CCreatureAction_GiveMoneyToThing::CCreatureAction_GiveMoneyToThing(CThingCreatureBase &, CThing &, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084AC70 | `void * CCreatureAction_PlayAnimationWithLookTurning::ScalarDeletingDestructor(unsigned ...` | `void * CCreatureAction_PlayAnimationWithLookTurning::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B300 | `void * CCreatureAction_UseLamp_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * CCreatureAction_UseLamp::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B330 | `void * CCreatureAction_UseWallMount_CompositeScalarDeletingDestructor(void *, int, unsi...` | `void * CCreatureAction_UseWallMount::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B620 | `void * CCreatureAction_PerformExpressionExtended::`scalar deleting dtor'(unsigned int)` | `void * CCreatureAction_PerformExpressionExtended::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00910C90 | `void * CCreatureAction_DeclarePlayerACriminal_CompositeScalarDeletingDestructor(void *,...` | `void * CCreatureAction_DeclarePlayerACriminal::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x005CC091 | `CCreatureAction_UnsheatheItemFromInventory::~CCreatureAction_UnsheatheItemFromInventory(void)` | 0x006A08D0, 0x006DF970 |
| 0x006924B0 | `CAnimationEntry const & CCreatureActionBase::GetRandomAnimFromName(CThingCreatureBase const &, CCharString const &)` | 0x0062E020 |
| 0x00693EF0 | `CCreatureActionBase::~CCreatureActionBase(void)` | 0x0084AC70 |
| 0x0069F0F0 | `CCreatureAction_UnsheatheItemFromInventory::CCreatureAction_UnsheatheItemFromInventory(CThingCreatureBase &, CCharStr...` | 0x0069F1F0 |
| 0x00718710 | `CCreatureAction_ReloadMissileWeapon::CCreatureAction_ReloadMissileWeapon(CThingCreatureBase &)` | 0x0092A8A0, 0x0092B3E0 |
| 0x007ED420 | `CCreatureAction_GiveMoneyToThing::~CCreatureAction_GiveMoneyToThing(void)` | 0x007ED560 |
| 0x0097D6F0 | `EAIActionReturn CAIStateGroupBase::AIAction_LookAtThing(EAIActionRepeat, CIntelligentPointer<CThing const>, long, float)` | 0x0092A8A0, 0x0092B3E0 |
| 0x01231C4C | `const CIntelligentPointer<CThingPlayerCreature>::`vftable'` | 0x00911020 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x0092A8A0, 0x0092B3E0 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x0062F330, 0x007EB260, 0x00843F50, 0x0084C070, 0x0084C0F0 |
| 0x0125A858 | `const CIntelligentPointer<CThingObject>::`vftable'` | 0x00719D50 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 59 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 39 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x01258DFC | CCreatureAction_StartSneaking | 70 | 1 | 0 | 70 | 0x0062D740 |
| 0x01258F24 | CCreatureAction_StopSneaking | 70 | 1 | 0 | 70 | 0x0062D7F0 |
| 0x0125919C | CCreatureAction_GiveItemToThing | 70 | 1 | 0 | 70 | 0x0062D9E0 |
| 0x012599E4 | CCreatureAction_Talk | 70 | 1 | 1 | 70 | 0x0062E020 0x0062F330 |
| 0x0125C83C | CCreatureAction_SheatheItemToInventory | 70 | 1 | 1 | 70 | 0x006A0C50 |
| 0x0125C95C | CCreatureAction_SheatheItemToInventory_ForEnflame | 70 | 1 | 0 | 70 | 0x0069F060 |
| 0x0125CA7C | CCreatureAction_SheatheItemToInventory_ForDivineWrath | 70 | 1 | 0 | 70 | 0x0069F090 |
| 0x0125CB9C | CCreatureAction_SheatheItemToInventory_ForUnholyPower | 70 | 1 | 0 | 70 | 0x0069F0C0 |
| 0x0125CCBC | CCreatureAction_UnsheatheItemFromInventory | 70 | 1 | 1 | 70 | 0x006A0E80 |
| 0x0125CDDC | CCreatureAction_UnsheatheItemFromInventoryWithHasteAction | 70 | 1 | 1 | 70 | 0x0069F1F0 0x006A08D0 |
| 0x0125F8D4 | CCreatureAction_UnsheatheToShowToSheatheTrophy | 70 | 1, 70 | 1 | 70 | 0x006DF800 0x006DF970 0x006DFC50 |
| 0x0125FB14 | CCreatureAction_SheatheTrophy | 70 | 1 | 0 | 70 | 0x006DF920 |
| 0x0126556C | CCreatureAction_AimMissileWeapon | 70 | 1 | 1 | 70 | 0x007186E0 0x00719D50 |
| 0x0126B9D4 | CCreatureAction_HeroLoadRangedWeapon | 70 | 1 | 0 | 70 | 0x0078AE30 |
| 0x01270C3C | CCreatureAction_PickupGameObject | 70 | 1 | 1 | 70 | 0x007EB260 |
| 0x01270FBC | CCreatureAction_LookThroughWindow | 70 | 1 | 0 | 70 | 0x007EBA20 |
| 0x01271274 | CCreatureAction_DropWeapon | 70 | 1 | 0 | 70 | 0x007ECFD0 |
| 0x0127139C | CCreatureAction_GiveMoneyToThing | 70 | 1 | 1 | 70 | 0x007ED450 |
| 0x012714C4 | CCreatureAction_ShowItemToThing | 70 | 1 | 0 | 70 | 0x007ED780 |
| 0x012731E4 | CCreatureAction_DropGenericBox | 70 | 1 | 0 | 70 | 0x00842150 |
| 0x0127331C | CCreatureAction_YellOverHere | 70 | 1 | 0 | 70 | 0x008421E0 |
| 0x0127344C | CCreatureAction_ShowFear | 70 | 1 | 0 | 70 | 0x00842270 |
| 0x0127357C | CCreatureAction_AlertToPlayer | 70 | 1 | 0 | 70 | 0x00842300 |
| 0x01273D6C | CCreatureAction_StartFillingTankard | 70 | 1 | 0 | 70 | 0x00842A80 |
| 0x01273E9C | CCreatureAction_StopFillingTankard | 70 | 1 | 0 | 70 | 0x00842AF0 |
| 0x012740F4 | CCreatureAction_PlayAnimationWithLookTurning | 70 | 1, 70 | 0, 1 | 70 | 0x00842DB0 0x00842DF0 0x00842E40 0x0084AC70 0x0084C4E0 |
| 0x012744FC | CCreatureAction_PerformExpressionExtended | 70 | 1, 70 | 1 | 70 | 0x00843310 0x0084B620 0x0084BE30 |
| 0x0127486C | CCreatureAction_UseLamp | 70 | 1 | 1 | 70 | 0x0084B300 0x0084C070 |
| 0x0127498C | CCreatureAction_UseWallMount | 70 | 1 | 1 | 70 | 0x0084B330 0x0084C0F0 |
| 0x012752C4 | CCreatureAction_ActivateQuest | 70 | 1, 70 | 0, 1 | 70 | 0x00843F50 0x0084B500 0x0084C900 |
| 0x01275D74 | CCreatureAction_SpiritAttack | 70 | 1 | 0, 1 | 70 | 0x00855100 0x00855260 |
| 0x01276F54 | CCreatureAction_BeDazed | 70 | 1 | 0 | 70 | 0x00865A00 |
| 0x0128180C | CCreatureAction_BanditKingChangeWeapons | 70 | 1 | 0 | 70 | 0x008C7F60 |
| 0x01285424 | CCreatureAction_FireMissileWeapon | 70 | 1 | 1 | 70 | 0x008D6320 |
| 0x0128F624 | CCreatureAction_DeclarePlayerACriminal | 70 | 1 | 1 | 70 | 0x00910C90 0x00911020 |
| 0x0128F74C | CCreatureAction_OrderSecuritySweep | 70 | 1 | 0 | 70 | 0x009110F0 |
| 0x0128F86C | CCreatureAction_Curiosity | 70 | 1 | 0 | 70 | 0x00911180 |
| 0x0129203C | CCreatureAction_CallSpouseHome | 70 | 1 | 0 | 70 | 0x00933CC0 |
| 0x0129274C | CCreatureAction_PlayHopscotch | 70 | 1 | 0 | 70 | 0x00941B20 |

**Renamed homes.** 10 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0069F1F0 | `??0CCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@QAE@PAVCCreatureActionBase@@PAVCThingCreatureBase@@ABVCCharString@@PAVCThing@@JJ0@Z` | `??0CCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@QAE@PAXAAVCThingCreatureBase@@ABVCCharString@@AAVCThing@@JJPAVCCreatureActionBase@@@Z` |
| 0x006A08D0 | `?CCreatureAction_UnsheatheItemFromInventoryWithHasteAction_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@HI@Z` | `??_GCCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@UAEPAXI@Z` |
| 0x007186E0 | `?CCreatureAction_AimMissileWeapon_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_AimMissileWeapon@@UAEPAXI@Z` |
| 0x007ED450 | `??0CCreatureAction_GiveMoneyToThing@@QAE@PAVCThingCreatureBase@@PAVCThing@@J@Z` | `??0CCreatureAction_GiveMoneyToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@J@Z` |
| 0x0084AC70 | `?ScalarDeletingDestructor@CCreatureAction_PlayAnimationWithLookTurning@@QAEPAXI@Z` | `??_GCCreatureAction_PlayAnimationWithLookTurning@@UAEPAXI@Z` |
| 0x0084B300 | `?CCreatureAction_UseLamp_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_UseLamp@@UAEPAXI@Z` |
| 0x0084B330 | `?CCreatureAction_UseWallMount_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_UseWallMount@@UAEPAXI@Z` |
| 0x00910C90 | `?CCreatureAction_DeclarePlayerACriminal_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_DeclarePlayerACriminal@@UAEPAXI@Z` |
| 0x006DF970 | `??_GCBase_005cc091_Derived_006df970@@QAEPAXI@Z` | `??_GCCreatureAction_UnsheatheToShowToSheatheTrophy@@UAEPAXI@Z` |
| 0x0084B620 | `??_GCCreatureAction_PerformExpressionExtended@@QAEPAXI@Z` | `??_GCCreatureAction_PerformExpressionExtended@@UAEPAXI@Z` |

**Deleting destructors.** 6 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x006A08D0 0x007186E0 0x0084AC70 0x0084B300 0x0084B330 0x00910C90. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0062D740 | CCharString CCreatureActionBase CCreatureAction_StartSneaking CSoundPair CThingCreatureBase | none |
| 0x0062D7F0 | CCharString CCreatureActionBase CCreatureAction_StopSneaking CSoundPair CThingCreatureBase | none |
| 0x0062D9E0 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_GiveItemToThing CIntelligentPointer CSoundPair | none |
| 0x0062E020 | CCreatureActionBase CCreatureAction_Talk CSoundPair | none |
| 0x0062F330 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_Talk CIntelligentPointer | none |
| 0x0069F060 | CCreatureAction_SheatheItemToInventory CCreatureAction_SheatheItemToInventory_ForEnflame | none |
| 0x0069F090 | CCreatureAction_SheatheItemToInventory CCreatureAction_SheatheItemToInventory_ForDivineWrath | none |
| 0x0069F0C0 | CCreatureAction_SheatheItemToInventory CCreatureAction_SheatheItemToInventory_ForUnholyPower | none |
| 0x0069F1F0 | CCreatureAction_UnsheatheItemFromInventory CCreatureAction_UnsheatheItemFromInventoryWithHasteAction | none |
| 0x006A08D0 | CCreatureAction_UnsheatheItemFromInventoryWithHasteAction | none |
| 0x006A0C50 | CCPPointerInfo CCountedPointer_CCreatureActionBase CCreatureActionBase CCreatureAction_SheatheItemToInventory | none |
| 0x006A0E80 | CBaseIntelligentPointer CCountedPointer CCreatureActionBase CCreatureAction_UnsheatheItemFromInventory CIntelligentPointer | none |
| 0x006DF920 | CCreatureActionBase CCreatureAction_SheatheItemToInventory CCreatureAction_SheatheTrophy | none |
| 0x006DF970 | CBase_005cc091 CBase_005cc091_Derived_006df970 CCharString | none |
| 0x006DFC50 | CBaseIntelligentPointer CCharString CCreatureAction_UnsheatheItemFromInventory CCreatureAction_UnsheatheToShowToSheatheTrophy CIntelligentPointer | none |
| 0x007186E0 | CCreatureActionBase | none |
| 0x00719D50 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_AimMissileWeapon CIntelligentPointer | none |
| 0x0078AE30 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_HeroLoadRangedWeapon CIntelligentPointer CSoundPair CThingCreatureBase | none |
| 0x007EB260 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PickupGameObject CIntelligentPointer | none |
| 0x007EBA20 | CCharString CCreatureActionBase CCreatureAction_LookThroughWindow CSoundPair CThingCreatureBase | none |
| 0x007ECFD0 | CCharString CCreatureActionBase CCreatureAction_DropWeapon CSoundPair CThingCreatureBase | none |
| 0x007ED450 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_GiveMoneyToThing CIntelligentPointer CSoundPair | none |
| 0x007ED560 | CCreatureActionBase CCreatureAction_GiveMoneyToThing | CTCActionUseBase CTCCarriedActionUseBase CTCCarriedActionUseGoldBag CTCGoldReceiver CTCHeroStats CTCInterface1A CTCTargetingBase CThing CThingAICreature |
| 0x007ED780 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_ShowItemToThing CIntelligentPointer CSoundPair CThingCreatureBase | none |
| 0x00842150 | CCharString CCreatureActionBase CCreatureAction_DropGenericBox CSoundPair CThingCreatureBase | none |
| 0x008421E0 | CCharString CCreatureActionBase CCreatureAction_YellOverHere CSoundPair CThingAICreature CThingCreatureBase | none |
| 0x00842270 | CCharString CCreatureActionBase CCreatureAction_ShowFear CSoundPair CThingAICreature CThingCreatureBase | none |
| 0x00842300 | CCharString CCreatureActionBase CCreatureAction_AlertToPlayer CSoundPair CThingAICreature CThingCreatureBase | none |
| 0x00842A80 | CCharString CCreatureActionBase CCreatureAction_StartFillingTankard CSoundPair CThingAICreature CThingCreatureBase | none |
| 0x00842AF0 | CCharString CCreatureActionBase CCreatureAction_StopFillingTankard CSoundPair CThingAICreature CThingCreatureBase | none |
| 0x00842DB0 | CCreatureAction_PlayAnimation CCreatureAction_PlayAnimationWithLookTurning | none |
| 0x00842DF0 | CCreatureAction_PlayAnimation CCreatureAction_PlayAnimationWithLookTurning | none |
| 0x00842E40 | CCreatureAction_PlayAnimation CCreatureAction_PlayAnimationWithLookTurning | none |
| 0x00843F50 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_ActivateQuest CIntelligentPointer CSoundPair | none |
| 0x0084AC70 | CCreatureAction_PlayAnimationWithLookTurning | none |
| 0x0084B300 | CCreatureActionBase | none |
| 0x0084B330 | CCreatureActionBase | none |
| 0x0084B620 | CCreatureActionBase CCreatureAction_PerformExpressionExtended CSharedPointer SSharedBlock | none |
| 0x0084BE30 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PerformExpressionExtended CExpressionDef CExpressionDefPointer CIntelligentPointer | none |
| 0x0084C070 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_UseLamp CIntelligentPointer | none |
| 0x0084C0F0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_UseWallMount CIntelligentPointer | none |
| 0x0084C900 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_ActivateQuest CIntelligentPointer | none |
| 0x00855100 | CBaseClassNonCopyable CBaseObject CCreatureActionBase CCreatureAction_SpiritAttack | none |
| 0x00855260 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_SpiritAttack CIntelligentPointer | none |
| 0x00865A00 | CCharString CCreatureActionBase CCreatureAction_BeDazed CSoundPair CThingAICreature CThingCreatureBase | none |
| 0x008C7F60 | CCharString CCreatureActionBase CCreatureAction_BanditKingChangeWeapons CSoundPair CThingCreatureBase | none |
| 0x008D6320 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_FireMissileWeapon CDefCounted CDefPointer CIntelligentPointer CMeleeCombatAbilityDef | none |
| 0x00910C90 | CCreatureActionBase | none |
| 0x00911020 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_DeclarePlayerACriminal CIntelligentPointer | none |
| 0x009110F0 | CCharString CCreatureActionBase CCreatureAction_OrderSecuritySweep CSoundPair CThingAICreature CThingCreatureBase | none |
| 0x00911180 | CCharString CCreatureActionBase CCreatureAction_Curiosity CSoundPair CThingCreatureBase | none |
| 0x0092A8A0 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_AimMissileWeapon CIntelligentPointerConstThing CThingCreatureBase | CAIBrain CAIStateGroupBase CAIStateGroup_ApprenticeHero CCombatActionBase CCombatManager CCreatureAction_FireMissileWeapon CCreatureAction_PlayCombatAnimation |
| 0x0092B3E0 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_AimMissileWeapon CIntelligentPointerConstThing CThingCreatureBase | CAIBrain CAIStateGroupBase CAIStateGroup_SkillPractice CCombatActionBase CCombatManager CCreatureAction_FireMissileWeapon CCreatureAction_PlayCombatAnimation |
| 0x00933CC0 | CCharString CCreatureActionBase CCreatureAction_CallSpouseHome CSoundPair CThingCreatureBase | none |
| 0x00941B20 | CCharString CCreatureActionBase CCreatureAction_PlayHopscotch CSoundPair CThingAICreature CThingCreatureBase | none |

**A row becomes a thin row.** 0x006DF920, the implicit destructor of CCreatureAction_SheatheTrophy, had its own copy of three classes and an unused function that emits the destructor. It includes the file of 0x006DD980 (CCreatureAction_ShowToSheatheTrophy::FinishAction) now, whose object has the destructor and the whole class table 0x0125FB14, as the row of the deleting destructor 0x006DF9B0 already does.

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_GiveMoneyToThing.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureAction_ActivateQuest.h | FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0084C900 |
| engine/CCreatureAction_AimMissileWeapon.h | FABLE_RETAIL_CCREATUREACTION_AIMMISSILEWEAPON_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00719D50 |
| engine/CCreatureAction_CallSpouseHome.h | FABLE_RETAIL_CCREATUREACTION_CALLSPOUSEHOME_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00933CC0 |
| engine/CCreatureAction_DeclarePlayerACriminal.h | FABLE_RETAIL_CCREATUREACTION_DECLAREPLAYERACRIMINAL_IMPLICIT_DTOR | no written destructor: the compiler writes it, as in Fable.exe | 0x00911020 |
| engine/CCreatureAction_DropWeapon.h | FABLE_RETAIL_CCREATUREACTION_DROPWEAPON_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x007ECFD0 |
| engine/CCreatureAction_HeroLoadRangedWeapon.h | FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0078AE30 |
| engine/CCreatureAction_LookThroughWindow.h | FABLE_RETAIL_CCREATUREACTION_LOOKTHROUGHWINDOW_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x007EBA20 |
| engine/CCreatureAction_PerformExpressionExtended.h | FABLE_RETAIL_CCREATUREACTION_PERFORMEXPRESSIONEXTENDED_IMPLICIT_DTOR | no written destructor: the compiler writes it, as in Fable.exe | 0x00843310 0x0084BE30 |
| engine/CCreatureAction_PickupGameObject.h | FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x007EB260 |
| engine/CCreatureAction_SheatheItemToInventory_ForDivineWrath.h | FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORDIVINEWRATH_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0069F090 |
| engine/CCreatureAction_SheatheItemToInventory_ForEnflame.h | FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_IMPLICIT_DTOR | no written destructor: the compiler writes it, as in Fable.exe | 0x0069F060 |
| engine/CCreatureAction_SheatheItemToInventory_ForUnholyPower.h | FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORUNHOLYPOWER_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0069F0C0 |
| engine/CCreatureAction_SpiritAttack.h | FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00855260 |
| engine/CCreatureAction_StartFillingTankard.h | FABLE_RETAIL_CCREATUREACTION_STARTFILLINGTANKARD_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00842A80 |
| engine/CCreatureAction_StopFillingTankard.h | FABLE_RETAIL_CCREATUREACTION_STOPFILLINGTANKARD_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00842AF0 |
| engine/CCreatureAction_Talk.h | FABLE_RETAIL_CCREATUREACTION_TALK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0062F330 |
| engine/CCreatureAction_UnsheatheItemFromInventoryWithHasteAction.h | FABLE_RETAIL_VT_CCREATUREACTION_UNSHEATHEITEMFROMINVENTORYWITHHASTEACTION | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x0069F1F0 |
| engine/CCreatureAction_UseLamp.h | FABLE_RETAIL_CCREATUREACTION_USELAMP_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0084C070 |
| engine/CCreatureAction_UseWallMount.h | FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0084C0F0 |
| engine/CCreatureAction_YellOverHere.h | FABLE_RETAIL_CCREATUREACTION_YELLOVERHERE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008421E0 |

**Right name against the old home name.** The rows call the constructor of CCreatureActionBase 0x00693B30 by its PDB name `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z`, as at HEAD. The home still has an old name; C_SIG_3 gives it this one.

**Three callers join because they used an old name.** 0x007ED560 calls the constructor 0x007ED450, which gets its PDB name here. 0x0092A8A0 and 0x0092B3E0 call 0x00718710 and named it `??0CCreatureAction_AimMissileWeapon@@QAE@PAVCThingCreatureBase@@@Z`. AimMissileWeapon is a real class too, so the evidence for the other name: 0x00718710 stores the class table 0x012656A4, whose RTTI name is CCreatureAction_ReloadMissileWeapon, and `??0CCreatureAction_ReloadMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z` is in Ego_r.pdb and FableWin.pdb. The home already has this name; the two rows take the class from the shared header now.

0x0092A8A0 and 0x0092B3E0 also wrote the one-slot table of CIntelligentPointer<const CThing> (0x01237F1C) under the name of a local class, CIntelligentPointerConstThing. They take the pointer class from engine/CIntelligentPointer.h now and call CAIStateGroupBase::AIAction_LookAtThing 0x0097D6F0 by its PDB name; the bytes of both rows stay equal.

**0x0084B500 joins as a thin row.** It is the deleting destructor of CCreatureAction_ActivateQuest, slot 0 of the table 0x012752C4. At HEAD its own file makes it through a helper that copies an object, and so the object also holds a second copy of the copy constructor 0x0084C900, which its own row defines strongly. It includes the file of the constructor 0x00843F50 now, whose object writes the table and makes the deleting destructor with Fable.exe's bytes; the helper is gone.

**0x0084C4E0, 0x006DF800 and 0x00843310 join because of a copy.** 0x0084C4E0 is CCreatureAction_PlayAnimationWithLookTurning::Clone; the other two are the ordinary constructors of CCreatureAction_UnsheatheToShowToSheatheTrophy and CCreatureAction_PerformExpressionExtended. Landed, each writes an unused copy of the deleting destructor of its class that differs from Fable.exe, because the destructor was declared as a written one or was not expanded. The homes of these functions (0x0084AC70, 0x006DF970, 0x0084B620) have their real names with this kit, so the copies would be outside copies that differ. One switch line, and in 0x00843310 the unused helper that 0x0084BE30 has too, make them equal.

**Two deleting destructors join as thin rows.** 0x006DF970 and 0x0084B620 are slot 0 of the tables of CCreatureAction_UnsheatheToShowToSheatheTrophy and CCreatureAction_PerformExpressionExtended. Each had a name of its own kind and its own body. Each includes the file of the copy constructor of its class (0x006DFC50, 0x0084BE30) now, whose object makes the function with Fable.exe's bytes.

**Two lines in VT_GONE.tsv.** 0x0084B500 wrote two base-class tables that it does not write any more: that of CBaseIntelligentPointer, wrong at HEAD, which 0x00A01C50 writes whole, and that of CCreatureActionBase, right at HEAD, which 0x00693EF0 (~CCreatureActionBase) writes whole. Both rows are landed and unchanged.

**One line in EXPECTED_MOVES.tsv written by hand.** 0x007ED420, the destructor of CCreatureAction_GiveMoneyToThing, keeps its stand-in name here, while the row 0x007ED560 calls it by its real name now. So the tracker shows it as a name with two spellings until C_ACTION_6, which renames the home.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0062D740, 0x0062D7F0, 0x0062D9E0, 0x0062E020, 0x0062F330, 0x0069F060, 0x0069F090, 0x0069F0C0, 0x0069F1F0, 0x006A0C50, 0x006A0E80, 0x006DF800, 0x006DF920, 0x006DFC50, 0x00719D50, 0x0078AE30, 0x007EB260, 0x007EBA20, 0x007ECFD0, 0x007ED450, 0x007ED780, 0x00842150, 0x008421E0, 0x00842270, 0x00842300, 0x00842A80, 0x00842AF0, 0x00842DB0, 0x00842DF0, 0x00842E40, 0x00843310, 0x00843F50, 0x0084B500, 0x0084BE30, 0x0084C070, 0x0084C0F0, 0x0084C900, 0x00855100, 0x00855260, 0x00865A00, 0x008C7F60, 0x008D6320, 0x00911020, 0x009110F0, 0x00911180, 0x0092A8A0, 0x0092B3E0, 0x00933CC0, 0x00941B20.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x007ED420.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006924B0: 31 rows; 0x00693EF0: 0x0084AAE0, 0x008ABAA0, 0x0093A5C0, 0x0093A8C0, 0x00948D40, 0x00948EF0; 0x0097D6F0: 0x00911630, 0x009352C0; 0x01231C4C: 0x00487B80, 0x00902233, 0x00929B10, 0x00931010, 0x00933310, 0x0094EF90, 0x009612F0, 0x009614A0; 0x01237F1C: 40 rows; 0x01238C6C: 44 rows; 0x0125A858: 11 rows.
- Three landed callers of constructors of this kit still call them by another class's name, as at HEAD: 0x007ED0A0 calls 0x007ECFD0 (CCreatureAction_DropWeapon) and 0x00933BB0 calls 0x00933CC0 (CCreatureAction_CallSpouseHome) as CCreatureAction_AlertToPlayer; 0x00967B40 calls 0x00842A80 and 0x00842AF0 (CCreatureAction_StartFillingTankard, CCreatureAction_StopFillingTankard) as FillTankardFromJug and PutDownJug. The bound addresses are right. The three rows take the real names in C_ACTION_6.
- One unused copy differs from its home, as at HEAD: 0x0078AE30 holds the constructor of CIntelligentPointer<CThingObject> from a pointer (home 0x0065E133). Nothing in the object refers to it.
- Open, as at HEAD: 0x0092A8A0 calls three functions of CAIStateGroup_ApprenticeHero as public ones: `GetDummy` 0x0092A0C0, `IsDummyTypeLegal` 0x00929F70 and `MoveToAppropriateDummy` 0x0092A220. Ego_r.pdb and FableWin.pdb have them protected (`IAE`). Their homes stand under other names too (two in a made-up class CAIStateGroupApprenticeHeroMethods, one as a static function), so homes and callers have to change together; that is a later name kit.
- The other tables of the group ACTION are in C_ACTION_1, C_ACTION_2, C_ACTION_3, C_ACTION_6, C_ACTION_7 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

**Selection (gate step 7d).** 6 homes, 0x006A08D0, 0x007186E0, 0x0084AC70, 0x0084B300, 0x0084B330 and 0x00910C90, all of them deleting destructors, go from strong to pick-any. The other 69 rows measured keep their selection.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 75 (the 59 rows and 16 unchanged landed rows that include a file or a header of the kit).
- Behaviour tests (`logs/kit_tests.log`): 75 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 75 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_5: 559 references, 0 BAD, 0 BAD VALUE, 42 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_5: 75 rows read, 53 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 75 row objects, 0 clashes; 44 new self names, 12 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): 46 renamed homes, 47 call sites; four of them in three landed rows outside the kit still use the name of another class, as at HEAD (see section 3).
- Local classes (`local_models.py`): 59 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 484 names, 3 with another letter: the three functions of CAIStateGroup_ApprenticeHero that 0x0092A8A0 calls, as at HEAD (see section 3).
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line). Full gate: passed on 9eb3228fe4, 13:11 UTC (`logs/land_check.log`), stage sha ef304b95cc.

## Landing

- Queue subject: land: 39 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 10 functions of the tables get their real names. No function changes.
