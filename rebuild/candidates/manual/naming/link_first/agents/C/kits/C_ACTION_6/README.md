# C_ACTION_6: 35 class tables of the creature actions get their whole list of functions, third part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

60 rows. 16 functions take another name; the others keep theirs and only call by better names. Shared headers: 23 edited, 5 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_6.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0074DDF0 | `void * CCreatureAction_OnGenerate_scalar_deleting_destructor(CCreatureAction_OnGenerate...` | `void * CCreatureAction_OnGenerate::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007ED420 | `void CCreatureAction_007ed420::DestroyMembers(void)` | `CCreatureAction_GiveMoneyToThing::~CCreatureAction_GiveMoneyToThing(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00855DB0 | `void * CCreatureAction_BlockCounter_scalar_deleting_destructor(CCreatureAction_BlockCou...` | `void * CCreatureAction_BlockCounter::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0085B8A0 | `@CCreatureActionHeroJump_IsPreventingNormalMovement@4` | `bool CCreatureActionHeroJump::IsPreventingNormalMovement(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0085BAF0 | `@CCreatureActionHeroJump_FinishAction@4` | `void CCreatureActionHeroJump::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BCD60 | `CCreatureAction_CastWillFireballSpell::CCreatureAction_CastWillFireballSpell(CThingCrea...` | `CCreatureAction_CastWillFireballSpell::CCreatureAction_CastWillFireballSpell(CThingCreatureBase &, long, bool, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BE0D0 | `void * CCreatureAction_CastWillFireballSpell_scalar_deleting_destructor(CCreatureAction...` | `void * CCreatureAction_CastWillFireballSpell::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3B50 | `void * CCombatAction_WillForcePushInto_scalar_deleting_destructor(CCombatAction_WillFor...` | `void * CCombatAction_WillForcePushInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CED70 | `void * CCreatureAction_BuildUpBattleCharge_scalar_deleting_destructor(CCreatureAction_B...` | `void * CCreatureAction_BuildUpBattleCharge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E4D00 | `void * CCreatureAction_ForcePushOutOf_scalar_deleting_destructor(CCreatureAction_ForceP...` | `void * CCreatureAction_ForcePushOutOf::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E8D00 | `void * CCreatureAction_BriarRoseInvulnerableTeleport_CompositeScalarDeletingDestructor(...` | `void * CCreatureAction_BriarRoseInvulnerableTeleport::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008EC210 | `_CCreatureAction_UndeadIdleUnderground_FinishAction` | `void CCreatureAction_UndeadIdleUnderground::FinishAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00953EB0 | `CCreatureAction_DragonFireBlastBase * CCreatureAction_DragonFireBlastForward::Clone(void)` | `CCreatureActionBase * CCreatureAction_DragonFireBlastForward::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00957340 | `void * CCreatureAction_BriarRoseIntoInvulnerable_CompositeScalarDeletingDestructor(void...` | `void * CCreatureAction_BriarRoseIntoInvulnerable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00957370 | `void * CCreatureAction_BriarRoseForcePush_CompositeScalarDeletingDestructor(void *, int...` | `void * CCreatureAction_BriarRoseForcePush::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00982550 | `void * CCreatureAction_SendMessage::`scalar deleting dtor'(unsigned int)` | `void * CCreatureAction_SendMessage::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0062F3B0 | `CCombatActionBase::CCombatActionBase(CCombatActionBase const &)` | 0x008E8DE0, 0x00957400, 0x00957480 |
| 0x0073AC50 | `void CTCCreatureModeManager::CModeBase::FrameUpdate(void)` | 0x008DFF50 |
| 0x007ECFD0 | `CCreatureAction_DropWeapon::CCreatureAction_DropWeapon(CThingCreatureBase &)` | 0x007ED0A0 |
| 0x00842A80 | `CCreatureAction_StartFillingTankard::CCreatureAction_StartFillingTankard(CThingCreatureBase &)` | 0x00967B40 |
| 0x00842AF0 | `CCreatureAction_StopFillingTankard::CCreatureAction_StopFillingTankard(CThingCreatureBase &)` | 0x00967B40 |
| 0x00859A20 | `void CCombatActionBase::FinishAction(void)` | 0x008EC210 |
| 0x00933CC0 | `CCreatureAction_CallSpouseHome::CCreatureAction_CallSpouseHome(CThingCreatureBase &)` | 0x00933BB0 |
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x008E8DE0, 0x00957400, 0x00957480 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 60 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 35 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x01268DEC | CCreatureAction_OnGenerate | 81 | 70 | 33 | 81 | 0x008A9100 0x008C38B0 0x00974110 |
| 0x0126908C | CCreatureAction_UndeadIdleUnderground | 81 | 1, 3 | 1, 3 | 81 | 0x0074DD20 0x008EC700 |
| 0x01276324 | CCreatureAction_BlockCounter | 81 | 1 | 0 | 81 | 0x00855C40 |
| 0x012766A4 | CCreatureActionHeroJump | 81 | 1 | 1 | 81 | 0x0085BB60 |
| 0x012767EC | CCreatureActionHeroRunningStop | 81 | 1 | 1 | 81 | 0x0085BBA0 |
| 0x0127B1B4 | CCreatureAction_UnsheatheWeapons | 81 | 1, 70 | 1, 33 | 81 | 0x008B8560 0x008B8590 0x008B85D0 |
| 0x0127B674 | CCreatureAction_BuildWillForceSpell | 81 | 1 | 1 | 81 | 0x008BB2C0 |
| 0x0127BB24 | CCreatureAction_BuildUpWillEnflameSpell | 81 | 1 | 1 | 81 | 0x008BB5B0 |
| 0x0127BF34 | CCreatureAction_BuildUpPhysicalShieldSpell | 81 | 1 | 1 | 81 | 0x008BB7D0 |
| 0x0127C4A4 | CCreatureAction_BuildWillTurncoatSpell | 81 | 1 | 1 | 81 | 0x008BBA50 |
| 0x0127C764 | CCreatureAction_BuildDrainLifeSpell | 81 | 1 | 1 | 81 | 0x008BBC00 |
| 0x0127CFE4 | CCreatureAction_BuildGhostSwordSpell | 81 | 1 | 1 | 81 | 0x008BC000 |
| 0x0127D864 | CCreatureAction_BuildUpWillSummonSpell | 81 | 1 | 1 | 81 | 0x008BC6D0 |
| 0x0127DF4C | CCreatureAction_CastWillFireballSpell | 81 | 1 | 1 | 81 | 0x008BCD10 0x008BCD60 |
| 0x0127E094 | CCreatureAction_BuildFireballSpell | 81 | 1 | 1 | 81 | 0x008BCDB0 |
| 0x0127E8D4 | CCreatureAction_BuildUpDivineWrathSpell | 81 | 1 | 1 | 81 | 0x008BD170 0x008BD220 |
| 0x0127EB7C | CCreatureAction_ReleaseAndLoopDivineWrathSpell | 81 | 1 | 1 | 81 | 0x008BD220 |
| 0x0127EE44 | CCreatureAction_BuildUpUnholyPowerSpell | 81 | 1 | 1 | 81 | 0x008BD2E0 0x008BD390 |
| 0x0127F0EC | CCreatureAction_ReleaseAndLoopUnholyPowerSpell | 81 | 1 | 1 | 81 | 0x008BD390 |
| 0x012804FC | CCombatAction_WillForcePushInto | 81 | 1, 70 | 0, 32 | 81 | 0x008C38B0 0x00974110 |
| 0x01283F94 | CCreatureAction_BuildUpTimeSpell | 81 | 1 | 1 | 81 | 0x008CDF90 |
| 0x012844E4 | CCreatureAction_BuildUpBattleCharge | 81 | 1 | 0 | 81 | 0x008CE3F0 |
| 0x0128490C | CCreatureAction_BattleChargeTurnLeft | 81 | 1 | 1 | 81 | 0x008CE630 |
| 0x01284A74 | CCreatureAction_BattleChargeTurnRight | 81 | 1 | 1 | 81 | 0x008CE690 |
| 0x01286874 | CCreatureAction_ForcePushOutOf | 81 | 1, 2 | 0, 2 | 81 | 0x008DFF50 0x008E4800 |
| 0x01287A4C | CCreatureAction_BriarRoseInvulnerableTeleport | 81 | 1 | 1 | 81 | 0x008E8DE0 |
| 0x01293F9C | CCreatureAction_DragonFireBlastBase | 81 | - | - | 81 | 0x00953EB0 |
| 0x012940E4 | CCreatureAction_DragonFireBlastForward | 81 | 1 | 0, 1 | 81 | 0x00953750 0x00953EB0 |
| 0x01294A2C | CCreatureAction_BriarRoseShotFarInto | 81 | 70 | 30 | 81 | 0x00957170 |
| 0x01294B8C | CCreatureAction_BriarRoseIntoInvulnerable | 81 | 1 | 1 | 81 | 0x00957400 |
| 0x01294CD4 | CCreatureAction_BriarRoseForcePush | 81 | 1 | 1 | 81 | 0x00957480 |
| 0x01295F64 | CCreatureAction_BanditKingLunge | 81 | 70 | 34 | 81 | 0x009619C0 |
| 0x0129947C | CCreatureAction_SendMessage | 70 | 70 | 0, 1 | 70 | 0x009810B0 0x00982210 0x00982550 0x00982750 |
| 0x012995EC | CCreatureAction_BeetleTakeOff | 81 | 1 | 1 | 81 | 0x00982C10 |
| 0x01299734 | CCreatureAction_BeetleLand | 81 | 1 | 1 | 81 | 0x00982C70 |

**Renamed homes.** 16 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0074DDF0 | `?CCreatureAction_OnGenerate_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_OnGenerate@@HI@Z` | `??_GCCreatureAction_OnGenerate@@UAEPAXI@Z` |
| 0x00855DB0 | `?CCreatureAction_BlockCounter_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BlockCounter@@HI@Z` | `??_GCCreatureAction_BlockCounter@@UAEPAXI@Z` |
| 0x0085B8A0 | `@CCreatureActionHeroJump_IsPreventingNormalMovement@4` | `?IsPreventingNormalMovement@CCreatureActionHeroJump@@UBE_NXZ` |
| 0x0085BAF0 | `@CCreatureActionHeroJump_FinishAction@4` | `?FinishAction@CCreatureActionHeroJump@@UAEXXZ` |
| 0x008BCD60 | `??0CCreatureAction_CastWillFireballSpell@@QAE@PAVCThingCreatureBase@@J_NJ@Z` | `??0CCreatureAction_CastWillFireballSpell@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@@Z` |
| 0x008BE0D0 | `?CCreatureAction_CastWillFireballSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillFireballSpell@@HI@Z` | `??_GCCreatureAction_CastWillFireballSpell@@UAEPAXI@Z` |
| 0x008C3B50 | `?CCombatAction_WillForcePushInto_scalar_deleting_destructor@@YIPAXPAVCCombatAction_WillForcePushInto@@HI@Z` | `??_GCCombatAction_WillForcePushInto@@UAEPAXI@Z` |
| 0x008CED70 | `?CCreatureAction_BuildUpBattleCharge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BuildUpBattleCharge@@HI@Z` | `??_GCCreatureAction_BuildUpBattleCharge@@UAEPAXI@Z` |
| 0x008E4D00 | `?CCreatureAction_ForcePushOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ForcePushOutOf@@HI@Z` | `??_GCCreatureAction_ForcePushOutOf@@UAEPAXI@Z` |
| 0x008E8D00 | `?CCreatureAction_BriarRoseInvulnerableTeleport_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BriarRoseInvulnerableTeleport@@UAEPAXI@Z` |
| 0x008EC210 | `_CCreatureAction_UndeadIdleUnderground_FinishAction` | `?FinishAction@CCreatureAction_UndeadIdleUnderground@@UAEXXZ` |
| 0x00953EB0 | `?Clone@CCreatureAction_DragonFireBlastForward@@QAEPAVCCreatureAction_DragonFireBlastBase@@XZ` | `?Clone@CCreatureAction_DragonFireBlastForward@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00957340 | `?CCreatureAction_BriarRoseIntoInvulnerable_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BriarRoseIntoInvulnerable@@UAEPAXI@Z` |
| 0x00957370 | `?CCreatureAction_BriarRoseForcePush_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BriarRoseForcePush@@UAEPAXI@Z` |
| 0x007ED420 | `?DestroyMembers@CCreatureAction_007ed420@@QAEXXZ` | `??1CCreatureAction_GiveMoneyToThing@@UAE@XZ` |
| 0x00982550 | `??_GCCreatureAction_SendMessage@@QAEPAXI@Z` | `??_GCCreatureAction_SendMessage@@UAEPAXI@Z` |

**Deleting destructors.** 9 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0074DDF0 0x00855DB0 0x008BE0D0 0x008C3B50 0x008CED70 0x008E4D00 0x008E8D00 0x00957340 0x00957370. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0074DD20 | CCombatActionBase CCreatureAction_UndeadIdleUnderground CSoundPair | none |
| 0x0074DDF0 | CCombatActionBase CCreatureAction_OnGenerate | none |
| 0x007ED0A0 | CCreatureActionBase CCreatureAction_AlertToPlayer | CTCActionUseBase CTCCarriedActionUseBase CTCCarriedActionUseDrop CTCCarrying CThingAICreature |
| 0x007ED420 | CCreatureActionBase CCreatureAction_007ed420 | none |
| 0x00855C40 | CCombatActionBase CCreatureAction_BlockCounter CSoundPair CThingCreatureBase | none |
| 0x00855DB0 | CCombatActionBase CCreatureAction_BlockCounter | none |
| 0x0085B8A0 | C | none |
| 0x0085BAF0 | CCombatActionBase FableDestVal_0085baf0_t | none |
| 0x0085BB60 | CCombatActionBase CCreatureActionHeroJump CSoundPair | none |
| 0x0085BBA0 | CCombatActionBase CCreatureActionHeroRunningStop CSoundPair | none |
| 0x008B8560 | CCombatActionBase CCreatureAction_UnsheatheWeapons | none |
| 0x008B85D0 | CCombatActionBase CCreatureAction_UnsheatheWeapons CSoundPair | none |
| 0x008BB2C0 | CCombatActionBase CCreatureAction_BuildWillForceSpell CSoundPair | none |
| 0x008BB5B0 | CCombatActionBase CCreatureAction_BuildUpWillEnflameSpell CSoundPair | none |
| 0x008BB7D0 | CCombatActionBase CCreatureAction_BuildUpPhysicalShieldSpell CSoundPair | none |
| 0x008BBA50 | CCombatActionBase CCreatureAction_BuildWillTurncoatSpell CSoundPair | none |
| 0x008BBC00 | CCombatActionBase CCreatureAction_BuildDrainLifeSpell CSoundPair | none |
| 0x008BC000 | CCombatActionBase CCreatureAction_BuildGhostSwordSpell CSoundPair | none |
| 0x008BC6D0 | CCombatActionBase CCreatureAction_BuildUpWillSummonSpell CSoundPair | none |
| 0x008BCD10 | CCombatActionBase CCreatureAction_CastSpellBase CCreatureAction_CastWillFireballSpell CSoundPair | none |
| 0x008BCD60 | CCombatActionBase CCreatureAction_CastWillFireballSpell CSoundPair | none |
| 0x008BCDB0 | CCombatActionBase CCreatureAction_BuildFireballSpell CSoundPair | none |
| 0x008BD170 | CCharString CCombatActionBase CCreatureAction_BuildUpDivineWrathSpell CSoundPair | none |
| 0x008BD220 | CCombatActionBase CCreatureAction_BuildUpDivineWrathSpell CCreatureAction_ReleaseAndLoopDivineWrathSpell CSoundPair | none |
| 0x008BD2E0 | CCharString CCombatActionBase CCreatureAction_BuildUpUnholyPowerSpell CSoundPair | none |
| 0x008BD390 | CCombatActionBase CCreatureAction_BuildUpUnholyPowerSpell CCreatureAction_ReleaseAndLoopUnholyPowerSpell CSoundPair | none |
| 0x008BE0D0 | CCombatActionBase CCreatureAction_CastWillFireballSpell | none |
| 0x008C38B0 | CCombatActionBase CCombatAction_WillForcePushInto CSoundPair CThingCreatureBase | none |
| 0x008C3B50 | CCombatActionBase CCombatAction_WillForcePushInto | none |
| 0x008CDF90 | CCombatActionBase CCreatureAction_BuildUpTimeSpell CSoundPair | none |
| 0x008CE3F0 | CCombatActionBase CCreatureAction_BuildUpBattleCharge CSoundPair CThingCreatureBase | none |
| 0x008CE630 | CCombatActionBase CCreatureAction_BattleChargeTurnLeft CSoundPair | none |
| 0x008CE690 | CCombatActionBase CCreatureAction_BattleChargeTurnRight CSoundPair | none |
| 0x008CED70 | CCombatActionBase CCreatureAction_BuildUpBattleCharge | none |
| 0x008DFF50 | CCombatActionBase CCreatureActionBase CCreatureAction_ForcePushOutOf CModeBase CModeChargeForcePush CModeStandBase CSoundPair CThingCreatureBase | none |
| 0x008E4800 | CCombatActionBase CCreatureAction_ForcePushOutOf CSoundPair | none |
| 0x008E4D00 | CCombatActionBase CCreatureAction_ForcePushOutOf | none |
| 0x008E8D00 | CCombatActionBase | none |
| 0x008E8DE0 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_BriarRoseInvulnerableTeleport CIntelligentPointer | none |
| 0x008EC700 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_UndeadIdleUnderground CCreatureAction_UndeadReturnToEarth CIntelligentPointer CSoundPair CThingCreatureBase | none |
| 0x00933BB0 | CCreatureActionBase CCreatureAction_AlertToPlayer | CAIBrain CAIStateGroupBase CAIStateGroup_MinionMotherProtectFamily |
| 0x00953750 | CCombatActionBase CCreatureActionBase CCreatureAction_DragonFireBlastBase CCreatureAction_DragonFireBlastForward | none |
| 0x00953EB0 | CCreatureAction_DragonFireBlastBase CCreatureAction_DragonFireBlastForward | none |
| 0x00957340 | CCombatActionBase | none |
| 0x00957370 | CCombatActionBase | none |
| 0x00957400 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_BriarRoseIntoInvulnerable CIntelligentPointer | none |
| 0x00957480 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_BriarRoseForcePush CIntelligentPointer | none |
| 0x00967B40 | CCreatureActionBase CCreatureAction_FillTankardFromJug CCreatureAction_PutDownJug | CAIBrain CAIStateGroupBase CAIStateGroup_TavernServer CMainGameComponent CTCJug CTCTavernTankard CWorld |
| 0x009810B0 | CCreatureAction_SendMessage | CAIFilter_NoOtherYellForHelp |
| 0x00982210 | CCreatureAction_SendMessage | none |
| 0x00982550 | CCreatureActionBase CCreatureAction_SendMessage CSharedPointer SSharedBlock | none |
| 0x00982750 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_SendMessage CDefPointer CIntelligentPointer CMessageEventDef | none |
| 0x00982C10 | CCharString CCombatActionBase CCreatureAction_BeetleTakeOff CSoundPair | none |
| 0x00982C70 | CCharString CCombatActionBase CCreatureAction_BeetleLand CSoundPair | none |

**Five constructors and one destructor change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list: 1c90ef17bf; f50f7fdc38 for 0x008C38B0; 221e99fb7c for 0x007ED420; 38e3487f63 for 0x00982210):**

| Address | Constructor of | Its object in FableWin.pdb | Object of the class's Initialise | File that includes it now |
|---|---|---|---|---|
| 0x008E4800 | CCreatureAction_ForcePushOutOf | creature_modes | creature_action_will | 0x008DFF50, CModeChargeForcePush::FrameUpdate, a row of this kit |
| 0x00953750 | CCreatureAction_DragonFireBlastForward | ai_state_group_dragon | combat_action_dragon | 0x00953A00, the deleting destructor of the class |
| 0x0074DD20 | CCreatureAction_UndeadIdleUnderground | tc_creature_generator (Ego_r.pdb too) | combat_action_undead | 0x008EC700, CCreatureAction_UndeadReturnToEarth::FinishAction, a row of this kit |
| 0x00982210 | CCreatureAction_SendMessage | ai_state_group_actions (Ego_r.pdb too: class table and Clone) | creature_action (its PerformAction) | its own file, with the body in the class |
| 0x008C38B0 | CCombatAction_WillForcePushInto | combat_action_rival_heroes (Ego_r.pdb too) | combat_action_rival_heroes | 0x00974110, CAIStateGroup_JackOfBladesBase::Summon, a row of this kit |

The constructor, the copy constructor, the deleting destructor and Clone of the first three classes stand in the object of the code that uses them, and Initialise in the object of the class. So the constructor was written in the class, not in the class's own source file. 0x008EC700 stands in another object, combat_action_undead.obj, than the separate copy of 0x0074DD20, and has the body expanded in place. The same holds for 0x008C38B0: 0x00974110 stands in ai_state_group_jack_of_blades_stage1.obj and has the body expanded in place. That class has a second user constructor, with two creatures. The expansion (0x009745FE to 0x00974654) is the one with one creature: it calls the base constructor 0x00858030 with the owner and 150, and the other one would call 0x00857F30. The file of 0x00974110 sets `FABLE_RETAIL_WHISPER_JUMP_FILTERS_PASS30` now, so that its copies of 0x008AABC0 and 0x008AB710 (the distance filter) are equal to Fable.exe; at HEAD they differed. At HEAD each name was defined twice: strongly by its own row, and as a pick-any copy by the rows that expand it. Now each is a thin row of a file whose object makes the function with Fable.exe's bytes.

0x00982210 has one call in Fable.exe, 0x00981213 in 0x009810B0 (CAIStateGroupBase::AIAction_FindAGuardAndGiveMessage), and is not expanded there. At HEAD there are two strong definitions of it: its own row and a copy with `__declspec(noinline)` in 0x009810B0, whose register use needs the body in the same file. With the body in the class both rows stay equal without `noinline`.

0x007ED420 is the implicit destructor of CCreatureAction_GiveMoneyToThing (both PDBs mark it as compiler-made). Its caller 0x007ED560 (CTCCarriedActionUseGoldBag::OnActionUse) builds the action with 0x007ED450, gives it to SetCurrentAction 0x006644F0 and destroys it with the call at 0x007ED677. The row is a thin row of 0x007ED560 now, whose object writes the function. The deleting destructor 0x007ED4E0 does not call it.

**New headers** (one class each, used by more than one row):

- engine/CCreatureActionHeroJump.h
- engine/CCreatureAction_BeetleLand.h
- engine/CCreatureAction_BeetleTakeOff.h
- engine/CCreatureAction_BriarRoseForcePush.h
- engine/CCreatureAction_SendMessage.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCombatAction_WillForcePushInto.h | FABLE_RETAIL_CCOMBATACTION_WILLFORCEPUSHINTO_CLONE_INITIALISE | declares Clone and Initialise | 0x00974110 |
| engine/CCreatureActionHeroRunningStop.h | FABLE_RETAIL_CCREATUREACTIONHERORUNNINGSTOP_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0085BBA0 |
| engine/CCreatureAction_BanditKingLunge.h | FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGLUNGE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x009619C0 |
| engine/CCreatureAction_BattleChargeTurnLeft.h | FABLE_RETAIL_CCREATUREACTION_BATTLECHARGETURNLEFT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CE630 |
| engine/CCreatureAction_BattleChargeTurnRight.h | FABLE_RETAIL_CCREATUREACTION_BATTLECHARGETURNRIGHT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CE690 |
| engine/CCreatureAction_BriarRoseInvulnerableTeleport.h | FABLE_RETAIL_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E8DE0 |
| engine/CCreatureAction_BriarRoseInvulnerableTeleport.h | FABLE_RETAIL_VT_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008E8DE0 |
| engine/CCreatureAction_BriarRoseShotFarInto.h | FABLE_RETAIL_VT_CCREATUREACTION_BRIARROSESHOTFARINTO | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00957170 |
| engine/CCreatureAction_BuildDrainLifeSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDDRAINLIFESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BBC00 |
| engine/CCreatureAction_BuildFireballSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDFIREBALLSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BCDB0 |
| engine/CCreatureAction_BuildGhostSwordSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDGHOSTSWORDSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BC000 |
| engine/CCreatureAction_BuildUpBattleCharge.h | FABLE_RETAIL_CCREATUREACTION_BUILDUPBATTLECHARGE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CE3F0 |
| engine/CCreatureAction_BuildUpPhysicalShieldSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDUPPHYSICALSHIELDSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB7D0 |
| engine/CCreatureAction_BuildUpTimeSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDUPTIMESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CDF90 |
| engine/CCreatureAction_BuildUpWillEnflameSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLENFLAMESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB5B0 |
| engine/CCreatureAction_BuildUpWillSummonSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLSUMMONSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BC6D0 |
| engine/CCreatureAction_BuildWillForceSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDWILLFORCESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB2C0 |
| engine/CCreatureAction_BuildWillTurncoatSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDWILLTURNCOATSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BBA50 |
| engine/CCreatureAction_CastWillFireballSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTWILLFIREBALLSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BCD10 0x008BCD60 |
| engine/CCreatureAction_DragonFireBlastBase.h | FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTBASE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00953EB0 |
| engine/CCreatureAction_DragonFireBlastBase.h | FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTBASE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | none by itself: the switch of a derived class sets it |
| engine/CCreatureAction_DragonFireBlastForward.h | FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTFORWARD_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00953EB0 |
| engine/CCreatureAction_ForcePushOutOf.h | FABLE_RETAIL_CCREATUREACTION_FORCEPUSHOUTOF_INLINE_CTOR | the constructor with its body in the class | 0x008DFF50 |
| engine/CCreatureAction_SendMessage.h | FABLE_RETAIL_CCREATUREACTION_SENDMESSAGE_CTOR_BODY | the constructor with its body in the class | 0x009810B0 0x00982210 |
| engine/CCreatureAction_UndeadIdleUnderground.h | FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_INLINE_CTOR | the constructor with its body in the class | 0x008EC700 |
| engine/CCreatureAction_UndeadIdleUnderground.h | FABLE_RETAIL_VT_CCREATUREACTION_UNDEADIDLEUNDERGROUND | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008EC210 0x008EC700 |
| engine/CCreatureAction_UnsheatheWeapons.h | FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008B8560 0x008B8590 0x008B85D0 |
| engine/CCreatureAction_UnsheatheWeapons.h | FABLE_RETAIL_VT_CCREATUREACTION_UNSHEATHEWEAPONS | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008B8560 0x008B8590 0x008B85D0 |

**Two constructors become thin rows.** 0x008BD220 (CCreatureAction_ReleaseAndLoopDivineWrathSpell) and 0x008BD390 (CCreatureAction_ReleaseAndLoopUnholyPowerSpell) hold the constructor of their base class expanded in place. Ego_r.pdb and FableWin.pdb have base and derived constructor in one object, creature_action_will.obj. So the files of the base constructors 0x008BD170 and 0x008BD2E0 hold both functions now, in the order of Fable.exe, and the two rows include them. No constructor is inline in a header, and no home changes its kind.

**Right name against the old home name.** The rows call two constructors of CCombatActionBase by their PDB names: 0x00857F30 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` and 0x00857E40 `??0CCombatActionBase@@IAE@J@Z`. The homes still have old names; C_SIG_4 gives them these.

**Three callers join because they used the name of another class.** 0x007ED0A0 (CTCCarriedActionUseDrop::OnActionUse) calls 0x007ECFD0 and 0x00933BB0 (CAIStateGroup_MinionMotherProtectFamily::Update) calls 0x00933CC0; both named it the constructor of CCreatureAction_AlertToPlayer. 0x00967B40 (CAIStateGroup_TavernServer::FillTankard) calls 0x00842A80 and 0x00842AF0 as FillTankardFromJug and PutDownJug. C_ACTION_5 has the class tables that these constructors store; they belong to CCreatureAction_DropWeapon, CCreatureAction_CallSpouseHome, CCreatureAction_StartFillingTankard and CCreatureAction_StopFillingTankard. The three rows take the classes from the shared headers now.

**One line of the catalogue changes** (ORACLE_EDITS.tsv, rebuild/oracles/auto-re-candidates.tsv). The entry of 0x007ED420 has the made-up name `_global::Dtor_CCreatureActionBaseBase_007ed420`; it takes the name of the two PDBs, `CCreatureAction_GiveMoneyToThing::~CCreatureAction_GiveMoneyToThing`, as in C_ACTION_1 for the same kind of entry. Without it the tracker would call the new name a stand-in.

**Tests.** Two tests change, because each called the stand-in that its row had before. The test of 0x0085BAF0 calls CCreatureActionHeroJump::FinishAction now and checks the same: one call of GetPItem, then one of the base's FinishAction. The test of 0x0085B8A0 had a copy of the function in itself; it calls the row's IsPreventingNormalMovement now and checks the same two cases. The other tests are unchanged. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0074DD20, 0x00855C40, 0x0085BB60, 0x0085BBA0, 0x008A9100, 0x008B8560, 0x008B8590, 0x008B85D0, 0x008BB2C0, 0x008BB5B0, 0x008BB7D0, 0x008BBA50, 0x008BBC00, 0x008BC000, 0x008BC6D0, 0x008BCD10, 0x008BCD60, 0x008BCDB0, 0x008BD170, 0x008BD220, 0x008BD2E0, 0x008BD390, 0x008C38B0, 0x008CDF90, 0x008CE3F0, 0x008CE630, 0x008CE690, 0x008DFF50, 0x008E4800, 0x008E8DE0, 0x008EC700, 0x00953750, 0x00953EB0, 0x00957170, 0x00957400, 0x00957480, 0x009619C0, 0x00974110, 0x00982210, 0x00982750, 0x00982C10, 0x00982C70; wrong as at HEAD in 0x009810B0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0062F3B0: 9 rows; 0x0073AC50: 19 rows; 0x00859A20: 0x008C52B0; 0x0123E7D8: 35 rows.
- 0x009810B0 also writes two one-slot tables whose function has its real name in the row but an old name at its home, as at HEAD: 0x0128FD20 (home 0x00916A50, renamed in C_ACTION_9) and 0x01299350 (home 0x009825F0, `??RCAIFilter_NoOtherYellForHelp@@UBE_NXZ` in the PDBs; claimed for another kit).
- The other tables of the group ACTION are in C_ACTION_1, C_ACTION_2, C_ACTION_3, C_ACTION_5, C_ACTION_7, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 117.
- Behaviour tests (`logs/kit_tests.log`): 117 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 117 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_6: 1186 references, 0 BAD, 0 BAD VALUE, 14 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_6: 117 rows read, 68 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 117 row objects, 0 clashes; 31 new self names, 25 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_6 renamed homes 33 call sites 17 groups to look at 1
- Local classes (`local_models.py`): 60 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 701 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- After the pre-check only comments changed: the unused helper functions in the files of 0x00982210 and 0x00982750 have the mark `Fidelity: scaffolding, not retail`. The objects of 0x00982210, 0x00982550, 0x00982750 and 0x009810B0 are the same before and after.
- Full gate, all steps, on this stage: GATES_PASS on 8d1f49f324 (`logs/land_check.log`).

## Landing

- Queue subject: land: 35 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 16 functions of the tables get their real names. No function changes.
