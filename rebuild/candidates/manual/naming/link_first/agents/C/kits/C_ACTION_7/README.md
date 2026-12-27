# C_ACTION_7: 59 class tables of the creature actions get their whole list of functions, fourth part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

80 rows. 22 functions take another name; the others keep theirs and only call by better names. Shared headers: 43 edited, 6 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_7.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008B8740 | `void * CCreatureAction_LeapLong_scalar_deleting_destructor(CCreatureAction_LeapLong *, ...` | `void * CCreatureAction_LeapLong::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BDFA0 | `void * CCreatureAction_CastWillHarvestSoulSpell_scalar_deleting_destructor(CCreatureAct...` | `void * CCreatureAction_CastWillHarvestSoulSpell::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3AF0 | `void * CCreatureAction_JackGetUp_scalar_deleting_destructor(CCreatureAction_JackGetUp *...` | `void * CCreatureAction_JackGetUp::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3EE0 | `void CCreatureAction_ScorpionRecover_Methods::Initialise(void)` | `void CCreatureAction_ScorpionRecover::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C5CF0 | `void * CCreatureAction_WaspQueenDiveAttack_scalar_deleting_destructor(CCreatureAction_W...` | `void * CCreatureAction_WaspQueenDiveAttack::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CAA00 | `void * CCreatureAction_NymphShot_scalar_deleting_destructor(CCreatureAction_NymphShot *...` | `void * CCreatureAction_NymphShot::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CAA20 | `void * CCreatureAction_NymphIdleAfterShot_scalar_deleting_destructor(CCreatureAction_Ny...` | `void * CCreatureAction_NymphIdleAfterShot::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CDFF0 | `CCreatureAction_ReleaseTimeSpell::CCreatureAction_ReleaseTimeSpell(long, CThingCreature...` | `CCreatureAction_ReleaseTimeSpell::CCreatureAction_ReleaseTimeSpell(void *, CThingCreatureBase &, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E4DA0 | `void * CCreatureAction_DragonFireBeamOutOf_scalar_deleting_destructor(CCreatureAction_D...` | `void * CCreatureAction_DragonFireBeamOutOf::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E4DC0 | `void * CCreatureAction_DragonStrafeOutOf_scalar_deleting_destructor(CCreatureAction_Dra...` | `void * CCreatureAction_DragonStrafeOutOf::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00907590 | `void * CCreatureAction_FodderIdle_scalar_deleting_destructor(CCreatureAction_FodderIdle...` | `void * CCreatureAction_FodderIdle::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0094E660 | `void * CCreatureAction_TrollGroundPound_scalar_deleting_destructor(CCreatureAction_Trol...` | `void * CCreatureAction_TrollGroundPound::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009533E0 | `CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(CThing...` | `CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(CThingCreatureBase &, std::vector<C3DVector> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00953980 | `void * CCreatureAction_DragonHoverInto_scalar_deleting_destructor(CCreatureAction_Drago...` | `void * CCreatureAction_DragonHoverInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0096C0A0 | `void * CCreatureAction_WhisperSommersaultForward_scalar_deleting_destructor(CCreatureAc...` | `void * CCreatureAction_WhisperSommersaultForward::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0096C0C0 | `void * CCreatureAction_WhisperSommersaultBackward_scalar_deleting_destructor(CCreatureA...` | `void * CCreatureAction_WhisperSommersaultBackward::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0096C760 | `void * CCreatureAction_ThunderLightningStorm_scalar_deleting_destructor(CCreatureAction...` | `void * CCreatureAction_ThunderLightningStorm::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009774A0 | `void * CCreatureAction_JackDeathInto_scalar_deleting_destructor(CCreatureAction_JackDea...` | `void * CCreatureAction_JackDeathInto::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009774C0 | `void * CCreatureAction_JackFloatUp_scalar_deleting_destructor(CCreatureAction_JackFloat...` | `void * CCreatureAction_JackFloatUp::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009774E0 | `void * CCreatureAction_JackFall_scalar_deleting_destructor(CCreatureAction_JackFall *, ...` | `void * CCreatureAction_JackFall::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0097D150 | `void * CCreatureAction_VillagerAdvance_scalar_deleting_destructor(CCreatureAction_Villa...` | `void * CCreatureAction_VillagerAdvance::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0097D170 | `void * CCreatureAction_VillagerBackOff_scalar_deleting_destructor(CCreatureAction_Villa...` | `void * CCreatureAction_VillagerBackOff::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0066E630 | `void std::vector<C3DVector>::push_back(C3DVector const &)` | 0x00951B20 |
| 0x006F0810 | `std::vector<C3DVector>::vector<C3DVector>(std::vector<C3DVector> const &)` | 0x009533E0 |
| 0x00857520 | `void CCombatActionBase::Initialise(void)` | 0x008C3EE0 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x0087E690 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 80 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 59 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x012761CC | CCreatureAction_StartBlocking | 81 | 1 | 1 | 81 | 0x00855BE0 |
| 0x012778CC | CCreatureAction_InterruptableMidAttackAutoTurn | 81 | 1 | 1 | 81 | 0x0087E690 |
| 0x0127A894 | CCreatureAction_GoUnderground | 81 | 1 | 1 | 81 | 0x008B8110 |
| 0x0127A9EC | CCreatureAction_LeapLong | 82 | 1 | 0 | 82 | 0x008B8190 0x008B8740 |
| 0x0127BC84 | CCreatureAction_ReleaseWillEnflameSpell | 81 | 1 | 1 | 81 | 0x008BB610 |
| 0x0127BDCC | CCreatureAction_CastPhysicalShieldSpell | 81 | 1 | 1 | 81 | 0x008BB670 |
| 0x0127C09C | CCreatureAction_ReleasePhysicalShieldSpell | 81 | 1 | 1 | 81 | 0x008BB830 |
| 0x0127C1E4 | CCreatureAction_RemovePhysicalShieldSpell | 81 | 1 | 1 | 81 | 0x008BB890 |
| 0x0127C604 | CCreatureAction_FinishWillTurncoatSpell | 81 | 1 | 1 | 81 | 0x008BBAB0 |
| 0x0127C8C4 | CCreatureAction_FinishDrainLifeSpell | 81 | 1 | 1 | 81 | 0x008BBC60 |
| 0x0127D14C | CCreatureAction_FinishGhostSwordSpell | 81 | 1 | 1 | 81 | 0x008BC060 |
| 0x0127D2B4 | CCreatureAction_CastWillHarvestSoulSpell | 81 | 1 | 0 | 81 | 0x008BC0C0 0x008BDFA0 |
| 0x0127D704 | CCreatureAction_CastWillSummonSpell | 81 | 1 | 0 | 81 | 0x008BC660 |
| 0x0127D9CC | CCreatureAction_ReleaseWillSummonSpell | 81 | 1 | 1 | 81 | 0x008BC730 |
| 0x0127E4AC | CCreatureAction_TeleportIn | 81 | 1 | 0 | 81 | 0x008BD040 |
| 0x0127E774 | CCreatureAction_CastDivineWrathSpell | 81 | 1 | 1 | 81 | 0x008BD110 |
| 0x0127EA1C | CCreatureAction_ReleaseDivineWrathSpell | 81 | 1 | 1 | 81 | 0x008BD1C0 |
| 0x0127ECE4 | CCreatureAction_CastUnholyPowerSpell | 81 | 1 | 1 | 81 | 0x008BD280 |
| 0x0127EF8C | CCreatureAction_ReleaseUnholyPowerSpell | 81 | 1 | 1 | 81 | 0x008BD330 |
| 0x0128039C | CCreatureAction_JackGetUp | 81 | 1 | 0 | 81 | 0x008C3810 0x008C3AF0 |
| 0x01280ED4 | CCreatureAction_ScorpionChargeInto | 83 | 70 | 32 | 83 | 0x008C4E20 |
| 0x01281304 | CCreatureAction_WaspQueenDiveAttack | 82 | 1 | 0 | 82 | 0x008C5410 0x008C5CF0 |
| 0x0128220C | CCreatureAction_NymphSummonInto | 81 | 1 | 1 | 81 | 0x008CA5A0 |
| 0x012824B4 | CCreatureAction_NymphShot | 81 | 1 | 0 | 81 | 0x008CA680 0x008CAA00 |
| 0x012825FC | CCreatureAction_NymphIdleAfterShot | 81 | 1 | 0 | 81 | 0x008CA700 0x008CAA20 |
| 0x012840F4 | CCreatureAction_ReleaseTimeSpell | 81 | 1 | 1 | 81 | 0x008CDFF0 |
| 0x01285DEC | CCreatureAction_TrollVulnerableInto | 81 | 1 | 1 | 81 | 0x008E4420 |
| 0x01285F44 | CCreatureAction_TrollVulnerableOutOf | 81 | 1 | 1 | 81 | 0x008E4490 |
| 0x012861EC | CCreatureAction_IceTrollIcicleAssaultOutOf | 81 | 1 | 1 | 81 | 0x008E4560 |
| 0x01286724 | CCreatureAction_ScorpionRecover | 81 | 1 | 1 | 81 | 0x008E4770 |
| 0x01286EE4 | CCreatureAction_DragonFireBeamOutOf | 81 | 1 | 0 | 81 | 0x008E4A60 0x008E4DA0 |
| 0x0128702C | CCreatureAction_DragonStrafeOutOf | 81 | 1 | 0 | 81 | 0x008E4AD0 0x008E4DC0 |
| 0x01287384 | CCreatureAction_CastStrengthBerserk | 81 | 1 | 1 | 81 | 0x008E6880 |
| 0x012874EC | CCreatureAction_ReleaseStrengthBerserk | 81 | 70 | 35 | 81 | 0x008E68E0 |
| 0x01287DDC | CCreatureAction_UndeadReturnToEarth | 81 | 1 | 1 | 81 | 0x008EC6A0 |
| 0x01288A64 | CCreatureAction_DragonRearUpOutOf | 81 | 1 | 1 | 81 | 0x008F5020 |
| 0x0128DBB4 | CCreatureAction_FodderPrimaryAttack | 82 | 1 | 1 | 82 | 0x00907320 |
| 0x0128DD04 | CCreatureAction_FodderUnblockablePrimaryAttack | 82 | 1 | 1 | 82 | 0x009073A0 |
| 0x0128DE54 | CCreatureAction_FodderSecondaryAttack | 82 | 1 | 1 | 82 | 0x00907440 |
| 0x0128DFA4 | CCreatureAction_FodderIdle | 81 | 1 | 0 | 81 | 0x009074C0 0x00907590 |
| 0x0128E0EC | CCreatureAction_TrollWhackGroundBase | 83 | 1 | 0, 1 | 83 | 0x00907F50 0x00907FB0 |
| 0x0128E23C | CCreatureAction_TrollAngryGroundPound | 83 | - | - | 83 | 0x00907FB0 |
| 0x012931CC | CCreatureAction_TrollGroundPound | 81 | 1 | 0 | 81 | 0x0094E5F0 0x0094E660 |
| 0x01293A7C | CCreatureAction_DragonTakeOffIntoFlying | 81 | 1 | 1 | 81 | 0x009533E0 |
| 0x01293BC4 | CCreatureAction_DragonHoverInto | 81 | 1 | 0 | 81 | 0x009534D0 0x00953980 |
| 0x01293D0C | CCreatureAction_DragonHoverOutOf | 81 | 1 | 0 | 81 | 0x00953530 |
| 0x01294EFC | CCreatureAction_WaspQueenPrimaryAttack | 82 | 1 | 1 | 82 | 0x0095CA00 |
| 0x0129504C | CCreatureAction_WaspQueenLashOutAttack | 82 | 1 | 1 | 82 | 0x0095CAC0 |
| 0x0129620C | CCreatureAction_IceTrollIcicleAssaultInto | 81 | 70 | 32 | 81 | 0x00962990 |
| 0x01296754 | CCreatureAction_WhisperSommersaultForward | 81 | 1 | 0 | 81 | 0x0096BF10 0x0096C0A0 |
| 0x0129689C | CCreatureAction_WhisperSommersaultBackward | 81 | 1 | 0 | 81 | 0x0096BF90 0x0096C0C0 |
| 0x01296B54 | CCreatureAction_ThunderLightningStorm | 81 | 1 | 0 | 81 | 0x0096C6E0 0x0096C760 |
| 0x01297DFC | CCreatureAction_JackDeathInto | 81 | 1 | 0 | 81 | 0x009771F0 0x009774A0 |
| 0x01297F54 | CCreatureAction_JackFloatUp | 82 | 1 | 1 | 82 | 0x00977290 0x009774C0 |
| 0x012980A4 | CCreatureAction_JackFall | 81 | 1 | 0 | 81 | 0x00977320 0x009774E0 |
| 0x0129888C | CCreatureAction_JumpOutFromCover | 81 | 1 | 1 | 81 | 0x0097B620 |
| 0x01298E2C | CCreatureAction_VillagerAttack | 81 | 1 | 1 | 81 | 0x0097CF30 |
| 0x012990BC | CCreatureAction_VillagerAdvance | 81 | 1 | 0 | 81 | 0x0097CFF0 0x0097D150 |
| 0x01299204 | CCreatureAction_VillagerBackOff | 81 | 1 | 0 | 81 | 0x0097D050 0x0097D170 |

**Renamed homes.** 22 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008B8740 | `?CCreatureAction_LeapLong_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_LeapLong@@HI@Z` | `??_GCCreatureAction_LeapLong@@UAEPAXI@Z` |
| 0x008BDFA0 | `?CCreatureAction_CastWillHarvestSoulSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillHarvestSoulSpell@@HI@Z` | `??_GCCreatureAction_CastWillHarvestSoulSpell@@UAEPAXI@Z` |
| 0x008C3AF0 | `?CCreatureAction_JackGetUp_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackGetUp@@HI@Z` | `??_GCCreatureAction_JackGetUp@@UAEPAXI@Z` |
| 0x008C3EE0 | `?Initialise@CCreatureAction_ScorpionRecover_Methods@@UAEXXZ` | `?Initialise@CCreatureAction_ScorpionRecover@@UAEXXZ` |
| 0x008C5CF0 | `?CCreatureAction_WaspQueenDiveAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_WaspQueenDiveAttack@@HI@Z` | `??_GCCreatureAction_WaspQueenDiveAttack@@UAEPAXI@Z` |
| 0x008CAA00 | `?CCreatureAction_NymphShot_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphShot@@HI@Z` | `??_GCCreatureAction_NymphShot@@UAEPAXI@Z` |
| 0x008CAA20 | `?CCreatureAction_NymphIdleAfterShot_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphIdleAfterShot@@HI@Z` | `??_GCCreatureAction_NymphIdleAfterShot@@UAEPAXI@Z` |
| 0x008CDFF0 | `??0CCreatureAction_ReleaseTimeSpell@@QAE@JPAVCThingCreatureBase@@ABVCCharString@@@Z` | `??0CCreatureAction_ReleaseTimeSpell@@QAE@PAXAAVCThingCreatureBase@@ABVCCharString@@@Z` |
| 0x008E4DA0 | `?CCreatureAction_DragonFireBeamOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonFireBeamOutOf@@HI@Z` | `??_GCCreatureAction_DragonFireBeamOutOf@@UAEPAXI@Z` |
| 0x008E4DC0 | `?CCreatureAction_DragonStrafeOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonStrafeOutOf@@HI@Z` | `??_GCCreatureAction_DragonStrafeOutOf@@UAEPAXI@Z` |
| 0x00907590 | `?CCreatureAction_FodderIdle_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_FodderIdle@@HI@Z` | `??_GCCreatureAction_FodderIdle@@UAEPAXI@Z` |
| 0x0094E660 | `?CCreatureAction_TrollGroundPound_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TrollGroundPound@@HI@Z` | `??_GCCreatureAction_TrollGroundPound@@UAEPAXI@Z` |
| 0x009533E0 | `??0CCreatureAction_DragonTakeOffIntoFlying@@QAE@PAVCThingCreatureBase@@ABU?$CRetailVector@VC3DVector@@@@@Z` | `??0CCreatureAction_DragonTakeOffIntoFlying@@QAE@AAVCThingCreatureBase@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z` |
| 0x00953980 | `?CCreatureAction_DragonHoverInto_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonHoverInto@@HI@Z` | `??_GCCreatureAction_DragonHoverInto@@UAEPAXI@Z` |
| 0x0096C0A0 | `?CCreatureAction_WhisperSommersaultForward_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_WhisperSommersaultForward@@HI@Z` | `??_GCCreatureAction_WhisperSommersaultForward@@UAEPAXI@Z` |
| 0x0096C0C0 | `?CCreatureAction_WhisperSommersaultBackward_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_WhisperSommersaultBackward@@HI@Z` | `??_GCCreatureAction_WhisperSommersaultBackward@@UAEPAXI@Z` |
| 0x0096C760 | `?CCreatureAction_ThunderLightningStorm_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ThunderLightningStorm@@HI@Z` | `??_GCCreatureAction_ThunderLightningStorm@@UAEPAXI@Z` |
| 0x009774A0 | `?CCreatureAction_JackDeathInto_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackDeathInto@@HI@Z` | `??_GCCreatureAction_JackDeathInto@@UAEPAXI@Z` |
| 0x009774C0 | `?CCreatureAction_JackFloatUp_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackFloatUp@@HI@Z` | `??_GCCreatureAction_JackFloatUp@@UAEPAXI@Z` |
| 0x009774E0 | `?CCreatureAction_JackFall_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackFall@@HI@Z` | `??_GCCreatureAction_JackFall@@UAEPAXI@Z` |
| 0x0097D150 | `?CCreatureAction_VillagerAdvance_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_VillagerAdvance@@HI@Z` | `??_GCCreatureAction_VillagerAdvance@@UAEPAXI@Z` |
| 0x0097D170 | `?CCreatureAction_VillagerBackOff_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_VillagerBackOff@@HI@Z` | `??_GCCreatureAction_VillagerBackOff@@UAEPAXI@Z` |

**Deleting destructors.** 19 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008B8740 0x008BDFA0 0x008C3AF0 0x008C5CF0 0x008CAA00 0x008CAA20 0x008E4DA0 0x008E4DC0 0x00907590 0x0094E660 0x00953980 0x0096C0A0 0x0096C0C0 0x0096C760 0x009774A0 0x009774C0 0x009774E0 0x0097D150 0x0097D170. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00855BE0 | CCharString CCombatActionBase CCreatureAction_StartBlocking CSoundPair | none |
| 0x0087E690 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_InterruptableMidAttackAutoTurn CIntelligentPointer | none |
| 0x008B8110 | CCharString CCombatActionBase CCreatureAction_GoUnderground CSoundPair | none |
| 0x008B8190 | CBaseObject CCombatActionBase CCreatureActionBase CCreatureAction_LeapLong CSoundPair CThing CThingCreatureBase | none |
| 0x008B8740 | CCombatActionBase CCreatureAction_LeapLong | none |
| 0x008BB610 | CCombatActionBase CCreatureAction_ReleaseWillEnflameSpell CSoundPair | none |
| 0x008BB670 | CCharString CCombatActionBase CCreatureAction_CastPhysicalShieldSpell CSoundPair | none |
| 0x008BB830 | CCombatActionBase CCreatureAction_ReleasePhysicalShieldSpell CSoundPair | none |
| 0x008BB890 | CCombatActionBase CCreatureAction_RemovePhysicalShieldSpell CSoundPair | none |
| 0x008BBAB0 | CCombatActionBase CCreatureAction_FinishWillTurncoatSpell CSoundPair | none |
| 0x008BBC60 | CCombatActionBase CCreatureAction_FinishDrainLifeSpell CSoundPair | none |
| 0x008BC060 | CCombatActionBase CCreatureAction_FinishGhostSwordSpell CSoundPair | none |
| 0x008BC0C0 | CCombatActionBase CCreatureAction_CastWillHarvestSoulSpell CSoundPair CThingCreatureBase | none |
| 0x008BC660 | CCombatActionBase CCreatureAction_CastWillSummonSpell CSoundPair | none |
| 0x008BC730 | CCombatActionBase CCreatureAction_ReleaseWillSummonSpell CSoundPair | none |
| 0x008BD040 | CCombatActionBase CCreatureAction_TeleportIn CSoundPair | none |
| 0x008BD110 | CCombatActionBase CCreatureAction_CastDivineWrathSpell CSoundPair | none |
| 0x008BD1C0 | CCombatActionBase CCreatureAction_ReleaseDivineWrathSpell CSoundPair | none |
| 0x008BD280 | CCombatActionBase CCreatureAction_CastUnholyPowerSpell CSoundPair | none |
| 0x008BD330 | CCombatActionBase CCreatureAction_ReleaseUnholyPowerSpell CSoundPair | none |
| 0x008BDFA0 | CCombatActionBase CCreatureAction_CastWillHarvestSoulSpell | none |
| 0x008C3810 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_JackGetUp CSoundPair CThing CThingCreatureBase | none |
| 0x008C3AF0 | CCombatActionBase CCreatureAction_JackGetUp | none |
| 0x008C3EE0 | CCreatureAction_ScorpionRecover_Methods CreaturePointerStorage ScorpionRecoverTarget | none |
| 0x008C5410 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_WaspQueenDiveAttack CSoundPair CThing CThingCreatureBase | none |
| 0x008C5CF0 | CCombatActionBase CCreatureAction_WaspQueenDiveAttack | none |
| 0x008CA5A0 | CCombatActionBase CCreatureAction_NymphSummonInto CSoundPair CThingCreatureBase | none |
| 0x008CA680 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_NymphShot CSoundPair CThing CThingCreatureBase | none |
| 0x008CA700 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_NymphIdleAfterShot CSoundPair CThing CThingCreatureBase | none |
| 0x008CAA00 | CCombatActionBase CCreatureAction_NymphShot | none |
| 0x008CAA20 | CCombatActionBase CCreatureAction_NymphIdleAfterShot | none |
| 0x008CDFF0 | CCombatActionBase CCreatureAction_ReleaseTimeSpell CSoundPair | none |
| 0x008E4420 | CCharString CCombatActionBase CCreatureAction_TrollVulnerableInto CSoundPair | none |
| 0x008E4490 | CCharString CCombatActionBase CCreatureAction_TrollVulnerableOutOf CSoundPair | none |
| 0x008E4560 | CCombatActionBase CCreatureAction_IceTrollIcicleAssaultOutOf CSoundPair | none |
| 0x008E4770 | CCharString CCombatActionBase CCreatureAction_ScorpionRecover CSoundPair | none |
| 0x008E4A60 | CCharString CCombatActionBase CCreatureActionBase CCreatureAction_DragonFireBeamOutOf CSoundPair CThingCreatureBase | none |
| 0x008E4AD0 | CCombatActionBase CCreatureAction_DragonStrafeOutOf CSoundPair CThingCreatureBase | none |
| 0x008E4DA0 | CCombatActionBase CCreatureAction_DragonFireBeamOutOf | none |
| 0x008E4DC0 | CCombatActionBase CCreatureAction_DragonStrafeOutOf | none |
| 0x008E6880 | CCombatActionBase CCreatureAction_CastStrengthBerserk CSoundPair | none |
| 0x008EC6A0 | CCombatActionBase CCreatureAction_UndeadReturnToEarth CSoundPair | none |
| 0x008F5020 | CCombatActionBase CCreatureAction_DragonRearUpOutOf CSoundPair | none |
| 0x00907320 | CCombatActionBase CCreatureAction_FodderPrimaryAttack CSoundPair CThingCreatureBase | none |
| 0x009073A0 | CCombatActionBase CCreatureAction_FodderUnblockablePrimaryAttack CSoundPair CThingCreatureBase | none |
| 0x00907440 | CCombatActionBase CCreatureAction_FodderSecondaryAttack CSoundPair CThingCreatureBase | none |
| 0x009074C0 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_FodderIdle CSoundPair CThing CThingCreatureBase | none |
| 0x00907590 | CCombatActionBase CCreatureAction_FodderIdle | none |
| 0x00907F50 | CCombatActionBase CCreatureAction_TrollWhackGroundBase CSoundPair | none |
| 0x00907FB0 | CCombatActionBase CCreatureAction_TrollWhackGroundBase CSoundPair CThingCreatureBase | none |
| 0x0094E5F0 | CCombatActionBase CCreatureAction_TrollGroundPound CSoundPair CThingCreatureBase | none |
| 0x0094E660 | CCombatActionBase CCreatureAction_TrollGroundPound | none |
| 0x00951B20 | C3DVector CCreatureActionBase CCreatureAction_DragonTakeOffIntoFlying CVector3DList | CAIBrain CAIStateGroupBase CAIStateGroup_JackDragon CPhysicsBody CTCPhysicsBase CThingCreatureBase CWorld |
| 0x009533E0 | CCharString CCombatActionBase CCreatureAction_DragonTakeOffIntoFlying CRetailVector CSoundPair | none |
| 0x009534D0 | CCombatActionBase CCreatureAction_DragonHoverInto CSoundPair CThingCreatureBase | none |
| 0x00953530 | CCombatActionBase CCreatureAction_DragonHoverOutOf CSoundPair CThingCreatureBase | none |
| 0x00953980 | CCombatActionBase CCreatureAction_DragonHoverInto | none |
| 0x0095CA00 | CCombatActionBase CCreatureAction_WaspQueenPrimaryAttack CSoundPair CThingCreatureBase | none |
| 0x0095CAC0 | CCombatActionBase CCreatureAction_WaspQueenLashOutAttack CSoundPair CThingCreatureBase | none |
| 0x0096BF10 | CBaseObject CCombatActionBase CCreatureActionBase CCreatureAction_WhisperSommersaultForward CSoundPair CThing CThingCreatureBase | none |
| 0x0096BF90 | CBaseObject CCombatActionBase CCreatureActionBase CCreatureAction_WhisperSommersaultBackward CSoundPair CThing CThingCreatureBase | none |
| 0x0096C0A0 | CCombatActionBase CCreatureAction_WhisperSommersaultForward | none |
| 0x0096C0C0 | CCombatActionBase CCreatureAction_WhisperSommersaultBackward | none |
| 0x0096C6E0 | CCombatActionBase CCreatureAction_ThunderLightningStorm CSoundPair CThingCreatureBase | none |
| 0x0096C760 | CCombatActionBase CCreatureAction_ThunderLightningStorm | none |
| 0x009771F0 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_JackDeathInto CSoundPair CThing CThingCreatureBase | none |
| 0x00977290 | CCharString CCombatActionBase CCreatureAction_JackFloatUp CSoundPair | none |
| 0x00977320 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_JackFall CSoundPair CThing CThingCreatureBase | none |
| 0x009774A0 | CCombatActionBase CCreatureAction_JackDeathInto | none |
| 0x009774C0 | CCombatActionBase CCreatureAction_JackFloatUp | none |
| 0x009774E0 | CCombatActionBase CCreatureAction_JackFall | none |
| 0x0097B620 | CCombatActionBase CCreatureAction_JumpOutFromCover | none |
| 0x0097CF30 | CCombatActionBase CCreatureAction_VillagerAttack CSoundPair CThingCreatureBase | none |
| 0x0097CFF0 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_VillagerAdvance CSoundPair CThing CThingCreatureBase | none |
| 0x0097D050 | CBaseObject CCharString CCombatActionBase CCreatureActionBase CCreatureAction_VillagerBackOff CSoundPair CThing CThingCreatureBase | none |
| 0x0097D150 | CCombatActionBase CCreatureAction_VillagerAdvance | none |
| 0x0097D170 | CCombatActionBase CCreatureAction_VillagerBackOff | none |

**Two constructors change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 1c90ef17bf):**

| Address | Constructor of | Its object in FableWin.pdb | Object of the class's Initialise | File that includes it now |
|---|---|---|---|---|
| 0x00953530 | CCreatureAction_DragonHoverOutOf | ai_state_group_dragon | combat_action_dragon | 0x009539A0, the deleting destructor of the class |
| 0x00907FB0 | CCreatureAction_TrollWhackGroundBase | combat_sequence_troll | combat_action_troll | 0x00908000, the constructor of CCreatureAction_TrollAngryGroundPound |

The constructor, the copy constructor, the deleting destructor and Clone of these classes stand in the object of the code that uses them, and Initialise in the object of the class. So the constructor was written in the class, not in the class's own source file. CCreatureAction_TrollWhackGroundBase has two constructors in FableWin.pdb, with and without a target. 0x00907FB0 takes two arguments (`ret 8`) and calls the base constructor with a target, 0x00857F30, so it is the one with a target; 0x00907F50 calls 0x00858030 and is the other. The bodies expanded in 0x00908000 and 0x009080B0 call 0x00857F30 with the creature and the target, so they are the same form. At HEAD each name was defined twice: strongly by its own row, and as a pick-any copy by the rows that expand it. Now each is a thin row of a file whose object makes the function with Fable.exe's bytes.

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_CastWillHarvestSoulSpell.h
- engine/CCreatureAction_DragonFireBeamOutOf.h
- engine/CCreatureAction_DragonHoverInto.h
- engine/CCreatureAction_JackGetUp.h
- engine/CCreatureAction_TrollVulnerableInto.h
- engine/CCreatureAction_TrollVulnerableOutOf.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureAction_CastDivineWrathSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTDIVINEWRATHSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BD110 |
| engine/CCreatureAction_CastPhysicalShieldSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTPHYSICALSHIELDSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB670 |
| engine/CCreatureAction_CastStrengthBerserk.h | FABLE_RETAIL_CCREATUREACTION_CASTSTRENGTHBERSERK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E6880 |
| engine/CCreatureAction_CastUnholyPowerSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTUNHOLYPOWERSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BD280 |
| engine/CCreatureAction_CastWillSummonSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTWILLSUMMONSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BC660 |
| engine/CCreatureAction_DragonRearUpOutOf.h | FABLE_RETAIL_CCREATUREACTION_DRAGONREARUPOUTOF_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008F5020 |
| engine/CCreatureAction_DragonStrafeOutOf.h | FABLE_RETAIL_CCREATUREACTION_DRAGONSTRAFEOUTOF_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E4AD0 |
| engine/CCreatureAction_DragonTakeOffIntoFlying.h | FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00951B20 0x009533E0 |
| engine/CCreatureAction_DragonTakeOffIntoFlying.h | FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_TYPED_MEMBERS | the members with the types of Ego_r.pdb in place of byte arrays | 0x00951B20 0x009533E0 |
| engine/CCreatureAction_FinishDrainLifeSpell.h | FABLE_RETAIL_CCREATUREACTION_FINISHDRAINLIFESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BBC60 |
| engine/CCreatureAction_FinishGhostSwordSpell.h | FABLE_RETAIL_CCREATUREACTION_FINISHGHOSTSWORDSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BC060 |
| engine/CCreatureAction_FinishWillTurncoatSpell.h | FABLE_RETAIL_CCREATUREACTION_FINISHWILLTURNCOATSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BBAB0 |
| engine/CCreatureAction_GoUnderground.h | FABLE_RETAIL_CCREATUREACTION_GOUNDERGROUND_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008B8110 |
| engine/CCreatureAction_IceTrollIcicleAssaultInto.h | FABLE_RETAIL_CCREATUREACTION_ICETROLLICICLEASSAULTINTO_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00962990 |
| engine/CCreatureAction_InterruptableMidAttackAutoTurn.h | FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0087E690 |
| engine/CCreatureAction_InterruptableMidAttackAutoTurn.h | FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_TYPED_MEMBERS | the members with the types of Ego_r.pdb in place of byte arrays | 0x0087E690 |
| engine/CCreatureAction_JackDeathInto.h | FABLE_RETAIL_CCREATUREACTION_JACKDEATHINTO_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x009771F0 |
| engine/CCreatureAction_JackFall.h | FABLE_RETAIL_CCREATUREACTION_JACKFALL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00977320 |
| engine/CCreatureAction_JackFloatUp.h | FABLE_RETAIL_CCREATUREACTION_JACKFLOATUP_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00977290 |
| engine/CCreatureAction_JumpOutFromCover.h | FABLE_RETAIL_CCREATUREACTION_JUMPOUTFROMCOVER_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0097B620 |
| engine/CCreatureAction_NymphIdleAfterShot.h | FABLE_RETAIL_CCREATUREACTION_NYMPHIDLEAFTERSHOT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CA700 |
| engine/CCreatureAction_NymphShot.h | FABLE_RETAIL_CCREATUREACTION_NYMPHSHOT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CA680 |
| engine/CCreatureAction_NymphSummonInto.h | FABLE_RETAIL_CCREATUREACTION_NYMPHSUMMONINTO_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CA5A0 |
| engine/CCreatureAction_ReleaseDivineWrathSpell.h | FABLE_RETAIL_CCREATUREACTION_RELEASEDIVINEWRATHSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BD1C0 |
| engine/CCreatureAction_ReleasePhysicalShieldSpell.h | FABLE_RETAIL_CCREATUREACTION_RELEASEPHYSICALSHIELDSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB830 |
| engine/CCreatureAction_ReleaseStrengthBerserk.h | FABLE_RETAIL_CCREATUREACTION_RELEASESTRENGTHBERSERK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E68E0 |
| engine/CCreatureAction_ReleaseTimeSpell.h | FABLE_RETAIL_CCREATUREACTION_RELEASETIMESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CDFF0 |
| engine/CCreatureAction_ReleaseUnholyPowerSpell.h | FABLE_RETAIL_CCREATUREACTION_RELEASEUNHOLYPOWERSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BD330 |
| engine/CCreatureAction_ReleaseWillEnflameSpell.h | FABLE_RETAIL_CCREATUREACTION_RELEASEWILLENFLAMESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB610 |
| engine/CCreatureAction_ReleaseWillSummonSpell.h | FABLE_RETAIL_CCREATUREACTION_RELEASEWILLSUMMONSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BC730 |
| engine/CCreatureAction_RemovePhysicalShieldSpell.h | FABLE_RETAIL_CCREATUREACTION_REMOVEPHYSICALSHIELDSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB890 |
| engine/CCreatureAction_ScorpionChargeInto.h | FABLE_RETAIL_VT_CCREATUREACTION_SCORPIONCHARGEINTO | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008C4E20 |
| engine/CCreatureAction_ScorpionRecover.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONRECOVER_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C3EE0 0x008E4770 |
| engine/CCreatureAction_StartBlocking.h | FABLE_RETAIL_CCREATUREACTION_STARTBLOCKING_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00855BE0 |
| engine/CCreatureAction_TeleportIn.h | FABLE_RETAIL_CCREATUREACTION_TELEPORTIN_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BD040 |
| engine/CCreatureAction_ThunderLightningStorm.h | FABLE_RETAIL_CCREATUREACTION_THUNDERLIGHTNINGSTORM_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0096C6E0 |
| engine/CCreatureAction_TrollGroundPound.h | FABLE_RETAIL_VT_CCREATUREACTION_TROLLGROUNDPOUND | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x0094E5F0 |
| engine/CCreatureAction_TrollWhackGroundBase.h | FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00907F50 |
| engine/CCreatureAction_UndeadReturnToEarth.h | FABLE_RETAIL_CCREATUREACTION_UNDEADRETURNTOEARTH_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008EC6A0 |
| engine/CCreatureAction_WaspQueenDiveAttack.h | FABLE_RETAIL_CCREATUREACTION_WASPQUEENDIVEATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C5410 |
| engine/CCreatureAction_WaspQueenPrimaryAttack.h | FABLE_RETAIL_CCREATUREACTION_WASPQUEENPRIMARYATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0095CA00 |
| engine/CCreatureAction_WhisperSommersaultBackward.h | FABLE_RETAIL_VT_CCREATUREACTION_WHISPERSOMMERSAULTBACKWARD | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x0096BF90 |
| engine/CCreatureAction_WhisperSommersaultForward.h | FABLE_RETAIL_VT_CCREATUREACTION_WHISPERSOMMERSAULTFORWARD | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x0096BF10 |

**Two comment ends corrected.** engine/CCreatureAction_BanditKingLunge.h (IsToCauseRecoil) and engine/CCreatureAction_BriarRoseShotFarInto.h (IsToFaceTarget) said "FableWin.pdb only", which C_ACTION_6 brought in; Ego_r.pdb has both functions too, so the comment ends go, without a change of the line count.

**Right name against the old home name.** The rows with a target call the constructor of CCombatActionBase 0x00857F30 by its PDB name `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`. The home still has an old name; C_SIG_4 gives it this one.

**Three landed rows run with the kit.** 0x008C5C60, 0x008E6E50 and 0x00962A10 are thin rows of three files that the kit changes (0x008C4E20, 0x008E68E0, 0x00962990). Their own texts stay as they are, and their functions keep Fable.exe's bytes. So the checks below count 83 rows, not 80.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00855BE0, 0x0087E690, 0x008B8110, 0x008B8190, 0x008BB610, 0x008BB670, 0x008BB830, 0x008BB890, 0x008BBAB0, 0x008BBC60, 0x008BC060, 0x008BC0C0, 0x008BC660, 0x008BC730, 0x008BD040, 0x008BD110, 0x008BD1C0, 0x008BD280, 0x008BD330, 0x008C3810, 0x008C4E20, 0x008C5410, 0x008CA5A0, 0x008CA680, 0x008CA700, 0x008CDFF0, 0x008E4420, 0x008E4490, 0x008E4560, 0x008E4770, 0x008E4A60, 0x008E4AD0, 0x008E6880, 0x008E68E0, 0x008EC6A0, 0x008F5020, 0x00907320, 0x009073A0, 0x00907440, 0x009074C0, 0x00907F50, 0x00907FB0, 0x0094E5F0, 0x009533E0, 0x009534D0, 0x00953530, 0x0095CA00, 0x0095CAC0, 0x00962990, 0x0096BF10, 0x0096BF90, 0x0096C6E0, 0x009771F0, 0x00977290, 0x00977320, 0x0097B620, 0x0097CF30, 0x0097CFF0, 0x0097D050.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006F0810: 0x00762440, 0x00762AB0, 0x00762E10, 0x00953BC0, 0x00B12EF0, 0x00B21630, 0x00BD8B30; 0x00857520: 0x008F2AE0; 0x01237F1C: 32 rows.
- 0x0094E5F0, the constructor of CCreatureAction_TrollGroundPound, keeps its name. 0x009624D0 calls it by a made-up one, `??0CCombatAction_StabThing@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z`, as at HEAD. That row waits for a name kit.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_3, C_ACTION_5, C_ACTION_6, C_ACTION_8 to C_ACTION_11, C_JACKRUSH_1, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 83.
- Behaviour tests (`logs/kit_tests.log`): 83 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 83 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_7: 415 references, 0 BAD, 0 BAD VALUE, 21 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_7: 83 rows read, 42 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 83 row objects, 0 clashes; 56 new self names, 23 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_7 renamed homes 56 call sites 40 groups to look at 2 (read by hand, both calls of 0x0094E5F0: 0x009624D0 calls it by the name of another class, see section 3; the call at 0x0094DD60 is in a function behind 0x0094DC40 that has no row).
- Local classes (`local_models.py`): 80 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 617 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 21 homes, 0x008B8740, 0x008BDFA0, 0x008C3AF0, 0x008C5CF0, 0x008CAA00, 0x008CAA20, 0x008E4DA0, 0x008E4DC0, 0x00907590, 0x00907FB0, 0x0094E660, 0x00953530, 0x00953980, 0x0096C0A0, 0x0096C0C0, 0x0096C760, 0x009774A0, 0x009774C0, 0x009774E0, 0x0097D150, 0x0097D170, go from strong to pick-any: 19 deleting destructors, 2 with the reason in HOME_CHANGE.tsv (0x00907FB0, 0x00953530).
- Full gate, all steps, on this stage: GATES_PASS on 1de6ee7892 (`logs/land_check.log`).

## Landing

- Queue subject: land: 59 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 22 functions of the tables get their real names. No function changes.
