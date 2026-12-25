# C_MODETAB_2: 43 class tables of the creature modes get their whole list of functions, second part

Account C link-first kit, from A's list of wrong and short class tables (group MODE). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

110 rows. 52 functions take another name; the others keep theirs and only call by better names. Shared headers: 10 edited, 8 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in KIT.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00662020 | `unsigned int Getter_FieldE0_FC(Getter_FieldE0_FC_OuterOverlay const *)` | `long CThingCreatureBase::GetStunnedParticleIndex(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073DA30 | `void * CModeOutOfActionBase_scalar_deleting_destructor(CModeOutOfActionBase *, int, uns...` | `void * NCreatureMode::CModeOutOfActionBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073E3E0 | `void * CModeStandFront_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeStandFront::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073E4D0 | `void * CModeStandLeft_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeStandLeft::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073E5C0 | `void * CModeStandRight_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeStandRight::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073EBC0 | `void * CModeBasic::ScalarDeletingDestructor(unsigned int)` | `void * NCreatureMode::CModeBasic::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F210 | `void * CModeAttracted_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeAttracted::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F3B0 | `void * CModeCheering_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeCheering::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073F7C0 | `void * CModeCook_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeCook::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073FB00 | `void * CModeUnderwater_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeUnderwater::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740220 | `void * CModeStunned_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeStunned::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740310 | `void * CModeDazed_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDazed::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740400 | `void * CModeJackOfBladesFloat_scalar_deleting_destructor(CModeJackOfBladesFloat *, int,...` | `void * NCreatureMode::CModeJackOfBladesFloat::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740520 | `void * CModeJackOfBladesScream_scalar_deleting_destructor(CModeJackOfBladesScream *, in...` | `void * NCreatureMode::CModeJackOfBladesScream::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007409C0 | `CModeBerserk::CModeBerserk(CThing *)` | `NCreatureMode::CModeBerserk::CModeBerserk(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740A60 | `void * CModeBerserk_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeBerserk::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00740E70 | `void * CModeEatingAtTable_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeEatingAtTable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007411B0 | `void * CModeDrunk_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDrunk::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741560 | `void * CModeRollAround_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeRollAround::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741700 | `void * CModeSummonerDie_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSummonerDie::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741980 | `void * CModeDragonLanded_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDragonLanded::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741A60 | `void * CModeDragonGetHit_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDragonGetHit::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741B30 | `void * CModeDragonRearUp_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDragonRearUp::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00741C10 | `void * CModeDragonHover_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDragonHover::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00742A80 | `CModeBerserk * CModeBerserk_Alloc(CThing *)` | `CTCCreatureModeManager::CModeBase * NCreatureMode::CModeBerserk::Alloc(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00743100 | `void * CModeBriarRoseConcentrate_scalar_deleting_destructor(CModeBriarRoseConcentrate *...` | `void * NCreatureMode::CModeBriarRoseConcentrate::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00743510 | `void * CModeGuildmasterPowerUpHeal_scalar_deleting_destructor(CModeGuildmasterPowerUpHe...` | `void * NCreatureMode::CModeGuildmasterPowerUpHeal::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007435E0 | `void * CModeGuildmasterPowerUpShield_scalar_deleting_destructor(CModeGuildmasterPowerUp...` | `void * NCreatureMode::CModeGuildmasterPowerUpShield::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007436B0 | `void * CModeGuildmasterPowerUpSpeed_scalar_deleting_destructor(CModeGuildmasterPowerUpS...` | `void * NCreatureMode::CModeGuildmasterPowerUpSpeed::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00743FC0 | `void * CModeIceTrollGroundSmashIcicleAssault_scalar_deleting_destructor(CModeIceTrollGr...` | `void * NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0084B820 | `void * CModeSleepBed_scalar_deleting_destructor(NCreatureMode::CModeSleepBed *, int, un...` | `void * NCreatureMode::CModeSleepBed::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C36B0 | `void * CModeBriarRoseTeleportInvulnerable_scalar_deleting_destructor(CModeBriarRoseTele...` | `void * NCreatureMode::CModeBriarRoseTeleportInvulnerable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6650 | `long NCreatureMode::CModeDazed::GetOutOfActionRecoveryFrames(void)` | `long NCreatureMode::CModeDazed::GetParticleEffectIndex(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6660 | `float NCreatureMode::CModeDazed::GetOutOfActionTimeSeconds(void)` | `float NCreatureMode::CModeDazed::GetModeDurationSeconds(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6670 | `long NCreatureMode::CModeStunned::GetOutOfActionRecoveryFrames(void)` | `long NCreatureMode::CModeStunned::GetParticleEffectIndex(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6680 | `float NCreatureMode::CModeStunned::GetOutOfActionTimeSeconds(void)` | `float NCreatureMode::CModeStunned::GetModeDurationSeconds(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6A10 | `void CModeDragonRearUp::OnDeactivate(void)` | `void NCreatureMode::CModeDragonRearUp::OnDeactivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D6A30 | `@FableDestValV_008d6a30@4` | `void NCreatureMode::CModeDragonHover::OnActivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D77A0 | `void CModeJackOfBladesScream::FrameUpdate(void)` | `void NCreatureMode::CModeJackOfBladesScream::FrameUpdate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D9530 | `void CModeBerserk::FrameUpdate(void)` | `void NCreatureMode::CModeBerserk::FrameUpdate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D9740 | `void CModeJackOfBladesFloat::OnActivate(void)` | `void NCreatureMode::CModeJackOfBladesFloat::OnActivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E3570 | `void * CModeSitBase::ScalarDeletingDestructor(unsigned int)` | `void * NCreatureMode::CModeSitBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E3660 | `void * CModeCreatureIsProjectile_CompositeScalarDeletingDestructor(void *, int, unsigne...` | `void * NCreatureMode::CModeCreatureIsProjectile::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E37A0 | `void * CModeScorpionKingTailPlunge_scalar_deleting_destructor(CModeScorpionKingTailPlun...` | `void * NCreatureMode::CModeScorpionKingTailPlunge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E3820 | `void * CModeScorpionKingExhausted_CompositeScalarDeletingDestructor(void *, int, unsign...` | `void * NCreatureMode::CModeScorpionKingExhausted::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E3860 | `void * CModeDragonFireBeam_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeDragonFireBeam::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E3A00 | `void * CModeScorpionKingVulnerable_scalar_deleting_destructor(CModeScorpionKingVulnerab...` | `void * NCreatureMode::CModeScorpionKingVulnerable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E7A00 | `void NCreatureMode::CModeBriarRoseTeleportInvulnerable::OnActivate(void)` | `void NCreatureMode::CModeBriarRoseTeleportInvulnerable::OnActivate(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009108E0 | `void * CModeSitChairStudious_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSitChairStudious::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00938180 | `void * CModeSitChairBored_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSitChairBored::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00938250 | `void * CModeSitChairSleeping_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSitChairSleeping::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0094B5D0 | `void * CModeSitTavernStool_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureMode::CModeSitTavernStool::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x005DA7F0 | `EWeaponClass CTCWeapon::GetWeaponClass(void) const` | 0x008D9530 |
| 0x006A1440 | `CThing * CTCCarrying::GetThingInPrimarySlot(void) const` | 0x008D9530 |
| 0x00739DB0 | `CAnimFilterOfGroup::~CAnimFilterOfGroup(void)` | 18 rows |
| 0x00739DD0 | `CAnimFilterOf2Groups::~CAnimFilterOf2Groups(void)` | 0x00938180, 0x00938250 |
| 0x00739E20 | `CTCCreatureModeManager::CModeBase::~CModeBase(void)` | 0x0073EBC0 |
| 0x0073AC50 | `void CTCCreatureModeManager::CModeBase::FrameUpdate(void)` | 0x008D6620, 0x008D9530 |
| 0x00740420 | `NCreatureMode::CModeJackOfBladesFloat::~CModeJackOfBladesFloat(void)` | 0x00740400 |
| 0x00740540 | `NCreatureMode::CModeJackOfBladesScream::~CModeJackOfBladesScream(void)` | 0x00740520 |
| 0x00743120 | `NCreatureMode::CModeBriarRoseConcentrate::~CModeBriarRoseConcentrate(void)` | 0x00743100 |
| 0x00743530 | `NCreatureMode::CModeGuildmasterPowerUpHeal::~CModeGuildmasterPowerUpHeal(void)` | 0x00743510 |
| 0x00743600 | `NCreatureMode::CModeGuildmasterPowerUpShield::~CModeGuildmasterPowerUpShield(void)` | 0x007435E0 |
| 0x007436D0 | `NCreatureMode::CModeGuildmasterPowerUpSpeed::~CModeGuildmasterPowerUpSpeed(void)` | 0x007436B0 |
| 0x00743FE0 | `NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::~CModeIceTrollGroundSmashIcicleAssault(void)` | 0x00743FC0 |
| 0x007E4330 | `void CTCWillResponse::SetThingIsEpicSpellable(CThing *, bool)` | 0x008D6A30 |
| 0x00861D00 | `void CModeStandBase::OnDeactivate(void)` | 0x008D6A10 |
| 0x00861E00 | `CModeStandBase::CModeStandBase(CThing &)` | 15 rows |
| 0x008621A0 | `void CModeStandBase::OnActivate(void)` | 0x008D7510 |
| 0x008C36D0 | `NCreatureMode::CModeBriarRoseTeleportInvulnerable::~CModeBriarRoseTeleportInvulnerable(void)` | 0x008C36B0 |
| 0x008D71D0 | `NCreatureMode::CModeSitBase::~CModeSitBase(void)` | 0x008E3570 |
| 0x008D7580 | `NCreatureMode::CModeOutOfActionBase::~CModeOutOfActionBase(void)` | 0x0073DA30 |
| 0x008E37C0 | `NCreatureMode::CModeScorpionKingTailPlunge::~CModeScorpionKingTailPlunge(void)` | 0x008E37A0 |
| 0x008E3A20 | `NCreatureMode::CModeScorpionKingVulnerable::~CModeScorpionKingVulnerable(void)` | 0x008E3A00 |
| 0x0122FFCC | `const CAnimFilterBase::`vftable'` | 0x008D86E0 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x00740450, 0x008D7510, 0x008D8120, 0x008D81F0, 0x008D8330, 0x008D8580, 0x008E78C0, 0x0096DD10 |
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x008D8120, 0x008D81F0, 0x008E78C0 |
| 0x012673CC | `const CTCCreatureModeManager::CModeBase::`vftable'` | 0x007420E0, 0x0084B840, 0x008D71D0 |
| 0x01267F00 | `const NCreatureMode::CModeBerserk::`vftable'` | 0x007409C0 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 34 rows |

**Not a plain rename.** The rows below wrote class tables that were too short: the local class, or the switches of the shared headers, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. C_MODETAB_1 has the other 33 tables of the group.

**The kit has three parts:**

1. the class tables of the modes and the functions that stand in them under a wrong name,
2. the 38 deleting destructors in slot 0 of these tables,
3. one more mode, CModeBerserk, with its four rows.

**No row outside the kit holds one of these 43 tables short.** Twenty rows outside the kit hold one. They were compiled with the headers of this kit; the mode's table there has all slots of Fable.exe, with the right functions. Twelve hold the table of a single mode: 0x00740420 0x00741390 0x00743FE0 0x008D7CA0 0x008D7CD0 0x008DB030 0x008DB0E0 0x008DB190 0x008E31A0 0x008E37C0 0x008E3A20 0x008D8620. Eight, landed with C_MODETAB_1 or before, hold the table of CModeBase (0x012673CC): 0x00739E20 0x0073A5D0 0x0073EAC0 0x00741D60 0x00742FD0 0x00743000 0x00743780 0x00743D40. The list comes from a search for the 43 addresses in the code of Fable.exe, and from the objects that make a table without storing it.

**Part 1: tables, slots before and after** (the table of part 3 is in the list too). The length was read in Fable.exe, up to the next word that is no code address: 12 slots, and 16 for the modes that put a creature out of action.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|
| 0x012673CC | CModeBase | 12 | 1, 2,12 | 12 | 0 | 0x00739EE0 0x007420E0 0x00848DB0 0x0084B7C0 0x0084B820 0x0084B840 0x008D71D0 0x008E3570 |
| 0x0126743C | CModeOutOfActionBase | 16 | 1 | 16 | 0 | 0x0073DA30 0x00740160 0x00740220 0x00740250 0x00740310 0x008D7580 |
| 0x012674AC | CModeStandFront | 12 | 1 | 12 | 0 | 0x0073E320 0x0073E3E0 |
| 0x012674F4 | CModeStandLeft | 12 | 1 | 12 | 0 | 0x0073E410 0x0073E4D0 |
| 0x01267534 | CModeStandRight | 12 | 1 | 12 | 0 | 0x0073E500 0x0073E5C0 |
| 0x012675BC | CModeBasic | 12 | 2 | 12 | 0 | 0x0073EBC0 0x00742460 |
| 0x01267758 | CModeAttracted | 12 | 1 | 12 | 0 | 0x0073F170 0x0073F210 |
| 0x012677CC | CModeCheering | 12 | 1 | 12 | 0 | 0x0073F310 0x0073F3B0 |
| 0x01267908 | CModeCook | 12 | 1 | 12 | 0 | 0x0073F720 0x0073F7C0 |
| 0x01267A14 | CModeUnderwater | 12 | 1 | 12 | 0 | 0x0073FA60 0x0073FB00 |
| 0x01267B74 | CModeSitChair | 12 | 1 | 12 | 0 | 0x0073FEA0 |
| 0x01267C74 | CModeStunned | 16 | 1 | 16 | 0 | 0x00740160 0x00740220 |
| 0x01267CC4 | CModeDazed | 16 | 1 | 16 | 0 | 0x00740250 0x00740310 |
| 0x01267D10 | CModeJackOfBladesFloat | 12 | 1,12 | 12 | 0 | 0x00740340 0x00740400 |
| 0x01267D5C | CModeJackOfBladesScream | 12 | 1 | 12 | 0 | 0x00740450 0x00740520 |
| 0x01267F00 | CModeBerserk | 12 | 1 | 12 | 0 | 0x007409C0 0x00740A60 |
| 0x01268064 | CModeEatingAtTable | 12 | 1 | 12 | 0 | 0x00740DD0 0x00740E70 |
| 0x0126816C | CModeDrunk | 12 | 1 | 12 | 0 | 0x00741110 0x007411B0 |
| 0x012681EC | CModeScreamerAggressive | 12 | 1,12 | 12 | 0 | 0x007412B0 0x0096DD10 |
| 0x01268270 | CModeRollAround | 12 | 1 | 12 | 0 | 0x007414C0 0x00741560 |
| 0x012682EC | CModeSummonerDie | 12 | 1 | 12 | 0 | 0x00741660 0x00741700 |
| 0x012683A8 | CModeDragonLanded | 12 | 1 | 12 | 0 | 0x007418D0 0x00741980 |
| 0x012683E4 | CModeDragonGetHit | 12 | 1 | 12 | 0 | 0x007419B0 0x00741A60 |
| 0x01268420 | CModeDragonRearUp | 12 | 1 | 12 | 0 | 0x00741A90 0x00741B30 0x008D84F0 |
| 0x0126845C | CModeDragonHover | 12 | 1 | 12 | 0 | 0x00741B60 0x00741C10 0x008D8580 |
| 0x01268548 | CModeBriarRoseConcentrate | 12 | 1 | 12 | 0 | 0x00741EE0 0x00743100 0x008E78C0 |
| 0x012685BC | CModeGuildmasterPowerUpHeal | 12 | 1,12 | 12 | 0 | 0x00742CE0 0x00743510 |
| 0x012685F0 | CModeGuildmasterPowerUpShield | 12 | 1,12 | 12 | 0 | 0x00742DA0 0x007435E0 |
| 0x01268624 | CModeGuildmasterPowerUpSpeed | 12 | 1,12 | 12 | 0 | 0x00742E60 0x007436B0 |
| 0x01268774 | CModeIceTrollGroundSmashIcicleAssault | 12 | 1,12 | 12 | 0 | 0x00743BE0 0x00743FC0 0x008C7C00 |
| 0x01275760 | CModeSleepBed | 12 | 2,12 | 12 | 0 | 0x00848DB0 0x0084B7C0 0x0084B820 |
| 0x01280228 | CModeBriarRoseTeleportInvulnerable | 12 | 1 | 12 | 0 | 0x008C35D0 0x008C36B0 |
| 0x0128026C | CModeBriarRoseTeleportIntangible | 12 | 1 | 12 | 0 | 0x008C3700 0x008C37C0 |
| 0x01285698 | CModeSitBase | 12 | 1,12 | 12 | 0 | 0x008D71D0 0x008E3570 |
| 0x01285728 | CModeCreatureIsProjectile | 12 | 1 | 12 | 0 | 0x008D7D60 0x008E3660 |
| 0x0128582C | CModeScorpionKingVulnerable | 12 | 1,12 | 12 | 0 | 0x008D8120 0x008E3A00 |
| 0x01285860 | CModeScorpionKingTailPlunge | 12 | 1,12 | 12 | 0 | 0x008D81F0 0x008E37A0 |
| 0x012858A0 | CModeScorpionKingExhausted | 12 | 1 | 12 | 0 | 0x008D82B0 0x008E3820 |
| 0x01285900 | CModeDragonFireBeam | 12 | 1,12 | 12 | 0 | 0x008D86E0 0x008E3860 |
| 0x0128F590 | CModeSitChairStudious | 12 | 1 | 12 | 0 | 0x00910830 0x009108E0 |
| 0x01292354 | CModeSitChairBored | 12 | 1 | 12 | 0 | 0x009380E0 0x00938180 |
| 0x01292398 | CModeSitChairSleeping | 12 | 1 | 12 | 0 | 0x009381B0 0x00938250 |
| 0x01292FF8 | CModeSitTavernStool | 12 | 1 | 12 | 0 | 0x0094B530 0x0094B5D0 |

0x012673CC is the table of the base class CTCCreatureModeManager::CModeBase. 0x008D71D0 wrote it as `CModeBase@NCreatureMode`, a scope that none of the three PDBs has. Its deleting destructor 0x00739EE0 keeps its landed name `??_GCModeBase@CTCCreatureModeManager@@UAEPAXI@Z` (FableWin.pdb).

**Part 2: 38 deleting destructors in slot 0 become thin rows.** Slot 0 of the other tables is the class's deleting destructor. These rows were landed as free functions with a made-up name (`..._CompositeScalarDeletingDestructor` or similar). The compiler writes such a function by itself beside the class table, so each row is now one `#include` of the file named below and has no code of its own. Each copy was compared with Fable.exe: same bytes, same callees. In Fable.exe slot 0 of the class table is the only reference to each of them, so no caller changes. C_MODEDEL_1 does the same for the tables of C_MODETAB_1.

| Row | Name | Included row |
|---|---|---|
| 0x0073DA30 | `??_GCModeOutOfActionBase@NCreatureMode@@UAEPAXI@Z` | 0x008D7580 |
| 0x0073E3E0 | `??_GCModeStandFront@NCreatureMode@@UAEPAXI@Z` | 0x0073E320 |
| 0x0073E4D0 | `??_GCModeStandLeft@NCreatureMode@@UAEPAXI@Z` | 0x0073E410 |
| 0x0073E5C0 | `??_GCModeStandRight@NCreatureMode@@UAEPAXI@Z` | 0x0073E500 |
| 0x0073EBC0 | `??_GCModeBasic@NCreatureMode@@UAEPAXI@Z` | 0x00742460 |
| 0x0073F210 | `??_GCModeAttracted@NCreatureMode@@UAEPAXI@Z` | 0x0073F170 |
| 0x0073F3B0 | `??_GCModeCheering@NCreatureMode@@UAEPAXI@Z` | 0x0073F310 |
| 0x0073F7C0 | `??_GCModeCook@NCreatureMode@@UAEPAXI@Z` | 0x0073F720 |
| 0x0073FB00 | `??_GCModeUnderwater@NCreatureMode@@UAEPAXI@Z` | 0x0073FA60 |
| 0x00740220 | `??_GCModeStunned@NCreatureMode@@UAEPAXI@Z` | 0x00740160 |
| 0x00740310 | `??_GCModeDazed@NCreatureMode@@UAEPAXI@Z` | 0x00740250 |
| 0x00740400 | `??_GCModeJackOfBladesFloat@NCreatureMode@@UAEPAXI@Z` | 0x00740340 |
| 0x00740520 | `??_GCModeJackOfBladesScream@NCreatureMode@@UAEPAXI@Z` | 0x00740450 |
| 0x00740E70 | `??_GCModeEatingAtTable@NCreatureMode@@UAEPAXI@Z` | 0x00740DD0 |
| 0x007411B0 | `??_GCModeDrunk@NCreatureMode@@UAEPAXI@Z` | 0x00741110 |
| 0x00741560 | `??_GCModeRollAround@NCreatureMode@@UAEPAXI@Z` | 0x007414C0 |
| 0x00741700 | `??_GCModeSummonerDie@NCreatureMode@@UAEPAXI@Z` | 0x00741660 |
| 0x00741980 | `??_GCModeDragonLanded@NCreatureMode@@UAEPAXI@Z` | 0x007418D0 |
| 0x00741A60 | `??_GCModeDragonGetHit@NCreatureMode@@UAEPAXI@Z` | 0x007419B0 |
| 0x00741B30 | `??_GCModeDragonRearUp@NCreatureMode@@UAEPAXI@Z` | 0x00741A90 |
| 0x00741C10 | `??_GCModeDragonHover@NCreatureMode@@UAEPAXI@Z` | 0x00741B60 |
| 0x00743100 | `??_GCModeBriarRoseConcentrate@NCreatureMode@@UAEPAXI@Z` | 0x00741EE0 |
| 0x00743510 | `??_GCModeGuildmasterPowerUpHeal@NCreatureMode@@UAEPAXI@Z` | 0x00742CE0 |
| 0x007435E0 | `??_GCModeGuildmasterPowerUpShield@NCreatureMode@@UAEPAXI@Z` | 0x00742DA0 |
| 0x007436B0 | `??_GCModeGuildmasterPowerUpSpeed@NCreatureMode@@UAEPAXI@Z` | 0x00742E60 |
| 0x00743FC0 | `??_GCModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UAEPAXI@Z` | 0x00743BE0 |
| 0x0084B820 | `??_GCModeSleepBed@NCreatureMode@@UAEPAXI@Z` | 0x0084B7C0 |
| 0x008C36B0 | `??_GCModeBriarRoseTeleportInvulnerable@NCreatureMode@@UAEPAXI@Z` | 0x008C35D0 |
| 0x008E3570 | `??_GCModeSitBase@NCreatureMode@@UAEPAXI@Z` | 0x008D71D0 |
| 0x008E3660 | `??_GCModeCreatureIsProjectile@NCreatureMode@@UAEPAXI@Z` | 0x008D7D60 |
| 0x008E37A0 | `??_GCModeScorpionKingTailPlunge@NCreatureMode@@UAEPAXI@Z` | 0x008D81F0 |
| 0x008E3820 | `??_GCModeScorpionKingExhausted@NCreatureMode@@UAEPAXI@Z` | 0x008D82B0 |
| 0x008E3860 | `??_GCModeDragonFireBeam@NCreatureMode@@UAEPAXI@Z` | 0x008D86E0 |
| 0x008E3A00 | `??_GCModeScorpionKingVulnerable@NCreatureMode@@UAEPAXI@Z` | 0x008D8120 |
| 0x009108E0 | `??_GCModeSitChairStudious@NCreatureMode@@UAEPAXI@Z` | 0x00910830 |
| 0x00938180 | `??_GCModeSitChairBored@NCreatureMode@@UAEPAXI@Z` | 0x009380E0 |
| 0x00938250 | `??_GCModeSitChairSleeping@NCreatureMode@@UAEPAXI@Z` | 0x009381B0 |
| 0x0094B5D0 | `??_GCModeSitTavernStool@NCreatureMode@@UAEPAXI@Z` | 0x0094B530 |

**Part 3: one more mode.** CModeBerserk (table 0x01267F00) stood in another group of A's list, because its landed names lack the namespace NCreatureMode. The constructor comes with its only caller (the Alloc function), with the deleting destructor, and with the function of the table that had a name without the namespace:

| Row | Name before | Name now |
|---|---|---|
| 0x007409C0 | `??0CModeBerserk@@QAE@PAVCThing@@@Z` | `??0CModeBerserk@NCreatureMode@@QAE@AAVCThing@@@Z` |
| 0x008D9530 | `?FrameUpdate@CModeBerserk@@QAEXXZ` | `?FrameUpdate@CModeBerserk@NCreatureMode@@UAEXXZ` |
| 0x00742A80 | `?CModeBerserk_Alloc@@YIPAUCModeBerserk@@PAVCThing@@@Z` | `?Alloc@CModeBerserk@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` |
| 0x00740A60 | `?CModeBerserk_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCModeBerserk@NCreatureMode@@UAEPAXI@Z` |

All four names are in the PDBs; for the deleting destructor that is Ego_r.pdb and FableWin.pdb. It is a thin row of the constructor, as in part 2. 0x008D9530 had local copies of the thing, its component map, the weapon and the mode; it uses the shared headers now. Its calls through slots 6 and 5 of the table are OnDeactivate() and OnActivate().

The made-up callee `DestructMember_00739db0` has one landed user left, 0x008E3610. It goes with C_MODETAB_3 (see the open points).

**The table of CModeSitChair** (0x01267B74, in 0x0073FEA0). At HEAD the row has a short table with a wrong slot 0, and the class table check skipped it, because it could not place the table. The check places it since 45d227843b: the table of the kit has the 12 slots of Fable.exe.

**Part 1: renamed homes.** Ten functions stand in these tables, or are called from them, under a wrong or made-up name. All ten new names are in all three PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008D9740 | `?OnActivate@CModeJackOfBladesFloat@@QAEXXZ` | `?OnActivate@CModeJackOfBladesFloat@NCreatureMode@@UAEXXZ` |
| 0x008D77A0 | `?FrameUpdate@CModeJackOfBladesScream@@QAEXXZ` | `?FrameUpdate@CModeJackOfBladesScream@NCreatureMode@@UAEXXZ` |
| 0x008D6A10 | `?OnDeactivate@CModeDragonRearUp@@QAEXXZ` | `?OnDeactivate@CModeDragonRearUp@NCreatureMode@@UAEXXZ` |
| 0x008D6A30 | `@FableDestValV_008d6a30@4` | `?OnActivate@CModeDragonHover@NCreatureMode@@UAEXXZ` |
| 0x008E7A00 | `?OnActivate@CModeBriarRoseTeleportInvulnerable@NCreatureMode@@QAEXXZ` | `?OnActivate@CModeBriarRoseTeleportInvulnerable@NCreatureMode@@UAEXXZ` |
| 0x00662020 | `?Getter_FieldE0_FC@@YIIPBUGetter_FieldE0_FC_OuterOverlay@@@Z` | `?GetStunnedParticleIndex@CThingCreatureBase@@QBEJXZ` |
| 0x008D6650 | `?GetOutOfActionRecoveryFrames@CModeDazed@NCreatureMode@@UAEJXZ` | `?GetParticleEffectIndex@CModeDazed@NCreatureMode@@EBEJXZ` |
| 0x008D6660 | `?GetOutOfActionTimeSeconds@CModeDazed@NCreatureMode@@UAEMXZ` | `?GetModeDurationSeconds@CModeDazed@NCreatureMode@@EBEMXZ` |
| 0x008D6670 | `?GetOutOfActionRecoveryFrames@CModeStunned@NCreatureMode@@UAEJXZ` | `?GetParticleEffectIndex@CModeStunned@NCreatureMode@@EBEJXZ` |
| 0x008D6680 | `?GetOutOfActionTimeSeconds@CModeStunned@NCreatureMode@@UAEMXZ` | `?GetModeDurationSeconds@CModeStunned@NCreatureMode@@EBEMXZ` |

- Slots 13 and 14 of the out-of-action modes were GetOutOfActionRecoveryFrames and GetOutOfActionTimeSeconds, names that none of the three PDBs has. OnActivate 0x008D7270 hands the result of slot 13 to CTCDParticleEmitter::Create as the effect index, and multiplies the result of slot 14 with the frame rate.
- 0x00662020 returns StunnedParticle of the creature definition. In the PDBs it stands right before GetStunnedHealthThreshold and GetStunnedTimeSeconds, which are 0x00662030 and 0x00662040 in Fable.exe. The PDBs also have GetDazedParticleIndex. The definition has one index only, so the two functions have the same bytes, and Fable.exe keeps one of them for both callers.

**Local classes replaced by shared headers.** The function rows 0x008D6620, 0x008D6A10, 0x008D6A30, 0x008D7370, 0x008D7430, 0x008D7510, 0x008D7580, 0x008D8330, 0x00662020 and the destructors 0x008D71D0, 0x007420E0 and 0x0084B840 wrote their own copies of CThing, the smart pointers and the mode classes. They use the shared ones now. The constructors do the same, except 0x008D82B0, 0x008D7D60 and 0x008C35D0: each is the only row that needs its class, which stays in the file with the whole list of functions.

**Destructors.** 0x007420E0 and 0x0084B840 had a written destructor and `__declspec(novtable)`. Fable.exe stores no table of the class itself there, as an implicit destructor does, so both classes have the implicit one now. A small unused function in each file makes the compiler emit it, as in the landed 0x0073EAC0. 0x00739EE0 and 0x008C37C0 come from the file of their class's constructor, whose object emits them.

In 0x008D7580 the compiler put the destructor into the deleting destructor of the class (93 bytes, as at HEAD). Fable.exe calls it there (0x0073DA30, 30 bytes); `#pragma auto_inline(off)` around the destructor gives that.

**Three homes change from strong to pick-any (HOME_CHANGE.tsv).** Account A agreed; the three are on their MAY list.

0x0073E9D0 `??0CAnimFilterOf2Groups@@QAE@ABVCCharString@@0@Z`. It is inline in the class. The constructors 0x0073FEA0, 0x009380E0 and 0x009381B0 have it expanded in place in Fable.exe, and nothing there calls the separate copy. FableWin.pdb has it in tc_creature_mode_manager.obj, while 0x009380E0 and 0x009381B0 stand in ai_state_group_uses_seat.obj (Ego_r.pdb and FableWin.pdb), so its body was visible in another object. The name is in FableWin.pdb and Ego_d.pdb. The three constructors held a pick-any copy at HEAD already. Its sister 0x0073E8F0 (CAnimFilterOfGroup) changed in the same way before.

The destructors 0x007420E0 `??1CModeStrafe@NCreatureMode@@UAE@XZ` and 0x0084B840 `??1CModeSleepBed@NCreatureMode@@UAE@XZ` are compiler-generated in Ego_r.pdb and FableWin.pdb and store only the table of the base class. They have the implicit form now, which the compiler makes pick-any, as 0x00742FD0, 0x00743000 and 0x0073A5D0 before.

**0x00743600, the destructor of CModeGuildmasterPowerUpShield,** wrote the constructor 0x00742DA0 out in its own file. With the constructor's PDB name there would be two strong definitions. The destructor is written by the compiler, and the constructor's object makes it (121 bytes, equal to Fable.exe), so the row is a thin row of 0x00742DA0 now.

**The deleting destructor of CAnimFilterBase** (0x0041CCE4, 29 bytes) is a size-optimised function in Fable.exe. The rows of this kit made a copy of 31 bytes, and their table 0x0122FFCC used it. They set FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 of engine/CAnimFilterBase.h now, as C_MODETAB_1 does. The copies are equal to 0x0041CCE4 now.

The same holds for the deleting destructor of CIntelligentPointer<CThingCreatureBase> (0x004D6915, 28 bytes). Eight rows made a copy of 30 bytes for the table 0x0123E7D8; they set the landed switch FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 of engine/CIntelligentPointer.h, and the copies are equal now.

**Five lines in `rebuild/oracles/nohome_copies.tsv` are not needed any more:** 0x00743510, 0x007435E0, 0x007436B0 (booked by E1_MODESTAND_1), 0x0084B820 and 0x008E3570 (booked by E2_MODES_1), because these rows are the homes now. A kit can only add lines to that list; they do no harm and can be deleted by hand after the landing.

**New headers** (one class each, used by more than one row): engine/CAnimFilterOf3Groups.h and engine/NCreatureMode_CMode….h for OutOfActionBase, DragonGetHit, DragonRearUp, JackOfBladesScream, ScorpionKingTailPlunge, SleepBed, Berserk.

**Edited headers** (switches off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAnimFilterOf2Groups.h | FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR | the constructor 0x0073E9D0 with its body in the class | 0x0073E9D0 0x0073FEA0 0x009380E0 0x009381B0 |
| engine/CAnimFilterOfGroup.h | FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR_CALLS_GETCRC | the inline constructor calls GetCRC of CCharString in place of holding its body | 0x0096DD10 |
| engine/CAnimFilterOfGroup.h | FABLE_RETAIL_CANIMFILTEROFGROUP_IMPLICIT_DTOR | no written destructor beside the constructor that is called out of line | 0x00848DB0 0x0084B7C0 |
| engine/CTCWillResponse.h | FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET | declares SetThingIsEpicSpellable 0x007E4330 | 0x008D6A30 |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDPARTICLEINDEX | declares GetStunnedParticleIndex 0x00662020 | 0x00662020 |
| engine/NCreatureMode_CModeBriarRoseTeleportIntangible.h | FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_VTABLE | declares slots 4 to 6 | 0x008C3700 |
| engine/NCreatureMode_CModeGuildmasterPowerUpHeal.h | FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS | slot 4, and the members of Ego_r.pdb (the class had none) | 0x00742CE0 |
| engine/NCreatureMode_CModeGuildmasterPowerUpShield.h | FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSPEED_IMPLICIT_DTOR | CModeGuildmasterPowerUpSpeed: slot 4, no written destructor | 0x00742E60 |
| engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h | FABLE_RETAIL_ICICLE_ASSAULT_VTABLE | declares slots 2, 4, 5, 11 and the constructor with two arguments | 0x00743BE0 0x008C7C00 |
| engine/NCreatureMode_CModeScreamerAggressive.h | FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_TARGET_CTOR | declares the constructor with two arguments | 0x0096DD10 |
| engine/NCreatureMode_CModeSitFloor.h | FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL_CTOR | CModeSitTavernStool: slot 4, Filter with its type, no written destructor | 0x0094B530 |

**Tests.** Two tests change, because each called the stand-in that its row had before. The test of 0x00662020 called `Getter_FieldE0_FC` on overlay types; it calls GetStunnedParticleIndex now and checks the same two values. The test of 0x008D6A30 called `FableDestValV_008d6a30`; it calls CModeDragonHover::OnActivate now and checks the same: one call of the stand mode's OnActivate, then one of SetThingIsEpicSpellable with `false` and the creature at +0x04. The other tests are unchanged.

**Table names that change in a row** (the rows named them otherwise before; the address is the same):

| Row | Table | Name before | Name now |
|---|---|---|---|
| 0x00740450 | 0x01238C6C | `??_7CIntelligentPointerThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x007409C0 | 0x01267F00 | `??_7CModeBerserk@@6B@` | `??_7CModeBerserk@NCreatureMode@@6B@` |
| 0x007420E0 | 0x012673CC | `??_7CModeBase@@6B@` | `??_7CModeBase@CTCCreatureModeManager@@6B@` |
| 0x0084B840 | 0x012673CC | `??_7CModeBase@@6B@` | `??_7CModeBase@CTCCreatureModeManager@@6B@` |
| 0x008D71D0 | 0x012673CC | `??_7CModeBase@NCreatureMode@@6B@` | `??_7CModeBase@CTCCreatureModeManager@@6B@` |
| 0x008D7510 | 0x01238C6C | `??_7CIntelligentPointer@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x008D8120 | 0x0123E7D8 | `??_7CIntelligentPointerCreature@@6B@` | `??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@` |
| 0x008D8120 | 0x01238C6C | `??_7CIntelligentPointerThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x008D81F0 | 0x0123E7D8 | `??_7CIntelligentPointerCreature@@6B@` | `??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@` |
| 0x008D81F0 | 0x01238C6C | `??_7CIntelligentPointerThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x008D8330 | 0x01238C6C | `??_7CIntelligentPointerThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x008D8580 | 0x01238C6C | `??_7CIntelligentPointer@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x008D86E0 | 0x0122FFCC | `??_7CAnimFilter@@6B@` | `??_7CAnimFilterBase@@6B@` |
| 0x008E78C0 | 0x0123E7D8 | `??_7CIntelligentPointerCreature@@6B@` | `??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@` |
| 0x008E78C0 | 0x01238C6C | `??_7CIntelligentPointerThing@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x0096DD10 | 0x01238C6C | `??_7CIntelligentPointer@@6B@` | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00739EE0, 0x0073E320, 0x0073E410, 0x0073E500, 0x0073E9D0, 0x0073F170, 0x0073F310, 0x0073F720, 0x0073FA60, 0x0073FEA0, 0x00740160, 0x00740250, 0x00740340, 0x00740450, 0x007409C0, 0x00740DD0, 0x00741110, 0x007412B0, 0x007414C0, 0x00741660, 0x007418D0, 0x007419B0, 0x00741A90, 0x00741B60, 0x00741EE0, 0x007420E0, 0x00742460, 0x00742CE0, 0x00742DA0, 0x00742E60, 0x00743600, 0x00743BE0, 0x00848DB0, 0x0084B7C0, 0x0084B840, 0x008C35D0, 0x008C3700, 0x008C37C0, 0x008C7C00, 0x008D71D0, 0x008D7370.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x005DA7F0.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x005DA7F0: 0x005DAB10; 0x00739DB0: 14 rows; 0x00739DD0: 0x0073FE70, 0x0073FF40; 0x00739E20: 0x0073EB70, 0x0073FE70, 0x00740140, 0x007408C0, 0x00740990, 0x00868100; 0x0073AC50: 19 rows; 0x00861E00: 0x008BD7F0, 0x008D7C20; 0x008621A0: 0x008D66E0, 0x008D6920, 0x008D6A50, 0x008D87C0, 0x008DAE10; 0x01238C6C: 44 rows; 0x0123E7D8: 35 rows; 0x0129AAF4: 38 rows.
- Left out: CModeCarryingWeaponStand (table 0x012856E4, 13 slots; 0x008D7C20 writes one) with its rows 0x008D7C20, 0x0073A0A0, 0x008E35F0 and 0x008E3610, and slot 0 of the table 0x01267400 of its base, 0x0073E5F0. In 0x008D7C20 the landed object has one symbol, the empty string, for two addresses of Fable.exe: 0x0122D70E at +0x11 and `?NullChar@CCharString@@1DB` 0x0129AAF4 at +0x4C. The owner allowed such a change on 2026-12-25 (TEXT_SITE.tsv); the five rows are the kit C_MODETAB_3.
- Left out: 0x0073D980, the constructor of NCreatureMode::CModeCarryingStandBase, is not landed. It stores the table 0x01267400 (at 0x0073D98D) and nothing calls it directly: 0x008D7C20 has it expanded in place. The table has 13 slots, slot 12 is _purecall.
- 6 rows outside the kit still make the 31-byte copy of the deleting destructor of CAnimFilterBase (0x0041CCE4 has 29 bytes) for slot 2 of the table 0x0122FFCC, as at HEAD: 0x00740420 0x00741390 0x00743FE0 0x008E31A0 0x008E37C0 0x008E3A20. The table itself has its three slots there. These rows belong to the work on that table.
- Left out: 0x0073FF40, the deleting destructor of CModeSitChair (slot 0 of 0x01267B74), keeps its landed text and name. The class table check could not place its table when this kit was built. It follows as a thin row in C_MODETAB_3.
- 0x00740420, 0x00743FE0 and 0x008E37C0, destructors outside the kit, each write out the constructor of their class a second time (0x00740340, 0x00743BE0 and 0x008D81F0), as at HEAD. They become thin rows like 0x00743600 in C_MODETAB_3.
- 0x008DE650 names slots 13 and 14 with the old names in one comment line. The row holds the table 0x0127851C, and its own kit changes the line.
- 0x008DB460, 0x008E1670 and 0x0080E400 call by the scope `CModeBase@NCreatureMode`. They follow in a later naming kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit. 110 rows change; the row's own function is byte-equal in all of them.
- Behaviour tests (`logs/kit_tests.log`): 113 of 113 pass, among them the three rows outside the kit whose bindings change. Two tests change, see "Tests".
- Class tables (gate step 6, run ahead on the built objects, with the check of 45d227843b): all 113 rows pass, 0 stop.
- Call targets: 851 references, 0 wrong. Row data: 113 rows, 0 differ.
- All 110 stage files were compiled again on the newer head a42286236a and each copy was read against Fable.exe: 369 used copies equal, 0 used copies different, 0 new copies different.
- Callers: 71 homes get a new name; all 30 calls of them in Fable.exe were looked up. No landed row outside the kit calls one by an old name.
- One copy has no home yet, so NOHOME_BOOK.tsv has a line for it: `??_GCModeSitChair@NCreatureMode@@UAEPAXI@Z` in 0x0073FEA0, equal to 0x0073FF40. The row 0x0073FF40 takes this name in C_MODETAB_3.
- Names against the PDB signatures (`pdb_sig_check.py`): 135 names, 0 with another signature. Each name was also compared with the function record of its PDB: 0 differences.
- Local classes (`local_models.py`): OK, 0 new models.
- Step 6b, run ahead of the gate: 113 row objects, 0 clashes, 0 outside copies that differ. Three homes go from strong to pick-any, all in HOME_CHANGE.tsv: 0x0073E9D0 and the implicit destructors 0x007420E0 and 0x0084B840.
- Three landed rows outside the kit include an edited header whose asserts moved by some lines: 0x0073EA00, 0x00739DD0 and 0x008C1F70. Compiled with the new headers, all three stay byte-equal.
- Three pairs stand at HEAD already and stay: 0x00743FC0 with 0x00743FE0, 0x00740400 with 0x00740420 and 0x008E37A0 with 0x008E37C0. In each the destructor's row writes the constructor a second time (see the open points).
- Pre-check with LAND_PRE=1 and the owner link of step 7b: passed (`logs/precheck.log`). Full gate: passed on 247bd5ee99 (`logs/land_check.log`), stage sha f9097b8d1a.

## Landing

- Queue subject: land: 43 more creature-mode class tables have their whole list of functions
- Body: The constructors of these modes wrote class tables with one to eleven functions where Fable.exe has twelve or sixteen. The shared mode headers now declare the whole list, and every row that holds one of the tables uses them. Ten functions of the tables, the deleting destructors and the rows of one more mode take their names from the PDBs. No function changes.
