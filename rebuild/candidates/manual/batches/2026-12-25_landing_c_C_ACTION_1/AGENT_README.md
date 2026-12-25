# C_ACTION_1: 46 class tables of the creature actions get their whole list of functions, first part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

93 rows. 41 functions take another name; the others keep theirs and only call by better names. Shared headers: 32 edited, 10 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0066A4F0 | `void DestVal_Music_B(Obj *, void *)` | `CCombatAction_GenericStrikeResponseBase::~CCombatAction_GenericStrikeResponseBase(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0066A510 | `void CObject_0066a510::DestroyMembers(void)` | `CCombatAction_GenericStrikeResponse::~CCombatAction_GenericStrikeResponse(void)` | FableWin.pdb, Ego_d.pdb |
| 0x006DFCB0 | `CCreatureAction_ShowTrophy * CCreatureAction_ShowToSheatheTrophy::Clone(void)` | `CCreatureActionBase * CCreatureAction_ShowToSheatheTrophy::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F5550 | `bool CCreatureAction_ScreamerDrainAttack_IsToFaceTargetAtStart(void)` | `bool CCreatureAction_ScreamerDrainAttack::IsToFaceTargetAtStart(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F5560 | `bool CCreatureAction_ScreamerDrainAttack_IsToFaceTarget(void)` | `bool CCreatureAction_ScreamerDrainAttack::IsToFaceTarget(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F5570 | `int CCreatureAction_ScreamerDrainAttack_GetAnimationTransitionInTime(void)` | `long CCreatureAction_ScreamerDrainAttack::GetAnimationTransitionInTime(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F5720 | `void CCombatAction_GenericStrikeResponseBase::SetHitter(CBaseObject *)` | `void CCombatAction_GenericStrikeResponseBase::SetHitter(CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F7EC0 | `void * CCombatAction_StrikeResponseMazeDoForcePush_scalar_deleting_destructor(CCombatAc...` | `void * CCombatAction_StrikeResponseMazeDoForcePush::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F7F00 | `void * CCombatAction_StrikeResponseScorpionKing_scalar_deleting_destructor(CCombatActio...` | `void * CCombatAction_StrikeResponseScorpionKing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F80F0 | `void * CCreatureAction_BanditKingGetHit_scalar_deleting_destructor(CCreatureAction_Band...` | `void * CCreatureAction_BanditKingGetHit::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F8110 | `void * CCreatureAction_HobbeSpellcasterAim_CompositeScalarDeletingDestructor(void *, in...` | `void * CCreatureAction_HobbeSpellcasterAim::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F8160 | `void * CCreatureAction_NymphGetHit_scalar_deleting_destructor(CCreatureAction_NymphGetH...` | `void * CCreatureAction_NymphGetHit::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F8180 | `void * CCreatureAction_NymphGetHitDie_scalar_deleting_destructor(CCreatureAction_NymphG...` | `void * CCreatureAction_NymphGetHitDie::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F81A0 | `void * CCreatureAction_SummonerFlameSlice_CompositeScalarDeletingDestructor(void *, int...` | `void * CCreatureAction_SummonerFlameSlice::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F8390 | `CCombatAction_GenericStrikeResponseBase * CCombatAction_StrikeResponseMazeDoForcePush::...` | `CCreatureActionBase * CCombatAction_StrikeResponseMazeDoForcePush::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F8500 | `CCombatAction_GenericStrikeResponseBase * CCombatAction_StrikeResponseScorpionKing::Clo...` | `CCreatureActionBase * CCombatAction_StrikeResponseScorpionKing::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F8830 | `CCombatAction_GenericStrikeResponseBase * CCreatureAction_BanditKingGetHit::Clone(void)` | `CCreatureActionBase * CCreatureAction_BanditKingGetHit::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F88E0 | `CCombatActionBase * CCreatureAction_HobbeSpellcasterFire::Clone(void)` | `CCreatureActionBase * CCreatureAction_HobbeSpellcasterFire::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006F8980 | `CBase_006f83c0 * CCreatureAction_NymphGetHitDie::Clone(void)` | `CCreatureActionBase * CCreatureAction_NymphGetHitDie::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00718790 | `void * CCreatureAction_ReloadMissileWeapon_CompositeScalarDeletingDestructor(void *, in...` | `void * CCreatureAction_ReloadMissileWeapon::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0074DCB0 | `void CCreatureAction_UndeadRiseUp_PerformAction(void)` | `void CCreatureAction_UndeadRiseUp::PerformAction(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0074DCC0 | `bool CCreatureAction_UndeadRiseUp_IsKnockdownStrike(void)` | `bool CCreatureAction_UndeadRiseUp::IsKnockdownStrike(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0074DCD0 | `bool CCreatureAction_UndeadRiseUp_IsBlockable(void)` | `bool CCreatureAction_UndeadRiseUp::IsBlockable(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0074DCF0 | `bool CCreatureAction_UndeadRiseUp_WaitForMeshToLoad(void)` | `bool CCreatureAction_UndeadRiseUp::WaitForMeshToLoad(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0074DF80 | `CCombatActionBase * CCreatureAction_UndeadRiseUp::Clone(void)` | `CCreatureActionBase * CCreatureAction_UndeadRiseUp::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008440C0 | `CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(CThingCreatureBa...` | `CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(CThingCreatureBase &, CThing &, CCharString const &, NCreatureMode::EMode)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008B6520 | `_CCreatureAction_ProjectileCrouch_Initialise` | `void CCreatureAction_ProjectileCrouch::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008B87C0 | `void * CCreatureAction_ProjectileCrouch_scalar_deleting_destructor(CCreatureAction_Proj...` | `void * CCreatureAction_ProjectileCrouch::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BBBA0 | `CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell(CThingCr...` | `CCreatureAction_CastWillDrainLifeSpell::CCreatureAction_CastWillDrainLifeSpell(CThingCreatureBase &, CThingCreatureBase *, long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BEDC0 | `void CCreatureAction_GenericAimProjectileWeapon_Methods::OnAnimationLoaded(void)` | `void CCreatureAction_GenericAimProjectileWeapon::OnAnimationLoaded(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3BC0 | `void * CCreatureAction_BriarRoseConcentrateOutof_scalar_deleting_destructor(CCreatureAc...` | `void * CCreatureAction_BriarRoseConcentrateOutof::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3D60 | `CCombatActionBase * CCreatureAction_BriarRoseConcentrateOutof::Clone(void)` | `CCreatureActionBase * CCreatureAction_BriarRoseConcentrateOutof::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C9DD0 | `void CCreatureAction_NymphGetHit_Methods::OnAnimationLoaded(void)` | `void CCreatureAction_NymphGetHit::OnAnimationLoaded(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008F4D00 | `CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase *, CThing...` | `CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase &, CThing &, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008F55F0 | `unsigned char CCreatureAction_DragonFlight_Methods::IsToFaceTarget(void)` | `bool CCreatureAction_DragonFlight::IsToFaceTarget(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008F56A0 | `void * CCreatureAction_DragonFlight_scalar_deleting_destructor(CCreatureAction_DragonFl...` | `void * CCreatureAction_DragonFlight::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00922EE0 | `CCreatureAction_RemoveFoodFromTable::CCreatureAction_RemoveFoodFromTable(CThingCreature...` | `CCreatureAction_RemoveFoodFromTable::CCreatureAction_RemoveFoodFromTable(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00923B60 | `void * CCreatureAction_RemoveFoodFromTable_CompositeScalarDeletingDestructor(void *, in...` | `void * CCreatureAction_RemoveFoodFromTable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0094B350 | `void * CCreatureAction_PickUpTankard_CompositeScalarDeletingDestructor(void *, int, uns...` | `void * CCreatureAction_PickUpTankard::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009680D0 | `CCreatureActionBase * CCreatureAction_PickUpJug::Clone(void)` | `CCreatureActionBase * CCreatureAction_PickUpJug::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0096D480 | `void * CCreatureAction_StartEatingAtTable_CompositeScalarDeletingDestructor(void *, int...` | `void * CCreatureAction_StartEatingAtTable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0062F3B0 | `CCombatActionBase::CCombatActionBase(CCombatActionBase const &)` | 0x006F8560, 0x006F8890 |
| 0x006924B0 | `CAnimationEntry const & CCreatureActionBase::GetRandomAnimFromName(CThingCreatureBase const &, CCharString const &)` | 0x008440C0 |
| 0x00693B30 | `CCreatureActionBase::CCreatureActionBase(CThingCreatureBase &, float, float, CAnimationEntry const &, CSoundPair cons...` | 0x008440C0 |
| 0x006F0810 | `std::vector<C3DVector>::vector<C3DVector>(std::vector<C3DVector> const &)` | 0x00953DF0 |
| 0x006F83C0 | `CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(CCombatAction_GenericStrikeResponseB...` | 0x006F8980 |
| 0x00857520 | `void CCombatActionBase::Initialise(void)` | 0x008B6520 |
| 0x00857E40 | `CCombatActionBase::CCombatActionBase(long)` | 0x008BBB10 |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 0x00909E30, 0x0090A1F0 |
| 0x00859EF0 | `void CCombatActionBase::OnAnimationLoaded(void)` | 0x008BEDC0, 0x008C9DD0 |
| 0x008BFA40 | `CCreatureAction_GenericFireProjectileWeapon::CCreatureAction_GenericFireProjectileWeapon(void)` | 0x006F5AC0 |
| 0x00922F50 | `CCreatureAction_AddFoodToTable::CCreatureAction_AddFoodToTable(CThingCreatureBase &)` | 0x009236C0 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x006F5720 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x006F8560, 0x006F8890 |
| 0x0125A858 | `const CIntelligentPointer<CThingObject>::`vftable'` | 0x00719DD0 |
| 0x01296C9C | `const CCreatureAction_StartEatingAtTable::`vftable'` | 0x0096C9A0 |

**Not a plain rename.** Two destructor names change places: `??1CCombatAction_GenericStrikeResponseBase@@UAE@XZ` moves from 0x0066A510 to 0x0066A4F0, and 0x0066A510 becomes `??1CCombatAction_GenericStrikeResponse@@UAE@XZ` (reason below); after the kit no binding line has the old pair. The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 93 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 46 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x01288544 | CCreatureAction_DragonFlight | 81 | 1, 2 | 1 | 81 | 0x008F4CB0 0x008F4D00 0x008F4D60 0x008F5740 |
| 0x01294374 | CCreatureAction_DragonBurninateInto | 81 | 1, 70 | 0 to 33 | 81 | 0x00951430 0x009537B0 0x00953A40 0x00953DF0 |
| 0x0125F9F4 | CCreatureAction_ShowToSheatheTrophy | 70 | 1, 2 | 0, 1, 2 | 70 | 0x006DD8F0 0x006DF8C0 0x006DFCB0 |
| 0x01261F7C | CCreatureAction_ScreamerDrainAttack | 81 | 1, 12, 70 | 1, 11, 31 | 81 | 0x006F5530 0x006F5C10 0x006F8210 |
| 0x01263BAC | CCreatureAction_BanditKingGetHit | 81 | 1, 70 | 1, 38 | 81 | 0x006F5A40 0x006F5C10 0x006F8830 |
| 0x01263CF4 | CCreatureAction_HobbeSpellcasterAim | 81 | 1, 70 | 1, 30 | 81 | 0x006F5A70 0x006F5C10 0x006F8890 |
| 0x01263E3C | CCreatureAction_HobbeSpellcasterFire | 81 | 1, 70 | 1, 32 | 81 | 0x006F5AC0 0x006F5C10 0x006F88E0 |
| 0x01263F84 | CCreatureAction_NymphGetHit | 81 | 1, 70 | 1, 36 | 81 | 0x006F5B00 0x006F5C10 0x006F8940 |
| 0x012640CC | CCreatureAction_NymphGetHitDie | 81 | 1, 70 | 1, 35 | 81 | 0x006F5B20 0x006F5C10 0x006F8980 |
| 0x0127AC94 | CCreatureAction_ProjectileCrouch | 81 | 1, 3 | 0, 2 | 81 | 0x008B8260 0x008B8310 0x008B8A10 |
| 0x012629BC | CCreatureAction_WaspQueenDeath | 81 | 1, 70 | 1, 32 | 81 | 0x006F5C10 0x006F8560 |
| 0x012656A4 | CCreatureAction_ReloadMissileWeapon | 70 | 1, 70 | 1 | 70 | 0x00718710 0x00719DD0 |
| 0x01268F44 | CCreatureAction_UndeadRiseUp | 81 | 1, 70 | 1, 36 | 81 | 0x0074ACE0 0x0074DF80 |
| 0x0127E604 | CCreatureAction_BeingForcePushed | 81 | 1, 81 | 1 | 81 | 0x008BD0B0 0x008BEB40 |
| 0x012963A4 | CCreatureAction_PickUpJug | 70 | 1, 2 | 1, 2 | 70 | 0x00967930 0x009680D0 |
| 0x012625E4 | CCombatAction_StrikeResponseMazeDoForcePush | 81 | 1, 70 | 1, 37 | 81 | 0x006F5690 0x006F5C10 0x006F8390 |
| 0x01262874 | CCombatAction_StrikeResponseScorpionKing | 81 | 1, 70 | 1, 36 | 81 | 0x006F5790 0x006F5C10 0x006F8500 |
| 0x01280BB4 | CCreatureAction_BriarRoseConcentrateOutof | 81 | 1 | 1 | 81 | 0x008C2CB0 0x008C3D60 |
| 0x012620C4 | CCreatureAction_ScreamerDrainOutOf | 81 | 70 | 31, 32 | 81 | 0x006F5C10 0x008B9010 |
| 0x01262EDC | CCreatureAction_InterruptableMidAttack | 81 | 1, 70 | 0, 1, 33 | 81 | 0x006F5C10 0x008AE160 0x00909E30 0x0090A1F0 |
| 0x012645EC | CCreatureAction_CastWillDrainLifeSpell | 81 | 1, 12, 81 | 0, 1, 11 | 81 | 0x006F8210 0x008BBB10 0x008BBBA0 0x008C3D60 |
| 0x01268C9C | CCreatureAction_RiseUp | 81 | 1 | 1 | 81 | 0x0074DAC0 0x0074DF80 0x008BD880 |
| 0x0125F7B4 | CCreatureAction_ShowTrophy | 70 | 1, 70 | 0, 1 | 70 | 0x006DF7C0 0x006DF8C0 |
| 0x012632B4 | CCreatureAction_CombatIdle | 81 | 1, 70 | 1, 32 | 81 | 0x006F5C10 0x00906AC0 |
| 0x012633FC | CCreatureAction_CombatBoast | 81 | 1, 70 | 1, 32 | 81 | 0x006F5C10 0x00906B00 |
| 0x0126220C | CCreatureAction_ScreamerIdle | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x01262354 | CCreatureAction_ScreamerAdvance | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x0126249C | CCreatureAction_ScreamerBackOff | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x0126272C | CCreatureAction_ScorpionKingDeath | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x01262B04 | CCreatureAction_RockTrollFallToDeath | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x01262C4C | CCreatureAction_InterruptableFarAttack | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x01262D94 | CCreatureAction_InterruptableNearAttack | 81 | 70 | 30 | 81 | 0x006F5C10 |
| 0x01263024 | CCreatureAction_LeapBack | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x0126316C | CCreatureAction_MidAttackKnockdown | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x01263544 | CCreatureAction_TurnStrikeLeft | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x0126368C | CCreatureAction_TurnStrikeRight | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x012637D4 | CCreatureAction_GenericStrafeLeft | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x0126391C | CCreatureAction_GenericStrafeRight | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x01263A64 | CCreatureAction_BreakIntoMelee | 81 | 70 | 32 | 81 | 0x006F5C10 |
| 0x0126435C | CCreatureAction_SummonerStrike | 81 | 70 | 33 | 81 | 0x006F5C10 |
| 0x012644A4 | CCreatureAction_SummonerDie | 81 | 70 | 33 | 81 | 0x006F5C10 |
| 0x01264214 | CCreatureAction_SummonerFlameSlice | 81 | 1, 70 | 1, 32 | 81 | 0x006F5B50 0x006F5C10 |
| 0x012753E4 | CCreatureAction_PickUpThingAtTable | 70 | 1 | 1 | 70 | 0x008440C0 |
| 0x0129007C | CCreatureAction_RemoveFoodFromTable | 70 | 1, 70 | 1 | 70 | 0x00922EE0 0x00923BB0 |
| 0x01292D6C | CCreatureAction_PickUpTankard | 70 | 1, 70 | 1 | 70 | 0x00947B70 0x0094B6A0 |
| 0x01296C9C | CCreatureAction_StartEatingAtTable | 70 | 2, 70 | 1, 2 | 70 | 0x0096C9A0 0x0096D4D0 |

**Tables that stay wrong in a row of the kit:** the table of CBaseIntelligentPointer (0x0129C95C, one slot) in 0x006DF7C0. The home of its deleting destructor, 0x00A01C50, has the destructor expanded (54 bytes), because it stands in the file that defines the destructor 0x00A01C10. This row's file only has the declaration, so its copy calls the destructor (30 bytes), as at HEAD. All other tables of the row are right now. The table of CIntelligentPointer<CThingObject> (0x0125A858) in 0x009236C0 also stays wrong, as at HEAD: the row keeps its local class CIntelligentPointerThingObject, so slot 0 has the wrong deleting destructor and one slot (0x0133D820) is named v00. It is on the list for a later table kit, which takes the class from engine/CIntelligentPointer.h, as 0x00719DD0 does.

**Renamed homes.** 41 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x006DFCB0 | `?Clone@CCreatureAction_ShowToSheatheTrophy@@QAEPAVCCreatureAction_ShowTrophy@@XZ` | `?Clone@CCreatureAction_ShowToSheatheTrophy@@UBEPAVCCreatureActionBase@@XZ` |
| 0x006F5550 | `?CCreatureAction_ScreamerDrainAttack_IsToFaceTargetAtStart@@YI_NXZ` | `?IsToFaceTargetAtStart@CCreatureAction_ScreamerDrainAttack@@UBE_NXZ` |
| 0x006F5560 | `?CCreatureAction_ScreamerDrainAttack_IsToFaceTarget@@YI_NXZ` | `?IsToFaceTarget@CCreatureAction_ScreamerDrainAttack@@UBE_NXZ` |
| 0x006F5570 | `?CCreatureAction_ScreamerDrainAttack_GetAnimationTransitionInTime@@YIHXZ` | `?GetAnimationTransitionInTime@CCreatureAction_ScreamerDrainAttack@@UBEJXZ` |
| 0x006F5720 | `?SetHitter@CCombatAction_GenericStrikeResponseBase@@QAEXPAVCBaseObject@@@Z` | `?SetHitter@CCombatAction_GenericStrikeResponseBase@@UAEXABVCThing@@@Z` |
| 0x006F7EC0 | `?CCombatAction_StrikeResponseMazeDoForcePush_scalar_deleting_destructor@@YIPAXPAVCCombatAction_StrikeResponseMazeDoForcePush@@HI@Z` | `??_GCCombatAction_StrikeResponseMazeDoForcePush@@UAEPAXI@Z` |
| 0x006F7F00 | `?CCombatAction_StrikeResponseScorpionKing_scalar_deleting_destructor@@YIPAXPAVCCombatAction_StrikeResponseScorpionKing@@HI@Z` | `??_GCCombatAction_StrikeResponseScorpionKing@@UAEPAXI@Z` |
| 0x006F80F0 | `?CCreatureAction_BanditKingGetHit_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BanditKingGetHit@@HI@Z` | `??_GCCreatureAction_BanditKingGetHit@@UAEPAXI@Z` |
| 0x006F8110 | `?CCreatureAction_HobbeSpellcasterAim_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_HobbeSpellcasterAim@@UAEPAXI@Z` |
| 0x006F8160 | `?CCreatureAction_NymphGetHit_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphGetHit@@HI@Z` | `??_GCCreatureAction_NymphGetHit@@UAEPAXI@Z` |
| 0x006F8180 | `?CCreatureAction_NymphGetHitDie_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphGetHitDie@@HI@Z` | `??_GCCreatureAction_NymphGetHitDie@@UAEPAXI@Z` |
| 0x006F81A0 | `?CCreatureAction_SummonerFlameSlice_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_SummonerFlameSlice@@UAEPAXI@Z` |
| 0x006F8390 | `?Clone@CCombatAction_StrikeResponseMazeDoForcePush@@QAEPAVCCombatAction_GenericStrikeResponseBase@@XZ` | `?Clone@CCombatAction_StrikeResponseMazeDoForcePush@@EBEPAVCCreatureActionBase@@XZ` |
| 0x006F8500 | `?Clone@CCombatAction_StrikeResponseScorpionKing@@QAEPAVCCombatAction_GenericStrikeResponseBase@@XZ` | `?Clone@CCombatAction_StrikeResponseScorpionKing@@EBEPAVCCreatureActionBase@@XZ` |
| 0x006F8830 | `?Clone@CCreatureAction_BanditKingGetHit@@QAEPAVCCombatAction_GenericStrikeResponseBase@@XZ` | `?Clone@CCreatureAction_BanditKingGetHit@@UBEPAVCCreatureActionBase@@XZ` |
| 0x006F88E0 | `?Clone@CCreatureAction_HobbeSpellcasterFire@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_HobbeSpellcasterFire@@UBEPAVCCreatureActionBase@@XZ` |
| 0x006F8980 | `?Clone@CCreatureAction_NymphGetHitDie@@QAEPAUCBase_006f83c0@@XZ` | `?Clone@CCreatureAction_NymphGetHitDie@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00718790 | `?CCreatureAction_ReloadMissileWeapon_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_ReloadMissileWeapon@@UAEPAXI@Z` |
| 0x0074DCB0 | `?CCreatureAction_UndeadRiseUp_PerformAction@@YIXXZ` | `?PerformAction@CCreatureAction_UndeadRiseUp@@UAEXXZ` |
| 0x0074DCC0 | `?CCreatureAction_UndeadRiseUp_IsKnockdownStrike@@YI_NXZ` | `?IsKnockdownStrike@CCreatureAction_UndeadRiseUp@@UBE_NXZ` |
| 0x0074DCD0 | `?CCreatureAction_UndeadRiseUp_IsBlockable@@YI_NXZ` | `?IsBlockable@CCreatureAction_UndeadRiseUp@@UBE_NXZ` |
| 0x0074DCF0 | `?CCreatureAction_UndeadRiseUp_WaitForMeshToLoad@@YI_NXZ` | `?WaitForMeshToLoad@CCreatureAction_UndeadRiseUp@@MBE_NXZ` |
| 0x0074DF80 | `?Clone@CCreatureAction_UndeadRiseUp@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_UndeadRiseUp@@UBEPAVCCreatureActionBase@@XZ` |
| 0x008B6520 | `_CCreatureAction_ProjectileCrouch_Initialise` | `?Initialise@CCreatureAction_ProjectileCrouch@@UAEXXZ` |
| 0x008B87C0 | `?CCreatureAction_ProjectileCrouch_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ProjectileCrouch@@HI@Z` | `??_GCCreatureAction_ProjectileCrouch@@UAEPAXI@Z` |
| 0x008BBBA0 | `??0CCreatureAction_CastWillDrainLifeSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@JJ@Z` | `??0CCreatureAction_CastWillDrainLifeSpell@@QAE@AAVCThingCreatureBase@@PAV1@JJ@Z` |
| 0x008BEDC0 | `?OnAnimationLoaded@CCreatureAction_GenericAimProjectileWeapon_Methods@@QAEXXZ` | `?OnAnimationLoaded@CCreatureAction_GenericAimProjectileWeapon@@UAEXXZ` |
| 0x008C3BC0 | `?CCreatureAction_BriarRoseConcentrateOutof_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BriarRoseConcentrateOutof@@HI@Z` | `??_GCCreatureAction_BriarRoseConcentrateOutof@@UAEPAXI@Z` |
| 0x008C3D60 | `?Clone@CCreatureAction_BriarRoseConcentrateOutof@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_BriarRoseConcentrateOutof@@UBEPAVCCreatureActionBase@@XZ` |
| 0x008C9DD0 | `?OnAnimationLoaded@CCreatureAction_NymphGetHit_Methods@@QAEXXZ` | `?OnAnimationLoaded@CCreatureAction_NymphGetHit@@UAEXXZ` |
| 0x008F55F0 | `?IsToFaceTarget@CCreatureAction_DragonFlight_Methods@@QAEEXZ` | `?IsToFaceTarget@CCreatureAction_DragonFlight@@UBE_NXZ` |
| 0x008F56A0 | `?CCreatureAction_DragonFlight_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonFlight@@HI@Z` | `??_GCCreatureAction_DragonFlight@@UAEPAXI@Z` |
| 0x009680D0 | `?Clone@CCreatureAction_PickUpJug@@QAEPAVCCreatureActionBase@@XZ` | `?Clone@CCreatureAction_PickUpJug@@UBEPAVCCreatureActionBase@@XZ` |
| 0x008440C0 | `??0CCreatureAction_PickUpThingAtTable@@QAE@PAVCThingCreatureBase@@PAVCThing@@JJ@Z` | `??0CCreatureAction_PickUpThingAtTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@W4EMode@NCreatureMode@@@Z` |
| 0x00922EE0 | `??0CCreatureAction_RemoveFoodFromTable@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_RemoveFoodFromTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x00923B60 | `?CCreatureAction_RemoveFoodFromTable_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_RemoveFoodFromTable@@UAEPAXI@Z` |
| 0x0094B350 | `?CCreatureAction_PickUpTankard_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickUpTankard@@UAEPAXI@Z` |
| 0x0096D480 | `?CCreatureAction_StartEatingAtTable_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_StartEatingAtTable@@UAEPAXI@Z` |
| 0x0066A4F0 | `?DestVal_Music_B@@YIXPAUObj@@PAX@Z` | `??1CCombatAction_GenericStrikeResponseBase@@UAE@XZ` |
| 0x0066A510 | `?DestroyMembers@CObject_0066a510@@QAEXXZ` | `??1CCombatAction_GenericStrikeResponse@@UAE@XZ` |
| 0x008F4D00 | `??0CCreatureAction_DragonFlight@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z` |

**Seven constructors change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 4c60e79468):**

- 0x006F5530 CCreatureAction_ScreamerDrainAttack
- 0x006F5690 CCombatAction_StrikeResponseMazeDoForcePush
- 0x006F5790 CCombatAction_StrikeResponseScorpionKing
- 0x006F5A40 CCreatureAction_BanditKingGetHit
- 0x006F5A70 CCreatureAction_HobbeSpellcasterAim
- 0x006F5B00 CCreatureAction_NymphGetHit
- 0x006F5B20 CCreatureAction_NymphGetHitDie

In Fable.exe the factory of the creature actions 0x006F5C10 has all seven expanded in place, so their bodies were visible in its file. Ego_d.pdb has all seven in creature_action_register.obj, the object of the factory. Nothing in Fable.exe calls the separate copies. The class in the shared header has the constructor with its body behind a switch; the row and the factory set it. 0x008BBB10 (CCreatureAction_CastWillDrainLifeSpell) is not one of them: it stays a strong function, declared in the header and defined in its own row only.

**Three more constructors change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 28f176b6f3):**

| Address | Constructor of | Source files that have the body expanded in place (objects of both PDBs for the function around each store of the class table) | File that includes it now |
|---|---|---|---|
| 0x00906AC0 | CCreatureAction_CombatIdle | combat_sequence_bandit, combat_sequence_whisper, ai_state_group_maze, ai_state_group_jack_of_blades_stage1 | 0x00906940, CCombatSequence_BanditIdleMiddle::OnCreate |
| 0x00906B00 | CCreatureAction_CombatBoast | combat_sequence_bandit (0x00906A25), combat_sequence_whisper (0x0090A0F5) | 0x009069E0, CCombatSequence_BanditBoast::OnCreate |
| 0x008AE160 | CCreatureAction_InterruptableMidAttack | combat_sequence_bandit, combat_sequence_villager, combat_sequence_whisper; its own copy stands in game_script_interface_actions | 0x0090A1F0, a row of this kit |

A body that several source files expand was written in the class. In FableWin.pdb the constructor of CombatBoast stands behind its first user, CCombatSequence_BanditBoast::OnCreate, and the Initialise functions of CombatIdle and CombatBoast stand in another object, combat_action.obj. The stores in creature_action_register belong to default and copy constructors and prove nothing. At HEAD each of the three names was defined twice: strongly by its own row, and as a pick-any copy by the rows that expand it. Now each is a thin row of a file whose object makes the function with Fable.exe's bytes.

**0x009537B0 becomes a thin row and stays strong.** At HEAD the constructor of CCreatureAction_DragonBurninateInto was defined strongly in two files, its own and that of 0x00951430, its one caller. It includes the file of 0x00951430 now. The copy of `vector<C3DVector>::_M_insert_overflow` (home 0x0066E370) in that file differed from Fable.exe at HEAD. The file sets the two STLport switches of its neighbour 0x00951070 (`FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26`, `FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE`), and the copy is equal now. Its own second definition of `CAIStateGroup_JackDragon::IsStillRunnable` (home 0x0094FDF0) is gone too: Fable.exe expands that function at both places in 0x00951430, and the file writes the two conditions out. An `inline` and a forced-inline body were tried first: the calls were expanded, but the object still held a copy of the function.

**Three rows declare the destructor of CCombatActionBase.** 0x008B8260, 0x008B8310 and 0x008F5740 keep a local class for it (reasons in the list of local classes). Without the declaration their objects would make a second, different copy of `??1CCombatActionBase@@UAE@XZ` (0x0062E900) or of a deleting destructor.

**Two tables leave the object of 0x006DF8C0 (VT_GONE.tsv).** It includes the file of 0x006DFCB0 now, which does not write the tables of CIntelligentPointer<CThing> (0x01238C6C) and CCreatureAction_ShowTrophy (0x0125F7B4). 0x006DF7C0, a row of this kit, writes both whole.

**Deleting destructors.** 14 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x006F7EC0 0x006F7F00 0x006F80F0 0x006F8110 0x006F8160 0x006F8180 0x006F81A0 0x00718790 0x008B87C0 0x008C3BC0 0x008F56A0 0x00923B60 0x0094B350 0x0096D480. The gate does not ask a HOME_CHANGE line for a deleting destructor.

The three Clone rows 0x00923BB0, 0x0094B6A0 and 0x0096D4D0 also write a copy of such a function. At HEAD the copy has other bytes than Fable.exe; on the shared headers it is equal. 0x006F5B50, the constructor of CCreatureAction_SummonerFlameSlice, wrote a table with one function; it stays a strong function: the shared header declares it behind a switch that only this row sets, and the factory goes on expanding the inline form.

**Two destructors were bound the wrong way round.** 0x0066A4F0 and 0x0066A510 stand side by side and have the same 22 bytes. At HEAD the name `??1CCombatAction_GenericStrikeResponseBase@@UAE@XZ` was bound to 0x0066A510, through the call in CThingCreatureBase::ReactToGenericStrike (0x00667450). Fable.exe calls 0x0066A4F0 from seven places, all of them deleting destructors of classes that stand over GenericStrikeResponseBase, and all seven are rows of this kit: it is the destructor of that base class. 0x0066A510 has one caller, 0x00667450 (at 0x00667B19), where a local CCombatAction_GenericStrikeResponse ends: it is `??1CCombatAction_GenericStrikeResponse@@UAE@XZ`. FableWin.pdb has both names in the object of that file (thing_creature_base.obj). With the implicit destructor in the header the object of 0x00667450 writes both functions with the bytes of Fable.exe, but its copy of `?Release@?$CDefPointer@$$CBVCExplosionDef@@@@QAEXXZ` (0x004D6AD8) has other bytes than Fable.exe, at HEAD too. So 0x0066A4F0 stands on the shared headers with an unused helper that makes the compiler write both destructors, and 0x0066A510 is a thin row of that file. **Both change from strong to pick-any (HOME_CHANGE.tsv):** compiler-generated in Ego_r.pdb and FableWin.pdb (tpi_flags.py), implicit form, no store of a class table (owner rule 2026-12-19). 0x00868330 and 0x008C3B10 call 0x0066A4F0 under its own name now. They keep their own stand-in names: they are slot 0 of the tables 0x012771FC and 0x012808EC, which are not in this kit.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0066A4F0 | CCombatActionBase Obj Sub | none |
| 0x0066A510 | CCombatActionBase CObject_0066a510 | none |
| 0x006DD8F0 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_ShowToSheatheTrophy CCreatureAction_ShowTrophy CCreatureAction_UnsheatheItemFromInventory CCreatureAction_UnsheatheToShowToSheatheTrophy CIntelligentPointer CThing CThingCreatureBase | none |
| 0x006DF8C0 | CBaseClassNonCopyable CBaseObject CCreatureActionBase CCreatureAction_ShowToSheatheTrophy CCreatureAction_ShowTrophy | none |
| 0x006DFCB0 | CCreatureAction_ShowToSheatheTrophy CCreatureAction_ShowTrophy | none |
| 0x006F5530 | CCreatureAction_CastWillDrainLifeSpell CCreatureAction_ScreamerDrainAttack | none |
| 0x006F5690 | CCombatAction_GenericStrikeResponseBase CCombatAction_StrikeResponseMazeDoForcePush | none |
| 0x006F5720 | CBaseIntelligentPointer CCombatAction_GenericStrikeResponseBase CIntelligentPointer | none |
| 0x006F5790 | CCombatAction_GenericStrikeResponseBase CCombatAction_StrikeResponseScorpionKing | none |
| 0x006F5A40 | CCombatAction_GenericStrikeResponseBase CCreatureAction_BanditKingGetHit | none |
| 0x006F5A70 | CCreatureAction_GenericAimProjectileWeapon CCreatureAction_HobbeSpellcasterAim | none |
| 0x006F5AC0 | C3DAnimFileHelpersChunk CCreatureAction_HobbeSpellcasterFire | none |
| 0x006F5B00 | CCombatAction_GenericStrikeResponseBase CCreatureAction_NymphGetHit | none |
| 0x006F5B20 | CCombatAction_GenericStrikeResponseBase CCreatureAction_NymphGetHitDie | none |
| 0x006F5B50 | CCombatActionBase CCreatureAction_SummonerFlameSlice | none |
| 0x006F5C10 | CCombatAction_StrikeResponseMazeDoForcePush CCreatureAction_CastWillDrainLifeSpell CCreatureAction_HobbeSpellcasterAim CCreatureAction_HobbeSpellcasterFire CCreatureAction_WaspQueenDeath | CCreatureAction_BanditKingStuckGetHit CCreatureAction_BreakIntoMelee CCreatureAction_ChargeStrike CCreatureAction_MidAttackKnockdown CCreatureAction_RockTrollFallToDeath CCreatureAction_ScreamerDie CCreatureAction_TurnStrikeLeft CCreatureAction_TurnStrikeRight |
| 0x006F7EC0 | CCombatAction_StrikeResponseMazeDoForcePush | none |
| 0x006F7F00 | CCombatAction_StrikeResponseScorpionKing | none |
| 0x006F80F0 | CCreatureAction_BanditKingGetHit | none |
| 0x006F8110 | CCombatActionBase | none |
| 0x006F8160 | CCreatureAction_NymphGetHit | none |
| 0x006F8180 | CCreatureAction_NymphGetHitDie | none |
| 0x006F81A0 | CCombatActionBase | none |
| 0x006F8210 | CCombatActionBase CCreatureActionBase CCreatureAction_CastWillDrainLifeSpell CCreatureAction_ScreamerDrainAttack | none |
| 0x006F8390 | CCombatAction_GenericStrikeResponseBase CCombatAction_StrikeResponseMazeDoForcePush | none |
| 0x006F8500 | CCombatAction_GenericStrikeResponseBase CCombatAction_StrikeResponseScorpionKing | none |
| 0x006F8560 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_WaspQueenDeath CIntelligentPointer | none |
| 0x006F8830 | CCombatAction_GenericStrikeResponseBase CCreatureAction_BanditKingGetHit | none |
| 0x006F8890 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_HobbeSpellcasterAim CIntelligentPointer | none |
| 0x006F88E0 | CCombatActionBase CCreatureAction_HobbeSpellcasterFire | none |
| 0x006F8940 | CCombatAction_GenericStrikeResponseBase CCreatureAction_NymphGetHit | none |
| 0x006F8980 | CBase_006f83c0 CCreatureAction_NymphGetHitDie | none |
| 0x00718790 | CCreatureActionBase | none |
| 0x00719DD0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_ReloadMissileWeapon CIntelligentPointer | none |
| 0x0074DAC0 | CCharString | CCombatActionBase CCreatureAction_RiseUp CSoundPair |
| 0x0074DF80 | CCombatActionBase CCreatureAction_RiseUp CCreatureAction_UndeadRiseUp | none |
| 0x008440C0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PickUpThingAtTable CIntelligentPointer CSoundPair | none |
| 0x00868330 | CCombatAction_GenericStrikeResponse | none |
| 0x008AE160 | CCombatActionBase CCreatureAction_InterruptableMidAttack CSoundPair CThingCreatureBase | none |
| 0x008B8260 | CCharString CDefPointer CIVCountedPointeeBase CResource CThing | CCombatActionBase CCreatureActionBase CCreatureAction_ProjectileCrouch CDefClassBase CDefString CMeleeCombatAbilityDef CSoundPair CSubDefInfo CThingBaseDef CThingCreatureBase CThingGameObject CThingPhysical |
| 0x008B8310 | CCharString CDefPointer CIVCountedPointeeBase CResource CThing | CCombatActionBase CCreatureActionBase CCreatureAction_ProjectileCrouch CDefClassBase CDefString CMeleeCombatAbilityDef CSoundPair CSubDefInfo CThingBaseDef CThingCreatureBase CThingGameObject CThingPhysical |
| 0x008B87C0 | CCombatActionBase CCreatureAction_ProjectileCrouch | none |
| 0x008B8A10 | CCombatActionBase CCreatureActionBase CCreatureAction_ProjectileCrouch | none |
| 0x008B9010 | CCreatureAction_CastWillDrainLifeSpell | none |
| 0x008BBB10 | CCreatureActionBase CCreatureAction_CastSpellBase CCreatureAction_CastWillDrainLifeSpell | none |
| 0x008BBBA0 | CCombatActionBase CCreatureAction_CastWillDrainLifeSpell CSoundPair | none |
| 0x008BD880 | CCharString | CCombatActionBase CCreatureAction_RiseUp CSoundPair |
| 0x008BEDC0 | CCreatureAction_GenericAimProjectileWeapon_Methods | none |
| 0x008C2CB0 | CCharString CCreatureAction_BriarRoseConcentrateOutof CCreatureAction_CastWillDrainLifeSpell CDefinitionManager CGameDefinitionManager | none |
| 0x008C3B10 | CCombatAction_StrikeResponseJackOfBladesIntoRush | none |
| 0x008C3BC0 | CCombatActionBase CCreatureAction_BriarRoseConcentrateOutof | none |
| 0x008C3D60 | CCombatActionBase CCreatureAction_BriarRoseConcentrateOutof CCreatureAction_CastWillDrainLifeSpell | none |
| 0x008C9DD0 | CCreatureAction_NymphGetHit_Methods | none |
| 0x008F55F0 | CCreatureAction_DragonFlight_Methods | none |
| 0x008F56A0 | CCombatActionBase CCreatureAction_DragonFlight | none |
| 0x008F5740 | CCreatureActionBase | CCombatActionBase CCreatureAction_DragonFlight |
| 0x00906AC0 | CCombatActionBase CCreatureAction_CombatIdle CSoundPair | none |
| 0x00906B00 | CCombatActionBase CCreatureAction_CombatBoast CSoundPair | none |
| 0x00909E30 | CCombatActionBase CCombatSequenceBase CCombatSequenceWhisperAttackBigCombo CCountedPointer CCreatureAction_InterruptableMidAttack CSoundPair SCountBlock | none |
| 0x0090A1F0 | CCombatActionBase CCombatSequenceBase CCombatSequenceJacksCombo CCountedPointer CCreatureAction_InterruptableMidAttack CSoundPair SCountBlock | none |
| 0x00922EE0 | CCreatureAction_PickUpThingAtTable CCreatureAction_RemoveFoodFromTable | none |
| 0x009236C0 | CCreatureActionBase CCreatureAction_PutDownTankard CCreatureAction_RemoveFoodFromTable | CAIBrain CAIStateGroupBase CAIStateGroup_ServeFood CIntelligentPointerThingObject CRightHandedSet CTCCarrying CTCTavernTable CThing CThingCreatureBase CThingObject |
| 0x00923B60 | CCreatureActionBase | none |
| 0x00923BB0 | CCreatureAction_PickUpThingAtTable CCreatureAction_RemoveFoodFromTable | none |
| 0x00947B70 | CCreatureAction_PickUpTankard CCreatureAction_PickUpThingAtTable | none |
| 0x0094B350 | CCreatureActionBase | none |
| 0x0094B6A0 | CCreatureAction_PickUpTankard CCreatureAction_PickUpThingAtTable | none |
| 0x00953DF0 | CCharString CCombatActionBase CCreatureAction_DragonBurninateInto CSoundPair CVectorC3DVector | none |
| 0x00967930 | CCreatureActionBase CCreatureAction_PickUpJug CCreatureAction_PickUpThingAtTable | CAIBrain CAIStateGroupBase CAIStateGroup_TavernServer |
| 0x009680D0 | CCreatureActionBase CCreatureAction_PickUpJug CCreatureAction_PickUpThingAtTable | none |
| 0x0096C9A0 | CCreatureActionBase CCreatureAction_PickUpFoodAtTable CCreatureAction_PickUpThingAtTable CCreatureAction_PlayAnimation CCreatureAction_StopEatingAtTable CSoundPair | CAIBrain CAIStateGroup_EatAtTable CMainGameComponent CWorld |
| 0x0096D480 | CCreatureActionBase | none |
| 0x0096D4D0 | CCreatureAction_PickUpThingAtTable CCreatureAction_StartEatingAtTable | none |

**New headers** (one class each, used by more than one row):

- engine/CCombatAction_StrikeResponseMazeDoForcePush.h
- engine/CCreatureAction_BriarRoseConcentrateOutof.h
- engine/CCreatureAction_CastWillDrainLifeSpell.h
- engine/CCreatureAction_HobbeSpellcasterAim.h
- engine/CCreatureAction_HobbeSpellcasterFire.h
- engine/CCreatureAction_PickUpJug.h
- engine/CCreatureAction_RemoveFoodFromTable.h
- engine/CCreatureAction_ShowToSheatheTrophy.h
- engine/CCreatureAction_StartEatingAtTable.h
- engine/CCreatureAction_WaspQueenDeath.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCombatActionBase.h | FABLE_RETAIL_VT_CCOMBATACTIONBASE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 55 rows |
| engine/CCombatAction_GenericStrikeResponseBase.h | FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_COPYCTOR | declares the copy constructor | 0x006F8390 0x006F8500 0x006F8830 0x006F8940 0x006F8980 |
| engine/CCombatAction_GenericStrikeResponseBase.h | FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_IMPLICIT_DTOR | leaves the destructor to the compiler, as Fable.exe has it (0x0066A4F0 is written by the compiler) | 0x00667450 0x0066A4F0 |
| engine/CCombatAction_GenericStrikeResponseBase.h | FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 13 rows |
| engine/CCombatAction_StrikeResponseMazeDoForcePush.h | FABLE_RETAIL_CCOMBATACTION_STRIKERESPONSEMAZEDOFORCEPUSH_INLINE_CTOR | the constructor with its body in the class | 0x006F5690 0x006F5C10 |
| engine/CCombatAction_StrikeResponseScorpionKing.h | FABLE_RETAIL_VT_CCOMBATACTION_STRIKERESPONSESCORPIONKING | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5790 0x006F5C10 0x006F8500 |
| engine/CCreatureAction_BanditKingGetHit.h | FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGGETHIT | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5A40 0x006F5C10 0x006F8830 |
| engine/CCreatureAction_CombatBoast.h | FABLE_RETAIL_VT_CCREATUREACTION_COMBATBOAST | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_CombatIdle.h | FABLE_RETAIL_VT_CCREATUREACTION_COMBATIDLE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_DragonBurninateInto.h | FABLE_RETAIL_CCREATUREACTION_DRAGONBURNINATEINTO_COPY_CTOR | declares the copy constructor | 0x00953DF0 |
| engine/CCreatureAction_DragonBurninateInto.h | FABLE_RETAIL_VT_CCREATUREACTION_DRAGONBURNINATEINTO | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00951430 0x00953DF0 |
| engine/CCreatureAction_GenericAimProjectileWeapon.h | FABLE_RETAIL_VT_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5A70 0x006F5C10 0x006F8890 0x008BEDC0 |
| engine/CCreatureAction_GenericFireProjectileWeapon.h | FABLE_RETAIL_VT_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5AC0 0x006F5C10 0x006F88E0 |
| engine/CCreatureAction_GenericStrafeLeft.h | FABLE_RETAIL_VT_CCREATUREACTION_GENERICSTRAFELEFT | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_GenericStrafeRight.h | FABLE_RETAIL_VT_CCREATUREACTION_GENERICSTRAFERIGHT | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_HobbeSpellcasterAim.h | FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERAIM_COPY_CTOR | declares the copy constructor | 0x006F8890 |
| engine/CCreatureAction_HobbeSpellcasterAim.h | FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERAIM_INLINE_CTOR | the constructor with its body in the class | 0x006F5A70 0x006F5C10 |
| engine/CCreatureAction_HobbeSpellcasterFire.h | FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERFIRE_INLINE_CTOR | the constructor with its body in the class | 0x006F5AC0 0x006F5C10 |
| engine/CCreatureAction_InterruptableFarAttack.h | FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLEFARATTACK | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_InterruptableMidAttack.h | FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLEMIDATTACK | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 0x00909E30 0x0090A1F0 |
| engine/CCreatureAction_InterruptableNearAttack.h | FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLENEARATTACK | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_LeapBack.h | FABLE_RETAIL_VT_CCREATUREACTION_LEAPBACK | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_NymphGetHit.h | FABLE_RETAIL_CCREATUREACTION_NYMPHGETHIT_COPY_CTOR | declares the copy constructor | 0x006F8940 |
| engine/CCreatureAction_NymphGetHit.h | FABLE_RETAIL_VT_CCREATUREACTION_NYMPHGETHIT | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5B00 0x006F5C10 0x006F8940 0x008C9DD0 |
| engine/CCreatureAction_NymphGetHitDie.h | FABLE_RETAIL_VT_CCREATUREACTION_NYMPHGETHITDIE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5B20 0x006F5C10 0x006F8980 |
| engine/CCreatureAction_PickUpJug.h | FABLE_RETAIL_CCREATUREACTION_PICKUPJUG_INLINE_CTOR | the constructor with its body in the class | 0x00967930 |
| engine/CCreatureAction_ProjectileCrouch.h | FABLE_RETAIL_CCREATUREACTION_PROJECTILECROUCH_VIRTUALS | every virtual function of the class and the two other constructors | 0x008B6520 0x008B8A10 |
| engine/CCreatureAction_ReloadMissileWeapon.h | FABLE_RETAIL_CCREATUREACTION_RELOADMISSILEWEAPON_COPY_CTOR | declares the copy constructor | 0x00719DD0 |
| engine/CCreatureAction_ReloadMissileWeapon.h | FABLE_RETAIL_VT_CCREATUREACTION_RELOADMISSILEWEAPON | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00718710 0x00719DD0 |
| engine/CCreatureAction_RiseUp.h | FABLE_RETAIL_VT_CCREATUREACTION_RISEUP | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x0074ACE0 0x0074DCB0 0x0074DCC0 0x0074DCD0 0x0074DCF0 0x0074DF80 |
| engine/CCreatureAction_ScorpionKingDeath.h | FABLE_RETAIL_VT_CCREATUREACTION_SCORPIONKINGDEATH | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_ScreamerAdvance.h | FABLE_RETAIL_VT_CCREATUREACTION_SCREAMERADVANCE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_ScreamerBackOff.h | FABLE_RETAIL_VT_CCREATUREACTION_SCREAMERBACKOFF | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_ScreamerDrainAttack.h | FABLE_RETAIL_VT_CCREATUREACTION_SCREAMERDRAINATTACK | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5530 0x006F5550 0x006F5560 0x006F5570 0x006F5C10 0x006F8210 0x008B9010 |
| engine/CCreatureAction_ScreamerDrainOutOf.h | FABLE_RETAIL_VT_CCREATUREACTION_SCREAMERDRAINOUTOF | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 0x008B9010 |
| engine/CCreatureAction_ScreamerIdle.h | FABLE_RETAIL_VT_CCREATUREACTION_SCREAMERIDLE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_ShowToSheatheTrophy.h | FABLE_RETAIL_CCREATUREACTION_SHOWTOSHEATHETROPHY_INLINE_CTOR | the constructor with its body in the class | 0x006DD8F0 |
| engine/CCreatureAction_ShowTrophy.h | FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_COPY_CTOR | declares the copy constructor | 0x006DFCB0 |
| engine/CCreatureAction_ShowTrophy.h | FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006DD8F0 0x006DFCB0 |
| engine/CCreatureAction_StartEatingAtTable.h | FABLE_RETAIL_CCREATUREACTION_STARTEATINGATTABLE_INLINE_CTOR | the constructor with its body in the class | 0x0096C9A0 |
| engine/CCreatureAction_SummonerDie.h | FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERDIE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_SummonerFlameSlice.h | FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_CTOR_DECLARED | declares the constructor, which 0x006F5B50 defines | 0x006F5B50 |
| engine/CCreatureAction_SummonerFlameSlice.h | FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERFLAMESLICE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5B50 0x006F5C10 |
| engine/CCreatureAction_SummonerStrike.h | FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERSTRIKE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x006F5C10 |
| engine/CCreatureAction_Tankard.h | FABLE_RETAIL_CCREATUREACTION_ADDFOODTOTABLE | the class CCreatureAction_AddFoodToTable with its constructor; declarations only | 0x009236C0 |
| engine/CCreatureAction_Tankard.h | FABLE_RETAIL_CCREATUREACTION_PICKUPTHINGATTABLE_COPY_CTOR | declares the copy constructor | 0x00923BB0 0x0094B6A0 0x009680D0 0x0096D4D0 |
| engine/CCreatureAction_UndeadRiseUp.h | FABLE_RETAIL_VT_CCREATUREACTION_UNDEADRISEUP | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x0074ACE0 0x0074DCB0 0x0074DCC0 0x0074DCD0 0x0074DCF0 0x0074DF80 |
| engine/CCreatureAction_WaspQueenDeath.h | FABLE_RETAIL_CCREATUREACTION_WASPQUEENDEATH_COPY_CTOR | declares the copy constructor | 0x006F8560 |
| engine/CCreatureAction_WaspQueenDeath.h | FABLE_RETAIL_CCREATUREACTION_WASPQUEENDEATH_INLINE_CTOR | the constructor with its body in the class | 0x006F5C10 |

**Right name against the old home name.** The rows call the constructor of CCreatureActionBase 0x00693B30 by its PDB name `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z`, as at HEAD. The home still has an old name; C_SIG_3 gives it this one.

**0x008440C0 changes together with its callers.** The constructor of CCreatureAction_PickUpThingAtTable gets its PDB name, with references, the animation name and the creature mode in place of two numbers. Fable.exe calls it six times; the four calls in landed rows (0x00922EE0, 0x00947B70, 0x00967930 and 0x0096C9A0) all use the new name now, and the other two (0x00966867, 0x0096C7D7) are in functions that are not landed. In 0x0096C9A0 the table 0x01296C9C belongs to CCreatureAction_StartEatingAtTable (its RTTI name); the row had a made-up class name for it, and a wrong base class for CCreatureAction_StopEatingAtTable (0x0096C820 calls the constructor of CCreatureAction_PutDownThingAtTable). The modes 39 and 40 are MODE_DRINKING_FROM_TANKARD and MODE_EATING_AT_TABLE in engine/NCreatureMode.h.

**Twenty rows outside the plan of the kit join it.** They are thin rows: comments and the `#include` of one file, no code. 17 include 0x006F5C10 (the factory), and one each includes 0x0074ACE0 (0x0074DE10), 0x008BEB40 (0x008BE170) and 0x00967930 (0x00968040), four parents in all, and all four are rows of the kit. The parent's object has the longer tables now, so the object of the thin row has them too. Their files do not change and their own function is proven equal to Fable.exe (LEAFEQ.tsv). The rows: 0x006F7E20 0x006F7E60 0x006F7E80 0x006F7EA0 0x006F7EE0 0x006F7F20 0x006F7F50 0x006F7F70 0x006F7FF0 0x006F8050 0x006F8070 0x006F8090 0x006F80B0 0x006F80D0 0x006F8140 0x006F81D0 0x006F81F0 0x0074DE10 0x008BE170 0x00968040. No switch reaches a row outside the kit: of the rows that include one of the 42 changed headers, 95 have a different text after the preprocessor, and each of them is a row of the kit or one of these twenty. One of the twenty, 0x008BE170, is not among the 95: it joined earlier in the build, because the kit changes the file that it includes.

**0x009236C0 joins because it calls two renamed constructors.** CAIStateGroup_ServeFood::Update called 0x00922EE0 (CCreatureAction_RemoveFoodFromTable) and 0x00922F50 by old names of local classes. 0x00922F50 stores the table 0x012901B4, whose RTTI name is CCreatureAction_AddFoodToTable, and FableWin.pdb has that constructor; the row called it by the name of another class. The two classes come from the shared headers now, CCreatureAction_AddFoodToTable behind a switch in engine/CCreatureAction_Tankard.h, declarations only. The row writes no class table of its own.

**One catalog name.** 0x0066A4F0 has the stand-in name `_global::Dtor_SharedBaseOf7_0066a4f0` in the catalog; ORACLE_EDITS.tsv gives it the name of the destructor above. The build's own tracker check does not read that file, so it reports one difference for this row (catalog stand-in in place of a PDB name).

**Tests.** Two tests change. 0x00718710 and 0x008BEB40 link the row's class table against stand-ins for its functions; the table has one more function now, so each test gets one more stand-in. They check the same as before.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x006DD8F0, 0x006DF8C0, 0x006DFCB0, 0x006F5530, 0x006F5690, 0x006F5720, 0x006F5790, 0x006F5A40, 0x006F5A70, 0x006F5AC0, 0x006F5B00, 0x006F5B20, 0x006F5B50, 0x006F5C10, 0x006F8210, 0x006F8390, 0x006F8500, 0x006F8560, 0x006F8830, 0x006F8890, 0x006F88E0, 0x006F8940, 0x006F8980, 0x00718710, 0x00719DD0, 0x0074ACE0, 0x0074DAC0, 0x0074DF80, 0x008440C0, 0x008AE160, 0x008B8260, 0x008B8310, 0x008B8A10, 0x008B9010, 0x008BBB10, 0x008BD0B0, 0x008BD880, 0x008BEB40, 0x008C2CB0, 0x008C3D60, 0x008F4CB0, 0x008F4D00, 0x008F4D60, 0x008F5740, 0x00906AC0, 0x00906B00, 0x00909E30, 0x0090A1F0, 0x00922EE0, 0x00923BB0, 0x00947B70, 0x0094B6A0, 0x00951430, 0x009537B0, 0x00953A40, 0x00953DF0, 0x00967930, 0x009680D0, 0x0096C9A0, 0x0096D4D0; wrong as at HEAD in 0x006DF7C0, 0x009236C0.
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x006DF7C0: `??_GCBaseIntelligentPointer@@UAEPAXI@Z` (home 0x00A01C50, 30 bytes)
  - 0x006DF7C0: `??0CCreatureAction_ShowTrophy@@QAE@ABV0@@Z` (home 0x006DFB90, 132 bytes)
  - 0x009236C0: `??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z` (home 0x0065D7BA, 30 bytes)
  - 0x009236C0: `??_GCIntelligentPointerThingObject@@UAEPAXI@Z` (home 0x0065D7BA, 30 bytes)

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00693B30, 0x00857E40, 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0062F3B0: 12 rows; 0x006924B0: 30 rows; 0x00693B30: 14 rows; 0x006F0810: 0x00762440, 0x00762AB0, 0x00762E10, 0x009533E0, 0x00953BC0, 0x00B12EF0, 0x00B21630, 0x00BD8B30; 0x006F83C0: 0x008C3C10; 0x00857520: 0x008C3EE0, 0x008F2AE0; 0x00857E40: 12 rows; 0x00857F30: 12 rows; 0x01237F1C: 40 rows; 0x01238C6C: 44 rows; 0x0125A858: 10 rows.
- 0x0092A8A0 and 0x0092B3E0 call 0x00718710 by the name of another class, `??0CCreatureAction_AimMissileWeapon@@QAE@PAVCThingCreatureBase@@@Z`. Both rows belong to C_ACTION_5, which replaces it. The home keeps its name `??0CCreatureAction_ReloadMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z`.
- 0x012781FC (CCreatureAction_SitDown, rows 0x008AB9D0 and 0x008AE2A0) stays short. On the shared header the two rows are byte-equal and their table is right, but the copy of the deleting destructor has 43 bytes and the home 0x008AC330 has 95. The compiler does not expand the destructor of a member in our copy. The kit leaves the two rows as they are at HEAD, because a new copy that differs is not allowed.
- 0x012906F4 (CCreatureAction_Kraken…, rows 0x00924C70, 0x009253C0 and 0x00925CB0) and the summoner actions: the PDBs have these classes in an anonymous namespace. They need one shared file per family and follow in a kit of their own.
- The other tables of the group ACTION follow in C_ACTION_2 to C_ACTION_10 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 113.
- Behaviour tests (`logs/kit_tests.log`): 113 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 113 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_1: 1073 references, 0 BAD, 0 BAD VALUE, 41 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_1: 113 rows read, 46 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 113 row objects, 0 clashes; 64 new self names, 287 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: NONAME lines 0. The reader knows only the names of the present head and so lists 10 lines (the deleting destructors of 0x006F7EC0, 0x006F7F00, 0x006F80F0, 0x006F8160 and 0x006F8180, each in two objects); the one difference in all of them is the call of `~CCombatAction_GenericStrikeResponseBase`, the name that this kit gives to 0x0066A4F0. Read with the names of the kit: 239 copies equal, 10 different as at HEAD, 0 new ones, used or not.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_1 renamed homes 57 call sites 34 groups to look at 2; both are calls of functions that are not landed (the calls at 0x00966867, 0x0096C7D7 and 0x008B8FF4 lie behind the end of the nearest landed rows 0x009663A0, 0x0096C780 and 0x008B8F30).
- Local classes (`local_models.py`): 93 sources, 0 new models, OK.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line). Full gate: passed on 9b0f995885, 11:50 UTC (`logs/land_check.log`), stage sha 76f7b29812.

## Landing

- Queue subject: land: 46 creature-action class tables have their whole list of functions
- Body: The constructors, copy functions and the factory of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 41 functions of the tables get their real names. No function changes.
