# C_ACTION_3: 39 class tables of the creature actions get their whole list of functions, fifth part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

118 rows. 48 functions take another name; the others keep theirs and only call by better names. Shared headers: 30 edited, 5 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_3.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0062DB90 | `void * CCreatureAction_PlayerInteractionGreet_CompositeScalarDeletingDestructor(void *,...` | `void * CCreatureAction_PlayerInteractionGreet::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0062DC70 | `void * CCreatureAction_PlayerInteractionInsult_CompositeScalarDeletingDestructor(void *...` | `void * CCreatureAction_PlayerInteractionInsult::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0062DD50 | `void * CCreatureAction_PlayerInteractionThreaten_CompositeScalarDeletingDestructor(void...` | `void * CCreatureAction_PlayerInteractionThreaten::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0062DE30 | `void * CCreatureAction_PlayerInteractionBribe_CompositeScalarDeletingDestructor(void *,...` | `void * CCreatureAction_PlayerInteractionBribe::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0062DF10 | `void * CCreatureAction_PlayerInteractionFlirt_CompositeScalarDeletingDestructor(void *,...` | `void * CCreatureAction_PlayerInteractionFlirt::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0062DFF0 | `void * CCreatureAction_TavernGameMasterInteraction_CompositeScalarDeletingDestructor(vo...` | `void * CCreatureAction_TavernGameMasterInteraction::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007EB2D0 | `CCreatureAction_AddRealObjectToInventory::CCreatureAction_AddRealObjectToInventory(CThi...` | `CCreatureAction_AddRealObjectToInventory::CCreatureAction_AddRealObjectToInventory(CThingCreatureBase &, CThingObject &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007EB360 | `void * CCreatureAction_AddRealObjectToInventory_CompositeScalarDeletingDestructor(void ...` | `void * CCreatureAction_AddRealObjectToInventory::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007EB540 | `void * CCreatureAction_PlayerInteractionViewQuests_CompositeScalarDeletingDestructor(vo...` | `void * CCreatureAction_PlayerInteractionViewQuests::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007EE0A0 | `void * CCreatureAction_UseSwitch_CompositeScalarDeletingDestructor(void *, int, unsigne...` | `void * CCreatureAction_UseSwitch::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007EE870 | `void * CCreatureAction_OpenChest_CompositeScalarDeletingDestructor(void *, int, unsigne...` | `void * CCreatureAction_OpenChest::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00843840 | `CCreatureAction_FillBucket::CCreatureAction_FillBucket(CThingCreatureBase *)` | `CCreatureAction_FillBucket::CCreatureAction_FillBucket(CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008438C0 | `CCreatureAction_ShowLove::CCreatureAction_ShowLove(CThingCreatureBase *)` | `CCreatureAction_ShowLove::CCreatureAction_ShowLove(CThingAICreature &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B240 | `void * CCreatureAction_BlowHorn_CompositeScalarDeletingDestructor(void *, int, unsigned...` | `void * CCreatureAction_BlowHorn::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B360 | `void * CCreatureAction_ShopkeeperPutAway_CompositeScalarDeletingDestructor(void *, int,...` | `void * CCreatureAction_ShopkeeperPutAway::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B3B0 | `void * CCreatureAction_PickUpGenericBox_CompositeScalarDeletingDestructor(void *, int, ...` | `void * CCreatureAction_PickUpGenericBox::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B430 | `void * CCreatureAction_FillBucket_CompositeScalarDeletingDestructor(void *, int, unsign...` | `void * CCreatureAction_FillBucket::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B460 | `void * CCreatureAction_ShowLove_CompositeScalarDeletingDestructor(void *, int, unsigned...` | `void * CCreatureAction_ShowLove::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B4D0 | `void * CCreatureAction_Hammer_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CCreatureAction_Hammer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B570 | `void * CCreatureAction_PickUpJugToFill_CompositeScalarDeletingDestructor(void *, int, u...` | `void * CCreatureAction_PickUpJugToFill::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B5A0 | `void * CCreatureAction_PutDownJugFromFilling_CompositeScalarDeletingDestructor(void *, ...` | `void * CCreatureAction_PutDownJugFromFilling::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00855D50 | `unsigned char CCreatureAction_BlockRespond_Methods::IsToFaceTargetAtStart(void)` | `bool CCreatureAction_BlockRespond::IsToFaceTargetAtStart(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00855D90 | `void * CCreatureAction_BlockRespond_scalar_deleting_destructor(CCreatureAction_BlockRes...` | `void * CCreatureAction_BlockRespond::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00860100 | `void * CCreatureAction_GetOutOfBed_CompositeScalarDeletingDestructor(void *, int, unsig...` | `void * CCreatureAction_GetOutOfBed::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008B8720 | `void * CCreatureAction_PlayCombatAnimationWithLooking_scalar_deleting_destructor(CCreat...` | `void * CCreatureAction_PlayCombatAnimationWithLooking::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008B88A0 | `CCombatActionBase * CCreatureAction_PlayCombatAnimationWithLooking::Clone(void)` | `CCreatureActionBase * CCreatureAction_PlayCombatAnimationWithLooking::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008B91E0 | `void * CCreatureAction_ScreamerDie_CompositeScalarDeletingDestructor(void *, int, unsig...` | `void * CCreatureAction_ScreamerDie::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BDFE0 | `void * CCreatureAction_CastWillReclaimUndeadFollower_CompositeScalarDeletingDestructor(...` | `void * CCreatureAction_CastWillReclaimUndeadFollower::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C39A0 | `CCreatureAction_BriarRoseShotFarOutof::CCreatureAction_BriarRoseShotFarOutof(CThingCrea...` | `CCreatureAction_BriarRoseShotFarOutof::CCreatureAction_BriarRoseShotFarOutof(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3B90 | `void * CCreatureAction_BriarRoseShotFarOutof_CompositeScalarDeletingDestructor(void *, ...` | `void * CCreatureAction_BriarRoseShotFarOutof::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C5CB0 | `void * CCreatureAction_ScorpionChargeStrike_scalar_deleting_destructor(CCreatureAction_...` | `void * CCreatureAction_ScorpionChargeStrike::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C7390 | `CCreatureAction_TrollThrowProjectile::CCreatureAction_TrollThrowProjectile(CThingCreatu...` | `CCreatureAction_TrollThrowProjectile::CCreatureAction_TrollThrowProjectile(CThingCreatureBase &, CThingCreatureBase &, C3DVector const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C7D00 | `void * CCreatureAction_TrollThrowProjectile_CompositeScalarDeletingDestructor(void *, i...` | `void * CCreatureAction_TrollThrowProjectile::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C93E0 | `void * CCreatureAction_BanditKingThrowWeapons_CompositeScalarDeletingDestructor(void *,...` | `void * CCreatureAction_BanditKingThrowWeapons::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CECC0 | `void * CCreatureAction_CastTimeSpell_scalar_deleting_destructor(CCreatureAction_CastTim...` | `void * CCreatureAction_CastTimeSpell::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CEE70 | `CBase_0062f3b0 * CCreatureAction_CastTimeSpell::Clone(void)` | `CCreatureActionBase * CCreatureAction_CastTimeSpell::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E8BB0 | `CCreatureAction_BriarRoseConcentrateInto::CCreatureAction_BriarRoseConcentrateInto(CThi...` | `CCreatureAction_BriarRoseConcentrateInto::CCreatureAction_BriarRoseConcentrateInto(CThingCreatureBase &, CThingCreatureBase &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E8CD0 | `void * CCreatureAction_BriarRoseConcentrateInto_CompositeScalarDeletingDestructor(void ...` | `void * CCreatureAction_BriarRoseConcentrateInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00933FA0 | `void * CCreatureAction_KickCreature_CompositeScalarDeletingDestructor(void *, int, unsi...` | `void * CCreatureAction_KickCreature::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00940680 | `void * CCreatureAction_PickCrop_CompositeScalarDeletingDestructor(void *, int, unsigned...` | `void * CCreatureAction_PickCrop::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009539E0 | `void * CCreatureAction_DragonFireBlastBase_scalar_deleting_destructor(CCreatureAction_D...` | `void * CCreatureAction_DragonFireBlastBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00953A20 | `void * CCreatureAction_DragonFireBlastLeft_scalar_deleting_destructor(CCreatureAction_D...` | `void * CCreatureAction_DragonFireBlastLeft::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00953D30 | `CCreatureAction_DragonFireBlastBase * CCreatureAction_DragonFireBlastLeft::Clone(void)` | `CCreatureActionBase * CCreatureAction_DragonFireBlastLeft::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00971820 | `void * CCreatureAction_DuckAndCover_scalar_deleting_destructor(CCreatureAction_DuckAndC...` | `void * CCreatureAction_DuckAndCover::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00977440 | `void * SPairCMember_0062e900CountedPointer_00977440::`scalar deleting dtor'(unsigned int)` | `void * CCreatureAction_JackScream::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0097C920 | `CCreatureAction_ScorpionPrepareTailPlunge::CCreatureAction_ScorpionPrepareTailPlunge(CT...` | `CCreatureAction_ScorpionPrepareTailPlunge::CCreatureAction_ScorpionPrepareTailPlunge(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0097CA00 | `void * CCreatureAction_ScorpionPrepareTailPlunge_scalar_deleting_destructor(CCreatureAc...` | `void * CCreatureAction_ScorpionPrepareTailPlunge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009821E0 | `void * CCreatureAction_MagicBlast_CompositeScalarDeletingDestructor(void *, int, unsign...` | `void * CCreatureAction_MagicBlast::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0062F3B0 | `CCombatActionBase::CCombatActionBase(CCombatActionBase const &)` | 0x008B9240, 0x008BE820, 0x008C3D10, 0x008CEE70 |
| 0x006924B0 | `CAnimationEntry const & CCreatureActionBase::GetRandomAnimFromName(CThingCreatureBase const &, CCharString const &)` | 21 rows |
| 0x00693B30 | `CCreatureActionBase::CCreatureActionBase(CThingCreatureBase &, float, float, CAnimationEntry const &, CSoundPair cons...` | 0x007EB2D0, 0x007EE7E0, 0x008430B0, 0x00843840, 0x008438C0, 0x00860060, 0x008C7FD0 |
| 0x0073AC50 | `void CTCCreatureModeManager::CModeBase::FrameUpdate(void)` | 0x008E8940 |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 0x008C39A0, 0x008C4F50, 0x008C7390, 0x008C7400, 0x00953630, 0x0097C920 |
| 0x009536D0 | `CCreatureAction_DragonFireBlastBase::~CCreatureAction_DragonFireBlastBase(void)` | 0x009539E0, 0x00953A20 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 19 rows |
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x008C7FD0, 0x008C9790, 0x008E8BB0, 0x008E8D60, 0x00934000 |
| 0x0123E7E0 | `const CIntelligentPointer<CThingAICreature>::`vftable'` | 0x00843840, 0x008438C0, 0x0084C5F0, 0x0084C750 |
| 0x0125A858 | `const CIntelligentPointer<CThingObject>::`vftable'` | 0x007EB2D0, 0x007EB420, 0x009406E0 |
| 0x0125AAEC | `const CIntelligentPointer<CThingCreatureBase const>::`vftable'` | 0x009826D0 |
| 0x0127B4D8 | `const CIntelligentPointer<CThingGameObject>::`vftable'` | 0x008BE820 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 118 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 39 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x012592D4 | CCreatureAction_PlayerInteractionGreet | 70 | 1 | 1 | 70 | 0x0062DAD0 0x0062DB90 0x0062EF60 |
| 0x01259404 | CCreatureAction_PlayerInteractionInsult | 70 | 1 | 1 | 70 | 0x0062DBC0 0x0062DC70 0x0062EFE0 |
| 0x01259534 | CCreatureAction_PlayerInteractionThreaten | 70 | 1 | 1 | 70 | 0x0062DCA0 0x0062DD50 0x0062F060 |
| 0x01259664 | CCreatureAction_PlayerInteractionBribe | 70 | 1 | 1 | 70 | 0x0062DD80 0x0062DE30 0x0062F0E0 |
| 0x01259794 | CCreatureAction_PlayerInteractionFlirt | 70 | 1 | 1 | 70 | 0x0062DE60 0x0062DF10 0x0062F160 |
| 0x012598C4 | CCreatureAction_TavernGameMasterInteraction | 70 | 1 | 1 | 70 | 0x0062DF40 0x0062DFF0 0x0062F1E0 |
| 0x01270D5C | CCreatureAction_AddRealObjectToInventory | 70 | 1 | 1 | 70 | 0x007EB2D0 0x007EB360 0x007EB420 |
| 0x01270E7C | CCreatureAction_PlayerInteractionViewQuests | 70 | 1 | 1 | 70 | 0x007EB490 0x007EB540 0x007EB600 |
| 0x01271604 | CCreatureAction_UseSwitch | 70 | 1 | 1 | 70 | 0x007EE010 0x007EE0A0 0x007EE160 |
| 0x0127173C | CCreatureAction_OpenChest | 70 | 1 | 1 | 70 | 0x007EE7E0 0x007EE870 0x007EEA80 |
| 0x0127428C | CCreatureAction_BlowHorn | 70 | 1 | 1 | 70 | 0x00842EC0 0x0084B240 0x0084C2C0 |
| 0x012743DC | CCreatureAction_PerformExpression | 70 | 1 | 0 | 70 | 0x008430B0 0x0084BD40 |
| 0x01274AAC | CCreatureAction_ShopkeeperPutAway | 70 | 1 | 1 | 70 | 0x00843670 0x0084B360 0x0084C240 |
| 0x01274BD4 | CCreatureAction_PickUpGenericBox | 70 | 1 | 1 | 70 | 0x00843700 0x0084B3B0 0x0084C670 |
| 0x01274E2C | CCreatureAction_FillBucket | 70 | 1 | 1 | 70 | 0x00843840 0x0084B430 0x0084C5F0 |
| 0x01274F4C | CCreatureAction_ShowLove | 70 | 1 | 1 | 70 | 0x008438C0 0x0084B460 0x0084C750 |
| 0x0127519C | CCreatureAction_Hammer | 70 | 1 | 1 | 70 | 0x0084B4D0 0x0084C880 |
| 0x01275504 | CCreatureAction_PickUpJugToFill | 70 | 1 | 1 | 70 | 0x00844140 0x0084B570 0x0084CAC0 |
| 0x01275634 | CCreatureAction_PutDownJugFromFilling | 70 | 1 | 1 | 70 | 0x008441D0 0x0084B5A0 0x0084CB40 |
| 0x01276084 | CCreatureAction_BlockRespond | 81 | 1 | 0, 1 | 81 | 0x00855B50 0x00855B90 0x00855D90 0x00855E80 |
| 0x01276B0C | CCreatureAction_GetOutOfBed | 70 | 1 | 1 | 70 | 0x00860060 0x00860100 0x00860240 |
| 0x0127A604 | CCreatureAction_PlayCombatAnimation | 81 | 1 | 1 | 81 | 0x008B88A0 |
| 0x0127A74C | CCreatureAction_PlayCombatAnimationWithLooking | 81 | 1 | 0, 1 | 81 | 0x008B80E0 0x008B8720 0x008B88A0 |
| 0x0127B374 | CCreatureAction_ScreamerDie | 81 | 1 | 1 | 81 | 0x008B9110 0x008B91E0 0x008B9240 |
| 0x0127D5BC | CCreatureAction_CastWillReclaimUndeadFollower | 81 | 1 | 1 | 81 | 0x008BC5E0 0x008BDFE0 0x008BE820 |
| 0x012807A4 | CCreatureAction_BriarRoseShotFarOutof | 81 | 1 | 1 | 81 | 0x008C39A0 0x008C3B90 0x008C3D10 |
| 0x01281184 | CCreatureAction_ScorpionChargeStrike | 83 | 1 | 0, 1 | 83 | 0x008C4F50 0x008C5CB0 0x008C5E40 |
| 0x01281694 | CCreatureAction_TrollThrowProjectile | 82 | 1 | 1 | 82 | 0x008C7390 0x008C7400 0x008C7D00 0x008C7D80 |
| 0x0128193C | CCreatureAction_BanditKingThrowWeapons | 71 | 1 | 1 | 71 | 0x008C7FD0 0x008C93E0 0x008C9790 |
| 0x01283E4C | CCreatureAction_CastTimeSpell | 81 | 1 | 1 | 81 | 0x008CDEF0 0x008CDF40 0x008CECC0 0x008CEE70 |
| 0x01287904 | CCreatureAction_BriarRoseConcentrateInto | 81 | 1 | 1 | 81 | 0x008E8BB0 0x008E8CD0 0x008E8D60 |
| 0x0129215C | CCreatureAction_KickCreature | 70 | 1 | 1 | 70 | 0x00933F10 0x00933FA0 0x00934000 |
| 0x012925F4 | CCreatureAction_PickCrop | 70 | 1 | 1 | 70 | 0x009405F0 0x00940680 0x009406E0 |
| 0x01293F9C | CCreatureAction_DragonFireBlastBase | 81 | 1 | 1 | 81 | 0x00953630 0x009539E0 0x00953D60 |
| 0x0129422C | CCreatureAction_DragonFireBlastLeft | 81 | 1 | 0, 1 | 81 | 0x00953780 0x00953A20 0x00953D30 |
| 0x012974A4 | CCreatureAction_DuckAndCover | 81 | 1 | 1 | 81 | 0x009717A0 0x00971820 0x00971870 |
| 0x01297CB4 | CCreatureAction_JackScream | 81 | 1 | 1 | 81 | 0x00977100 0x00977440 0x009775F0 |
| 0x01298CD4 | CCreatureAction_ScorpionPrepareTailPlunge | 81 | 1 | 1 | 81 | 0x0097C920 0x0097CA00 0x0097CAB0 |
| 0x0129935C | CCreatureAction_MagicBlast | 70 | 1 | 1 | 70 | 0x00982150 0x009821E0 0x009826D0 |

**Renamed homes.** 48 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0062DB90 | `?CCreatureAction_PlayerInteractionGreet_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PlayerInteractionGreet@@UAEPAXI@Z` |
| 0x0062DC70 | `?CCreatureAction_PlayerInteractionInsult_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PlayerInteractionInsult@@UAEPAXI@Z` |
| 0x0062DD50 | `?CCreatureAction_PlayerInteractionThreaten_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PlayerInteractionThreaten@@UAEPAXI@Z` |
| 0x0062DE30 | `?CCreatureAction_PlayerInteractionBribe_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PlayerInteractionBribe@@UAEPAXI@Z` |
| 0x0062DF10 | `?CCreatureAction_PlayerInteractionFlirt_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PlayerInteractionFlirt@@UAEPAXI@Z` |
| 0x0062DFF0 | `?CCreatureAction_TavernGameMasterInteraction_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_TavernGameMasterInteraction@@UAEPAXI@Z` |
| 0x007EB2D0 | `??0CCreatureAction_AddRealObjectToInventory@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_AddRealObjectToInventory@@QAE@AAVCThingCreatureBase@@AAVCThingObject@@@Z` |
| 0x007EB360 | `?CCreatureAction_AddRealObjectToInventory_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_AddRealObjectToInventory@@UAEPAXI@Z` |
| 0x007EB540 | `?CCreatureAction_PlayerInteractionViewQuests_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PlayerInteractionViewQuests@@UAEPAXI@Z` |
| 0x007EE0A0 | `?CCreatureAction_UseSwitch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_UseSwitch@@UAEPAXI@Z` |
| 0x007EE870 | `?CCreatureAction_OpenChest_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_OpenChest@@UAEPAXI@Z` |
| 0x00843840 | `??0CCreatureAction_FillBucket@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_FillBucket@@QAE@AAVCThingAICreature@@@Z` |
| 0x008438C0 | `??0CCreatureAction_ShowLove@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_ShowLove@@QAE@AAVCThingAICreature@@@Z` |
| 0x0084B240 | `?CCreatureAction_BlowHorn_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BlowHorn@@UAEPAXI@Z` |
| 0x0084B360 | `?CCreatureAction_ShopkeeperPutAway_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_ShopkeeperPutAway@@UAEPAXI@Z` |
| 0x0084B3B0 | `?CCreatureAction_PickUpGenericBox_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickUpGenericBox@@UAEPAXI@Z` |
| 0x0084B430 | `?CCreatureAction_FillBucket_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_FillBucket@@UAEPAXI@Z` |
| 0x0084B460 | `?CCreatureAction_ShowLove_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_ShowLove@@UAEPAXI@Z` |
| 0x0084B4D0 | `?CCreatureAction_Hammer_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_Hammer@@UAEPAXI@Z` |
| 0x0084B570 | `?CCreatureAction_PickUpJugToFill_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickUpJugToFill@@UAEPAXI@Z` |
| 0x0084B5A0 | `?CCreatureAction_PutDownJugFromFilling_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PutDownJugFromFilling@@UAEPAXI@Z` |
| 0x00855D50 | `?IsToFaceTargetAtStart@CCreatureAction_BlockRespond_Methods@@QAEEXZ` | `?IsToFaceTargetAtStart@CCreatureAction_BlockRespond@@UBE_NXZ` |
| 0x00855D90 | `?CCreatureAction_BlockRespond_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BlockRespond@@HI@Z` | `??_GCCreatureAction_BlockRespond@@UAEPAXI@Z` |
| 0x00860100 | `?CCreatureAction_GetOutOfBed_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_GetOutOfBed@@UAEPAXI@Z` |
| 0x008B8720 | `?CCreatureAction_PlayCombatAnimationWithLooking_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_PlayCombatAnimationWithLooking@@HI@Z` | `??_GCCreatureAction_PlayCombatAnimationWithLooking@@UAEPAXI@Z` |
| 0x008B88A0 | `?Clone@CCreatureAction_PlayCombatAnimationWithLooking@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_PlayCombatAnimationWithLooking@@UBEPAVCCreatureActionBase@@XZ` |
| 0x008B91E0 | `?CCreatureAction_ScreamerDie_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_ScreamerDie@@UAEPAXI@Z` |
| 0x008BDFE0 | `?CCreatureAction_CastWillReclaimUndeadFollower_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_CastWillReclaimUndeadFollower@@UAEPAXI@Z` |
| 0x008C39A0 | `??0CCreatureAction_BriarRoseShotFarOutof@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BriarRoseShotFarOutof@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008C3B90 | `?CCreatureAction_BriarRoseShotFarOutof_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BriarRoseShotFarOutof@@UAEPAXI@Z` |
| 0x008C5CB0 | `?CCreatureAction_ScorpionChargeStrike_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionChargeStrike@@HI@Z` | `??_GCCreatureAction_ScorpionChargeStrike@@UAEPAXI@Z` |
| 0x008C7390 | `??0CCreatureAction_TrollThrowProjectile@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVC3DVector@@@Z` | `??0CCreatureAction_TrollThrowProjectile@@QAE@AAVCThingCreatureBase@@0ABVC3DVector@@@Z` |
| 0x008C7D00 | `?CCreatureAction_TrollThrowProjectile_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_TrollThrowProjectile@@UAEPAXI@Z` |
| 0x008C93E0 | `?CCreatureAction_BanditKingThrowWeapons_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BanditKingThrowWeapons@@UAEPAXI@Z` |
| 0x008CECC0 | `?CCreatureAction_CastTimeSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastTimeSpell@@HI@Z` | `??_GCCreatureAction_CastTimeSpell@@UAEPAXI@Z` |
| 0x008CEE70 | `?Clone@CCreatureAction_CastTimeSpell@@QAEPAUCBase_0062f3b0@@XZ` | `?Clone@CCreatureAction_CastTimeSpell@@UBEPAVCCreatureActionBase@@XZ` |
| 0x008E8BB0 | `??0CCreatureAction_BriarRoseConcentrateInto@@QAE@PAVCThingCreatureBase@@PAVCBaseObject@@_N@Z` | `??0CCreatureAction_BriarRoseConcentrateInto@@QAE@AAVCThingCreatureBase@@0_N@Z` |
| 0x008E8CD0 | `?CCreatureAction_BriarRoseConcentrateInto_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BriarRoseConcentrateInto@@UAEPAXI@Z` |
| 0x00933FA0 | `?CCreatureAction_KickCreature_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_KickCreature@@UAEPAXI@Z` |
| 0x00940680 | `?CCreatureAction_PickCrop_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickCrop@@UAEPAXI@Z` |
| 0x009539E0 | `?CCreatureAction_DragonFireBlastBase_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonFireBlastBase@@HI@Z` | `??_GCCreatureAction_DragonFireBlastBase@@UAEPAXI@Z` |
| 0x00953A20 | `?CCreatureAction_DragonFireBlastLeft_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonFireBlastLeft@@HI@Z` | `??_GCCreatureAction_DragonFireBlastLeft@@UAEPAXI@Z` |
| 0x00953D30 | `?Clone@CCreatureAction_DragonFireBlastLeft@@QAEPAVCCreatureAction_DragonFireBlastBase@@XZ` | `?Clone@CCreatureAction_DragonFireBlastLeft@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00971820 | `?CCreatureAction_DuckAndCover_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DuckAndCover@@HI@Z` | `??_GCCreatureAction_DuckAndCover@@UAEPAXI@Z` |
| 0x0097C920 | `??0CCreatureAction_ScorpionPrepareTailPlunge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionPrepareTailPlunge@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x0097CA00 | `?CCreatureAction_ScorpionPrepareTailPlunge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionPrepareTailPlunge@@HI@Z` | `??_GCCreatureAction_ScorpionPrepareTailPlunge@@UAEPAXI@Z` |
| 0x009821E0 | `?CCreatureAction_MagicBlast_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_MagicBlast@@UAEPAXI@Z` |
| 0x00977440 | `??_GSPairCMember_0062e900CountedPointer_00977440@@QAEPAXI@Z` | `??_GCCreatureAction_JackScream@@UAEPAXI@Z` |

**Deleting destructors.** 36 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0062DB90 0x0062DC70 0x0062DD50 0x0062DE30 0x0062DF10 0x0062DFF0 0x007EB360 0x007EB540 0x007EE0A0 0x007EE870 0x0084B240 0x0084B360 0x0084B3B0 0x0084B430 0x0084B460 0x0084B4D0 0x0084B570 0x0084B5A0 0x00855D90 0x00860100 0x008B8720 0x008B91E0 0x008BDFE0 0x008C3B90 0x008C5CB0 0x008C7D00 0x008C93E0 0x008CECC0 0x008E8CD0 0x00933FA0 0x00940680 0x009539E0 0x00953A20 0x00971820 0x0097CA00 0x009821E0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0062DAD0 | CCreatureActionBase CCreatureAction_PlayerInteractionGreet CSoundPair | none |
| 0x0062DB90 | CCreatureActionBase | none |
| 0x0062DBC0 | CCreatureActionBase CCreatureAction_PlayerInteractionInsult CSoundPair | none |
| 0x0062DC70 | CCreatureActionBase | none |
| 0x0062DCA0 | CCreatureActionBase CCreatureAction_PlayerInteractionThreaten CSoundPair | none |
| 0x0062DD50 | CCreatureActionBase | none |
| 0x0062DD80 | CCreatureActionBase CCreatureAction_PlayerInteractionBribe CSoundPair | none |
| 0x0062DE30 | CCreatureActionBase | none |
| 0x0062DE60 | CCreatureActionBase CCreatureAction_PlayerInteractionFlirt CSoundPair | none |
| 0x0062DF10 | CCreatureActionBase | none |
| 0x0062DF40 | CCreatureActionBase CCreatureAction_TavernGameMasterInteraction CSoundPair | none |
| 0x0062DFF0 | CCreatureActionBase | none |
| 0x0062EF60 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PlayerInteractionGreet CIntelligentPointer | none |
| 0x0062EFE0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PlayerInteractionInsult CIntelligentPointer | none |
| 0x0062F060 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PlayerInteractionThreaten CIntelligentPointer | none |
| 0x0062F0E0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PlayerInteractionBribe CIntelligentPointer | none |
| 0x0062F160 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PlayerInteractionFlirt CIntelligentPointer | none |
| 0x0062F1E0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_TavernGameMasterInteraction CIntelligentPointer | none |
| 0x007EB2D0 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_AddRealObjectToInventory CIntelligentPointer CSoundPair | none |
| 0x007EB360 | CCreatureActionBase | none |
| 0x007EB390 | CCreatureActionBase CCreatureAction_AddRealObjectToInventory CThingCreatureBase CThingObject | CTCActionUseBase CTCActionUsePutInInventory CTCBase |
| 0x007EB420 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_AddRealObjectToInventory CIntelligentPointer | none |
| 0x007EB490 | CCreatureActionBase CCreatureAction_PlayerInteractionViewQuests CSoundPair | none |
| 0x007EB540 | CCreatureActionBase | none |
| 0x007EB600 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PlayerInteractionViewQuests CIntelligentPointer | none |
| 0x007EE010 | CCreatureActionBase CCreatureAction_UseSwitch CSoundPair CThingCreatureBase | none |
| 0x007EE0A0 | CCreatureActionBase | none |
| 0x007EE160 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_UseSwitch CIntelligentPointer | none |
| 0x007EE7E0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_OpenChest CIntelligentPointer CSoundPair | none |
| 0x007EE870 | CCreatureActionBase | none |
| 0x007EEA80 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_OpenChest CIntelligentPointer | none |
| 0x00842EC0 | CCharString CCreatureActionBase CCreatureAction_BlowHorn CIntelligentPointerThing CSoundPair CThingCreatureBase | none |
| 0x008430B0 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_PerformExpression CDefPointeeBase CDefPointer CDefString CDefStringTable CExpressionDef CIntelligentPointer CSoundPair | none |
| 0x00843670 | CCreatureActionBase CCreatureAction_ShopkeeperPutAway CSoundPair CThingCreatureBase | none |
| 0x00843700 | CCreatureActionBase CCreatureAction_PickUpGenericBox CSoundPair | none |
| 0x00843840 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_FillBucket CIntelligentPointer CSoundPair | none |
| 0x008438C0 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_ShowLove CIntelligentPointer CSoundPair | none |
| 0x00844140 | CCreatureActionBase CCreatureAction_PickUpJugToFill CSoundPair | none |
| 0x008441D0 | CCreatureActionBase CCreatureAction_PutDownJugFromFilling CSoundPair CThingCreatureBase | none |
| 0x0084B240 | CCreatureActionBase | none |
| 0x0084B360 | CCreatureActionBase | none |
| 0x0084B3B0 | CCreatureActionBase | none |
| 0x0084B430 | CCreatureActionBase | none |
| 0x0084B460 | CCreatureActionBase | none |
| 0x0084B4D0 | CCreatureActionBase | none |
| 0x0084B570 | CCreatureActionBase | none |
| 0x0084B5A0 | CCreatureActionBase | none |
| 0x0084BD40 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PerformExpression CDefPointeeBase CDefPointer CIntelligentPointer | none |
| 0x0084C240 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_ShopkeeperPutAway CIntelligentPointer | none |
| 0x0084C2C0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_BlowHorn CIntelligentPointer | none |
| 0x0084C5F0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_FillBucket CIntelligentPointer | none |
| 0x0084C670 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PickUpGenericBox CIntelligentPointer | none |
| 0x0084C750 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_ShowLove CIntelligentPointer | none |
| 0x0084C880 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_Hammer CIntelligentPointer | none |
| 0x0084CAC0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PickUpJugToFill CIntelligentPointer | none |
| 0x0084CB40 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PutDownJugFromFilling CIntelligentPointer | none |
| 0x00855B50 | CCreatureAction_BlockBase CCreatureAction_BlockRespond | none |
| 0x00855B90 | CCreatureAction_BlockBase CCreatureAction_BlockRespond | none |
| 0x00855D50 | CCreatureAction_BlockRespond_Methods | none |
| 0x00855D90 | CCombatActionBase CCreatureAction_BlockRespond | none |
| 0x00855E80 | CCreatureAction_BlockBase CCreatureAction_BlockRespond | none |
| 0x00860060 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_GetOutOfBed CIntelligentPointer CSoundPair | none |
| 0x00860100 | CCreatureActionBase | none |
| 0x00860240 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_GetOutOfBed CIntelligentPointer | none |
| 0x008B80E0 | CCreatureAction_PlayCombatAnimation CCreatureAction_PlayCombatAnimationWithLooking | none |
| 0x008B8720 | CCombatActionBase CCreatureAction_PlayCombatAnimationWithLooking | none |
| 0x008B88A0 | CCombatActionBase CCreatureAction_PlayCombatAnimation CCreatureAction_PlayCombatAnimationWithLooking | none |
| 0x008B9110 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_ScreamerDie CIntelligentPointer CSoundPair | none |
| 0x008B91E0 | CCombatActionBase | none |
| 0x008B9240 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_ScreamerDie CIntelligentPointer | none |
| 0x008BC5E0 | CBaseIntelligentPointer CCharString CCombatActionBase CCreatureAction_CastWillReclaimUndeadFollower CIntelligentPointer CSoundPair | none |
| 0x008BDFE0 | CCombatActionBase | none |
| 0x008BE820 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_CastWillReclaimUndeadFollower CIntelligentPointer | none |
| 0x008C39A0 | CCharString CCombatActionBase CCreatureAction_BriarRoseShotFarOutof CSoundPair | none |
| 0x008C3B90 | CCombatActionBase | none |
| 0x008C3D10 | CBaseIntelligentPointer CBase_0062f3b0 CCreatureAction_BriarRoseShotFarOutof CIntelligentPointer | none |
| 0x008C4F50 | CCharString CCombatActionBase CCreatureAction_ScorpionChargeStrike CSoundPair | none |
| 0x008C5CB0 | CCombatActionBase CCreatureAction_ScorpionChargeStrike | none |
| 0x008C5E40 | CCombatActionBase CCreatureActionBase CCreatureAction_ScorpionChargeStrike | none |
| 0x008C7390 | CCombatActionBase CCreatureAction_TrollThrowProjectile CSoundPair | none |
| 0x008C7400 | CCombatActionBase CCreatureAction_TrollThrowProjectile CSoundPair | none |
| 0x008C7D00 | CCombatActionBase | none |
| 0x008C7D80 | CCombatActionBase CCreatureAction_TrollThrowProjectile CSoundPair | none |
| 0x008C7FD0 | CCharString CCreatureActionBase CCreatureAction_BanditKingThrowWeapons CIntelligentPointerCreature CSoundPair | none |
| 0x008C93E0 | CCreatureActionBase | none |
| 0x008C9790 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_BanditKingThrowWeapons CIntelligentPointer | none |
| 0x008CDEF0 | CCombatActionBase CCreatureAction_CastTimeSpell CSoundPair | none |
| 0x008CDF40 | CCombatActionBase CCreatureAction_CastTimeSpell CSoundPair | none |
| 0x008CECC0 | CCombatActionBase CCreatureAction_CastTimeSpell | none |
| 0x008CEE70 | CBase_0062f3b0 CCreatureAction_CastTimeSpell | none |
| 0x008E8940 | CBaseIntelligentPointer CCombatActionBase CCreatureActionBase CCreatureAction_BriarRoseConcentrateInto CIntelligentPointer CModeBase CModeBriarRoseTeleportIntangible CModeStandBase CThingCreatureBase | none |
| 0x008E8BB0 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_BriarRoseConcentrateInto CIntelligentPointer CSoundPair | none |
| 0x008E8CD0 | CCombatActionBase | none |
| 0x008E8D60 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_BriarRoseConcentrateInto CIntelligentPointer | none |
| 0x00933F10 | CCreatureActionBase CCreatureAction_KickCreature CSoundPair CThingCreatureBase | none |
| 0x00933FA0 | CCreatureActionBase | none |
| 0x00934000 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_KickCreature CIntelligentPointer | none |
| 0x009405F0 | CCreatureActionBase CCreatureAction_PickCrop CSoundPair CThingCreatureBase CThingObject | none |
| 0x00940680 | CCreatureActionBase | none |
| 0x009406E0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PickCrop CIntelligentPointer | none |
| 0x00953630 | CCharString CCombatActionBase CCreatureAction_DragonFireBlastBase CSoundPair | none |
| 0x00953780 | CCombatActionBase CCreatureActionBase CCreatureAction_DragonFireBlastBase CCreatureAction_DragonFireBlastLeft | none |
| 0x009539E0 | CCreatureAction_DragonFireBlastBase | none |
| 0x00953A20 | CCreatureAction_DragonFireBlastLeft | none |
| 0x00953D30 | CCreatureAction_DragonFireBlastBase CCreatureAction_DragonFireBlastLeft | none |
| 0x00953D60 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_DragonFireBlastBase CEnginePersistentPrimitiveBase CEnginePrimitiveHandle CIntelligentPointer | none |
| 0x009717A0 | CCharString CCombatActionBase CCreatureAction_DuckAndCover CSoundPair | none |
| 0x00971820 | CCombatActionBase CCreatureAction_DuckAndCover | none |
| 0x00971870 | CCombatActionBase CCreatureAction_DuckAndCover | none |
| 0x00977100 | CCharString CCombatActionBase CCreatureAction_JackScream CScreamModePointer CSoundPair | none |
| 0x00977440 | CCombatActionBase CCountedPointer SCountBlock SPairCMember_0062e900CountedPointer_00977440 | none |
| 0x009775F0 | CCPPointerInfo CCombatActionBase CCountedPointer_CModeJackOfBladesScream CCreatureAction_JackScream | none |
| 0x0097C920 | CCharString CCombatActionBase CCreatureAction_ScorpionPrepareTailPlunge CSoundPair | none |
| 0x0097CA00 | CCombatActionBase CCreatureAction_ScorpionPrepareTailPlunge | none |
| 0x0097CAB0 | CCombatActionBase CCreatureAction_ScorpionPrepareTailPlunge | none |
| 0x00982150 | CCreatureActionBase CCreatureAction_MagicBlast CSoundPair CThingCreatureBase | none |
| 0x009821E0 | CCreatureActionBase | none |
| 0x009826D0 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_MagicBlast CIntelligentPointer | none |

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_AddRealObjectToInventory.h
- engine/CCreatureAction_CastWillReclaimUndeadFollower.h
- engine/CCreatureAction_MagicBlast.h
- engine/CCreatureAction_ScreamerDie.h
- engine/CCreatureAction_UseSwitch.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureAction_AddRealObjectToInventory.h | FABLE_RETAIL_CCREATUREACTION_ADDREALOBJECTTOINVENTORY_COPY_CTOR | declares the copy constructor | 0x007EB420 |
| engine/CCreatureAction_BanditKingThrowWeapons.h | FABLE_RETAIL_CCREATUREACTION_BANDITKINGTHROWWEAPONS_COPY_CTOR | declares the copy constructor | 0x008C9790 |
| engine/CCreatureAction_BlockBase.h | FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00855B50 0x00855B90 0x00855D50 0x00855E80 |
| engine/CCreatureAction_BlockBase.h | FABLE_RETAIL_VT_CCREATUREACTION_BLOCKBASE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | none by itself: the switch of a derived class sets it |
| engine/CCreatureAction_BlockRespond.h | FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00855B50 0x00855B90 0x00855D50 0x00855E80 |
| engine/CCreatureAction_BlockRespond.h | FABLE_RETAIL_VT_CCREATUREACTION_BLOCKRESPOND | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00855B50 0x00855B90 0x00855D50 0x00855E80 |
| engine/CCreatureAction_BriarRoseConcentrateInto.h | FABLE_RETAIL_CCREATUREACTION_BRIARROSECONCENTRATEINTO_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E8940 0x008E8BB0 0x008E8D60 |
| engine/CCreatureAction_BriarRoseConcentrateInto.h | FABLE_RETAIL_VT_CCREATUREACTION_BRIARROSECONCENTRATEINTO | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008E8BB0 0x008E8D60 |
| engine/CCreatureAction_BriarRoseShotFarOutof.h | FABLE_RETAIL_CCREATUREACTION_BRIARROSESHOTFAROUTOF_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C39A0 0x008C3D10 |
| engine/CCreatureAction_BriarRoseShotFarOutof.h | FABLE_RETAIL_VT_CCREATUREACTION_BRIARROSESHOTFAROUTOF | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008C39A0 0x008C3D10 |
| engine/CCreatureAction_CastTimeSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTTIMESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CDEF0 0x008CDF40 0x008CEE70 |
| engine/CCreatureAction_CastWillReclaimUndeadFollower.h | FABLE_RETAIL_CCREATUREACTION_CASTWILLRECLAIMUNDEADFOLLOWER_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BC5E0 0x008BE820 |
| engine/CCreatureAction_DragonFireBlastLeft.h | FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTLEFT | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00953780 0x00953D30 |
| engine/CCreatureAction_DuckAndCover.h | FABLE_RETAIL_CCREATUREACTION_DUCKANDCOVER_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x009717A0 0x00971870 |
| engine/CCreatureAction_DuckAndCover.h | FABLE_RETAIL_VT_CCREATUREACTION_DUCKANDCOVER | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x009717A0 0x00971870 |
| engine/CCreatureAction_FillBucket.h | FABLE_RETAIL_CCREATUREACTION_FILLBUCKET_COPY_CTOR | declares the copy constructor | 0x0084C5F0 |
| engine/CCreatureAction_GetOutOfBed.h | FABLE_RETAIL_CCREATUREACTION_GETOUTOFBED_COPY_CTOR | declares the copy constructor | 0x00860240 |
| engine/CCreatureAction_Hammer.h | FABLE_RETAIL_CCREATUREACTION_HAMMER_COPY_CTOR | declares the copy constructor | 0x0084C880 |
| engine/CCreatureAction_Hammer.h | FABLE_RETAIL_CCREATUREACTION_HAMMER_CTOR | declares the constructor | 0x0084C880 |
| engine/CCreatureAction_JackScream.h | FABLE_RETAIL_CCREATUREACTION_JACKSCREAM_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00977100 0x009775F0 |
| engine/CCreatureAction_JackScream.h | FABLE_RETAIL_VT_CCREATUREACTION_JACKSCREAM | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00977100 0x009775F0 |
| engine/CCreatureAction_KickCreature.h | FABLE_RETAIL_CCREATUREACTION_KICKCREATURE_COPY_CTOR | declares the copy constructor | 0x00934000 |
| engine/CCreatureAction_MagicBlast.h | FABLE_RETAIL_CCREATUREACTION_MAGICBLAST_COPY_CTOR | declares the copy constructor | 0x009826D0 |
| engine/CCreatureAction_OpenChest.h | FABLE_RETAIL_CCREATUREACTION_OPENCHEST_COPY_CTOR | declares the copy constructor | 0x007EEA80 |
| engine/CCreatureAction_OpenChest.h | FABLE_RETAIL_VT_CCREATUREACTION_OPENCHEST | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x007EE7E0 0x007EEA80 |
| engine/CCreatureAction_PickUpGenericBox.h | FABLE_RETAIL_CCREATUREACTION_PICKUPGENERICBOX_COPY_CTOR | declares the copy constructor | 0x0084C670 |
| engine/CCreatureAction_PickUpGenericBox.h | FABLE_RETAIL_VT_CCREATUREACTION_PICKUPGENERICBOX | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00843700 0x0084C670 |
| engine/CCreatureAction_PickUpJugToFill.h | FABLE_RETAIL_CCREATUREACTION_PICKUPJUGTOFILL_COPY_CTOR | declares the copy constructor | 0x0084CAC0 |
| engine/CCreatureAction_PlayCombatAnimationWithLooking.h | FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATIONWITHLOOKING_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008B80E0 0x008B88A0 |
| engine/CCreatureAction_PlayerInteractionBribe.h | FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONBRIBE_COPY_CTOR | declares the copy constructor | 0x0062F0E0 |
| engine/CCreatureAction_PlayerInteractionFlirt.h | FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONFLIRT_COPY_CTOR | declares the copy constructor | 0x0062F160 |
| engine/CCreatureAction_PlayerInteractionGreet.h | FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONGREET_COPY_CTOR | declares the copy constructor | 0x0062EF60 |
| engine/CCreatureAction_PlayerInteractionInsult.h | FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONINSULT_COPY_CTOR | declares the copy constructor | 0x0062EFE0 |
| engine/CCreatureAction_PlayerInteractionThreaten.h | FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_COPY_CTOR | declares the copy constructor | 0x0062F060 |
| engine/CCreatureAction_PlayerInteractionViewQuests.h | FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_COPY_CTOR | declares the copy constructor | 0x007EB600 |
| engine/CCreatureAction_PlayerInteractionViewQuests.h | FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONVIEWQUESTS_CTOR | declares the constructor | 0x007EB490 0x007EB600 |
| engine/CCreatureAction_PutDownJugFromFilling.h | FABLE_RETAIL_CCREATUREACTION_PUTDOWNJUGFROMFILLING_COPY_CTOR | declares the copy constructor | 0x0084CB40 |
| engine/CCreatureAction_ScorpionChargeStrike.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGESTRIKE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C4F50 0x008C5E40 |
| engine/CCreatureAction_ScorpionPrepareTailPlunge.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONPREPARETAILPLUNGE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0097C920 0x0097CAB0 |
| engine/CCreatureAction_ScorpionPrepareTailPlunge.h | FABLE_RETAIL_VT_CCREATUREACTION_SCORPIONPREPARETAILPLUNGE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x0097C920 0x0097CAB0 |
| engine/CCreatureAction_ScreamerDie.h | FABLE_RETAIL_CCREATUREACTION_SCREAMERDIE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008B9110 0x008B9240 |
| engine/CCreatureAction_ShopkeeperPutAway.h | FABLE_RETAIL_CCREATUREACTION_SHOPKEEPERPUTAWAY_COPY_CTOR | declares the copy constructor | 0x0084C240 |
| engine/CCreatureAction_ShopkeeperPutAway.h | FABLE_RETAIL_VT_CCREATUREACTION_SHOPKEEPERPUTAWAY | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00843670 0x0084C240 |
| engine/CCreatureAction_ShowLove.h | FABLE_RETAIL_CCREATUREACTION_SHOWLOVE_COPY_CTOR | declares the copy constructor | 0x0084C750 |
| engine/CCreatureAction_ShowLove.h | FABLE_RETAIL_CCREATUREACTION_SHOWLOVE_CTOR | declares the constructor | 0x008438C0 0x0084C750 |
| engine/CCreatureAction_TavernGameMasterInteraction.h | FABLE_RETAIL_CCREATUREACTION_TAVERNGAMEMASTERINTERACTION_COPY_CTOR | declares the copy constructor | 0x0062F1E0 |
| engine/CCreatureAction_TrollThrowProjectile.h | FABLE_RETAIL_CCREATUREACTION_TROLLTHROWPROJECTILE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C7390 0x008C7400 0x008C7D80 |
| engine/CCreatureAction_TrollThrowProjectile.h | FABLE_RETAIL_VT_CCREATUREACTION_TROLLTHROWPROJECTILE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008C7390 0x008C7400 0x008C7D80 |
| engine/CCreatureAction_UseSwitch.h | FABLE_RETAIL_CCREATUREACTION_USESWITCH_COPY_CTOR | declares the copy constructor | 0x007EE160 |

**Right name against the old home name.** The rows call the constructor of CCreatureActionBase 0x00693B30 by its PDB name `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z`, as at HEAD. The home still has an old name; C_SIG_3 gives it this one.

**A size-mode constructor.** 0x007EB2D0 and 0x009405F0 use CIntelligentPointer<CThingObject>, whose constructor from a pointer Fable.exe has as size-mode code (home 0x0065E133). They set the landed switch for it (FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29), so their copies equal the home.

**One landed row runs with the kit.** 0x0084B600 is a thin row of a file that the kit changes (0x008430B0). Its own text stays as it is, and its function keeps Fable.exe's bytes. So the checks below count 119 rows, not 118.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected. The title lines of 12 constructors give the parameter types of their names now, and three comments name the CIntelligentPointer class whose table they give (0x007EB2D0, 0x00843840, 0x008438C0).

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0062DAD0, 0x0062DBC0, 0x0062DCA0, 0x0062DD80, 0x0062DE60, 0x0062DF40, 0x0062EF60, 0x0062EFE0, 0x0062F060, 0x0062F0E0, 0x0062F160, 0x0062F1E0, 0x007EB2D0, 0x007EB420, 0x007EB490, 0x007EB600, 0x007EE010, 0x007EE160, 0x007EE7E0, 0x007EEA80, 0x00842EC0, 0x008430B0, 0x00843670, 0x00843700, 0x00843840, 0x008438C0, 0x00844140, 0x008441D0, 0x0084BD40, 0x0084C240, 0x0084C2C0, 0x0084C5F0, 0x0084C670, 0x0084C750, 0x0084C880, 0x0084CAC0, 0x0084CB40, 0x00855B50, 0x00855B90, 0x00855E80, 0x00860060, 0x00860240, 0x008B80E0, 0x008B88A0, 0x008B9110, 0x008B9240, 0x008BC5E0, 0x008BE820, 0x008C39A0, 0x008C3D10, 0x008C4F50, 0x008C5E40, 0x008C7390, 0x008C7400, 0x008C7D80, 0x008C7FD0, 0x008C9790, 0x008CDEF0, 0x008CDF40, 0x008CEE70, 0x008E8BB0, 0x008E8D60, 0x00933F10, 0x00934000, 0x009405F0, 0x009406E0, 0x00953630, 0x00953780, 0x00953D30, 0x00953D60, 0x009717A0, 0x00971870, 0x00977100, 0x009775F0, 0x0097C920, 0x0097CAB0, 0x00982150, 0x009826D0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00693B30, 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0062F3B0: 0x006F89F0, 0x008C98E0; 0x006924B0: 0x00843510, 0x0087E7A0, 0x008ED650, 0x00916590, 0x00945410; 0x00693B30: 15 rows; 0x0073AC50: 17 rows; 0x00857F30: 37 rows; 0x01238C6C: 74 rows; 0x0123E7D8: 41 rows; 0x0123E7E0: 0x00831F80, 0x00933280, 0x0094D480, 0x00960F80, 0x009683A0, 0x00968BC0, 0x00968E00, 0x00982320; 0x0125A858: 0x007B85F0, 0x008D5480, 0x00967A20; 0x0125AAEC: 0x00669230, 0x00835C20.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 119.
- Behaviour tests (`logs/kit_tests.log`): 119 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 119 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_3: 655 references, 0 BAD, 0 BAD VALUE, 32 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_3: 119 rows read, 36 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 119 row objects, 0 clashes; 69 new self names, 39 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_3 renamed homes 69 call sites 31 groups to look at 1 (read by hand: the call of 0x00982150 stands at 0x0097D4DC, in the function 0x0097D490 behind 0x0097D360, which has no row yet; 0x0097D360 itself does not call it).
- Local classes (`local_models.py`): 118 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 563 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 36 homes, 0x0062DB90, 0x0062DC70, 0x0062DD50, 0x0062DE30, 0x0062DF10, 0x0062DFF0, 0x007EB360, 0x007EB540, 0x007EE0A0, 0x007EE870, 0x0084B240, 0x0084B360, 0x0084B3B0, 0x0084B430, 0x0084B460, 0x0084B4D0, 0x0084B570, 0x0084B5A0, 0x00855D90, 0x00860100, 0x008B8720, 0x008B91E0, 0x008BDFE0, 0x008C3B90, 0x008C5CB0, 0x008C7D00, 0x008C93E0, 0x008CECC0, 0x008E8CD0, 0x00933FA0, 0x00940680, 0x009539E0, 0x00953A20, 0x00971820, 0x0097CA00, 0x009821E0, go from strong to pick-any: 36 deleting destructors.
- Full gate, all steps, on this stage: GATES_PASS on e215bb8b52 (`logs/land_check.log`).

## Landing

- Queue subject: land: 39 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 48 functions of the tables get their real names. No function changes.
