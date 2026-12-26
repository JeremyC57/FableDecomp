# C_ACTION_10: 34 class tables of the creature actions get their whole list of functions, ninth part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

53 rows. 14 functions take another name; the others keep theirs and only call by better names. Shared headers: 30 edited, 3 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_10.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00855AF0 | `CCreatureAction_BlockBase::CCreatureAction_BlockBase(CThingCreatureBase *, CThing *, lo...` | `CCreatureAction_BlockBase::CCreatureAction_BlockBase(CThingCreatureBase &, CThingCreatureBase &, long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C9CC0 | `CCreatureAction_HobbeLungeAttack::CCreatureAction_HobbeLungeAttack(CThingCreatureBase *...` | `CCreatureAction_HobbeLungeAttack::CCreatureAction_HobbeLungeAttack(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CCBD0 | `CCreatureAction_BalverineDropInFromSky::CCreatureAction_BalverineDropInFromSky(CThingCr...` | `CCreatureAction_BalverineDropInFromSky::CCreatureAction_BalverineDropInFromSky(CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CCC10 | `CCreatureAction_BalverineDropInFromSky::CCreatureAction_BalverineDropInFromSky(CThingCr...` | `CCreatureAction_BalverineDropInFromSky::CCreatureAction_BalverineDropInFromSky(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CCCD0 | `CCreatureAction_BalverineBreakOffFromCombat::CCreatureAction_BalverineBreakOffFromComba...` | `CCreatureAction_BalverineBreakOffFromCombat::CCreatureAction_BalverineBreakOffFromCombat(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E45B0 | `CCreatureAction_ScorpionTailWithdraw::CCreatureAction_ScorpionTailWithdraw(CThingCreatu...` | `CCreatureAction_ScorpionTailWithdraw::CCreatureAction_ScorpionTailWithdraw(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E46D0 | `CCreatureAction_ScorpionSummon::CCreatureAction_ScorpionSummon(CThingCreatureBase *, CT...` | `CCreatureAction_ScorpionSummon::CCreatureAction_ScorpionSummon(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008E49C0 | `CCreatureAction_SnapDragonOutOf::CCreatureAction_SnapDragonOutOf(CThingCreatureBase *, ...` | `CCreatureAction_SnapDragonOutOf::CCreatureAction_SnapDragonOutOf(CThingCreatureBase &, CThing &)` | FableWin.pdb, Ego_d.pdb |
| 0x009082D0 | `CCreatureAction_TrollGetProjectile::CCreatureAction_TrollGetProjectile(CThingCreatureBa...` | `CCreatureAction_TrollGetProjectile::CCreatureAction_TrollGetProjectile(CThingCreatureBase &, CThingCreatureBase &)` | FableWin.pdb, Ego_d.pdb |
| 0x00968070 | `void * CCreatureAction_PutDownJug_scalar_deleting_destructor(CCreatureAction_PutDownJug...` | `void * CCreatureAction_PutDownJug::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0096C010 | `CCreatureAction_WhisperJumpIntoSky::CCreatureAction_WhisperJumpIntoSky(CThingCreatureBa...` | `CCreatureAction_WhisperJumpIntoSky::CCreatureAction_WhisperJumpIntoSky(CThingCreatureBase &, CThing &)` | FableWin.pdb, Ego_d.pdb |
| 0x00976F30 | `CCreatureAction_JackShotFloat::CCreatureAction_JackShotFloat(CThingCreatureBase *, CThi...` | `CCreatureAction_JackShotFloat::CCreatureAction_JackShotFloat(CThingCreatureBase &, CThingCreatureBase &, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0097C760 | `CCreatureAction_ScorpionUnblockableLeftTurnAttack::CCreatureAction_ScorpionUnblockableL...` | `CCreatureAction_ScorpionUnblockableLeftTurnAttack::CCreatureAction_ScorpionUnblockableLeftTurnAttack(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0097C830 | `CCreatureAction_ScorpionUnblockableRightTurnAttack::CCreatureAction_ScorpionUnblockable...` | `CCreatureAction_ScorpionUnblockableRightTurnAttack::CCreatureAction_ScorpionUnblockableRightTurnAttack(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00857E40 | `CCombatActionBase::CCombatActionBase(long)` | 0x008BFA40, 0x008BFB00, 0x008C9D20, 0x008CCC50, 0x008CCCB0, 0x008CCD10 |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 23 rows |
| 0x0125A858 | `const CIntelligentPointer<CThingObject>::`vftable'` | 0x00967A20 |
| 0x01276C2C | `const CCreatureAction_GetUpFromSitting::`vftable'` | 0x0093AFC0 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 53 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 34 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x01275F3C | CCreatureAction_BlockBase | 81 | 1 | 1 | 81 | 0x00855AF0 |
| 0x01276C2C | CCreatureAction_GetUpFromSitting | 81 | 2, 12, 13 | 1, 10, 13 | 81 | 0x00910570 0x00938A10 0x0093AFC0 |
| 0x0127F384 | CCreatureAction_GenericFireProjectileWeapon | 81 | 1 | 1 | 81 | 0x008BFA40 0x008BFA60 |
| 0x0127F614 | CCreatureAction_GenericAimProjectileWeapon | 81 | 1 | 1 | 81 | 0x008BFB00 0x008BFB20 |
| 0x01280D84 | CCreatureAction_WaspQueenDie | 82 | 70, 82 | 0, 31 | 82 | 0x008C5370 0x008C5B30 |
| 0x0128206C | CCreatureAction_HobbeLungeAttack | 81 | 1 | 1 | 81 | 0x008C9CC0 0x008C9D20 |
| 0x0128390C | CCreatureAction_BalverineDropInFromSky | 81 | 1 | 1 | 81 | 0x008CCBD0 0x008CCC10 |
| 0x01283A54 | CCreatureAction_BalverineLungeAttack | 82 | 1 | 1 | 82 | 0x008CCC50 |
| 0x01283BA4 | CCreatureAction_BalverineBreakOffFromCombat | 81 | 1 | 1 | 81 | 0x008CCCB0 0x008CCCD0 |
| 0x01283CEC | CCreatureAction_BalverineBreakOffFromCombatLong | 81 | 1 | 1 | 81 | 0x008CCD10 |
| 0x01284254 | CCreatureAction_CastAssassinRush | 81 | 1 | 1 | 81 | 0x008CE040 0x008CE100 0x008CE1B0 |
| 0x0128439C | CCreatureAction_CastBattleCharge | 81 | 1 | 1 | 81 | 0x008CE290 0x008CE2F0 0x008CE340 0x008CE3C0 |
| 0x01284664 | CCreatureAction_BattleChargeImpact | 81 | 1 | 1 | 81 | 0x008CE4B0 |
| 0x012847C4 | CCreatureAction_BattleChargeMiss | 81 | 1 | 1 | 81 | 0x008CE570 |
| 0x01284BDC | CCreatureAction_CastSkillMultiArrow | 81 | 1 | 1 | 81 | 0x008CE6F0 0x008CE900 |
| 0x01286334 | CCreatureAction_ScorpionTailWithdraw | 81 | 1 | 1 | 81 | 0x008E45B0 |
| 0x01286494 | CCreatureAction_ScorpionTailPlunge | 81 | 1 | 1 | 81 | 0x008E4640 |
| 0x012865DC | CCreatureAction_ScorpionSummon | 81 | 1 | 1 | 81 | 0x008E46D0 |
| 0x01286D94 | CCreatureAction_SnapDragonOutOf | 82 | 1 | 1 | 82 | 0x008E49C0 |
| 0x0128764C | CCreatureAction_CastStrengthMultiStrike | 81 | 1 | 1 | 81 | 0x008E6A70 |
| 0x0128868C | CCreatureAction_DragonRetreat | 81 | 1 | 1 | 81 | 0x008F4EF0 |
| 0x012887D4 | CCreatureAction_DragonSwoop | 81 | 1 | 1 | 81 | 0x008F4F40 |
| 0x0128E8E4 | CCreatureAction_TrollGetProjectile | 81 | 1 | 1 | 81 | 0x009082D0 |
| 0x01293404 | CCreatureAction_DragonRearUpFull | 81 | 1 | 1 | 81 | 0x00953120 |
| 0x0129354C | CCreatureAction_SnapDragon | 82 | 1 | 1 | 82 | 0x009531C0 |
| 0x0129369C | CCreatureAction_SnapDragonFast | 82 | 1 | 1 | 82 | 0x00953260 |
| 0x012937EC | CCreatureAction_DragonRoar | 81 | 1 | 1 | 81 | 0x00953300 |
| 0x01293934 | CCreatureAction_DragonLand | 81 | 1 | 1 | 81 | 0x00953370 |
| 0x0129519C | CCreatureAction_QueenHornetShootBabies | 81 | 1 | 1 | 81 | 0x0095CB80 |
| 0x012964DC | CCreatureAction_PutDownJug | 70 | 2 | 2 | 70 | 0x00967A20 0x00968070 |
| 0x012969E4 | CCreatureAction_WhisperJumpIntoSky | 81 | 1, 2 | 1, 2 | 81 | 0x0096AF60 0x0096C010 |
| 0x012978A4 | CCreatureAction_JackShotFloat | 81 | 1 | 1 | 81 | 0x00976F30 |
| 0x01298A04 | CCreatureAction_ScorpionUnblockableLeftTurnAttack | 82 | 1 | 1 | 82 | 0x0097C760 |
| 0x01298B6C | CCreatureAction_ScorpionUnblockableRightTurnAttack | 82 | 1 | 1 | 82 | 0x0097C830 |

**Renamed homes.** 14 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00855AF0 | `??0CCreatureAction_BlockBase@@QAE@PAVCThingCreatureBase@@PAVCThing@@JJ@Z` | `??0CCreatureAction_BlockBase@@QAE@AAVCThingCreatureBase@@0JJ@Z` |
| 0x008C9CC0 | `??0CCreatureAction_HobbeLungeAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_HobbeLungeAttack@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008CCBD0 | `??0CCreatureAction_BalverineDropInFromSky@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_BalverineDropInFromSky@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x008CCC10 | `??0CCreatureAction_BalverineDropInFromSky@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BalverineDropInFromSky@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x008CCCD0 | `??0CCreatureAction_BalverineBreakOffFromCombat@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BalverineBreakOffFromCombat@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008E45B0 | `??0CCreatureAction_ScorpionTailWithdraw@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionTailWithdraw@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008E46D0 | `??0CCreatureAction_ScorpionSummon@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionSummon@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008E49C0 | `??0CCreatureAction_SnapDragonOutOf@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_SnapDragonOutOf@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x009082D0 | `??0CCreatureAction_TrollGetProjectile@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_TrollGetProjectile@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x0096C010 | `??0CCreatureAction_WhisperJumpIntoSky@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_WhisperJumpIntoSky@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x00976F30 | `??0CCreatureAction_JackShotFloat@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_JackShotFloat@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@@Z` |
| 0x0097C760 | `??0CCreatureAction_ScorpionUnblockableLeftTurnAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionUnblockableLeftTurnAttack@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x0097C830 | `??0CCreatureAction_ScorpionUnblockableRightTurnAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionUnblockableRightTurnAttack@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x00968070 | `?CCreatureAction_PutDownJug_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_PutDownJug@@HI@Z` | `??_GCCreatureAction_PutDownJug@@UAEPAXI@Z` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00968070. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00855AF0 | C3DVector CCombatActionBase CCreatureAction_BlockBase CSoundPair | none |
| 0x008BFA40 | CBase_00857e40 CCreatureAction_GenericFireProjectileWeapon | none |
| 0x008BFA60 | CCombatActionBase CCreatureAction_GenericFireProjectileWeapon CSoundPair | none |
| 0x008BFB00 | CBase_00857e40 CCreatureAction_GenericAimProjectileWeapon | none |
| 0x008BFB20 | CCombatActionBase CCreatureAction_GenericAimProjectileWeapon CSoundPair | none |
| 0x008C5370 | CCreatureAction_WaspQueenDie | none |
| 0x008C5B30 | CCreatureAction_WaspQueenDie | none |
| 0x008C9CC0 | CCharString CCombatActionBase CCreatureAction_HobbeLungeAttack CSoundPair | none |
| 0x008C9D20 | CBase_00857e40 CCreatureAction_HobbeLungeAttack | none |
| 0x008CCBD0 | CCombatActionBase CCreatureAction_BalverineDropInFromSky CSoundPair | none |
| 0x008CCC10 | CCombatActionBase CCreatureAction_BalverineDropInFromSky CSoundPair | none |
| 0x008CCC50 | CBase_00857e40 CCreatureAction_BalverineLungeAttack | none |
| 0x008CCCB0 | CBase_00857e40 CCreatureAction_BalverineBreakOffFromCombat | none |
| 0x008CCCD0 | CCombatActionBase CCreatureAction_BalverineBreakOffFromCombat CSoundPair | none |
| 0x008CCD10 | CBase_00857e40 CCreatureAction_BalverineBreakOffFromCombatLong | none |
| 0x008CCD70 | CCreatureAction_BalverineLungeAttack | CBalverineBattleDef CCombatActionBase CCreatureActionBase CCreatureAction_BalverineCorneredJumpIntoSky CCreatureAction_BalverineDropInFromSky CCreaturePointer CDefBase CDefClassBase CDefPointer CModeIntangible CRightHandedSet CTCGraphicAppearance CTCParticleAttacher CTCPhysicsBase CTCWillResponse CThing CThingCreatureBase |
| 0x008CE040 | CCharString CCombatActionBase CCreatureAction_CastAssassinRush CSoundPair | none |
| 0x008CE100 | CCharString CCombatActionBase CCreatureAction_CastAssassinRush CSoundPair | none |
| 0x008CE1B0 | CCharString CCombatActionBase CCreatureAction_CastAssassinRush CSoundPair | none |
| 0x008CE290 | CCombatActionBase CCreatureAction_CastBattleCharge CSoundPair | none |
| 0x008CE2F0 | CCombatActionBase CCreatureAction_CastBattleCharge CSoundPair | none |
| 0x008CE340 | CCombatActionBase CCreatureAction_CastBattleCharge CSoundPair | none |
| 0x008CE3C0 | CCombatActionBase CCreatureAction_CastBattleCharge CSoundPair | none |
| 0x008CE4B0 | CBaseIntelligentPointer CCharString CCombatActionBase CCreatureAction_BattleChargeImpact CIntelligentPointer CSoundPair | none |
| 0x008CE570 | CBaseIntelligentPointer CCharString CCombatActionBase CCreatureAction_BattleChargeMiss CIntelligentPointer CSoundPair | none |
| 0x008CE6F0 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_CastSkillMultiArrow CIntelligentPointer CSoundPair CThing CThingCreatureBase | CDefString CDefStringTable CSpecialAbilitiesMultiArrowDef CTCDParticleEmitter CTCSound CTCSoundPlayer |
| 0x008CE900 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_CastSkillMultiArrow CIntelligentPointer CSoundPair CThing CThingCreatureBase | CDefString CDefStringTable CSpecialAbilitiesMultiArrowDef CTCSound CTCSoundPlayer |
| 0x008E45B0 | CCharString CCombatActionBase CCreatureAction_ScorpionTailWithdraw CSoundPair | none |
| 0x008E4640 | CCharString CCombatActionBase CCreatureAction_ScorpionTailPlunge CSoundPair | none |
| 0x008E46D0 | CCharString CCombatActionBase CCreatureAction_ScorpionSummon CSoundPair | none |
| 0x008E49C0 | CCharString CCombatActionBase CCreatureAction_SnapDragonOutOf CSoundPair | none |
| 0x008E6A70 | CCharString CCombatActionBase CCreatureAction_CastStrengthMultiStrike CSoundPair | none |
| 0x008F4EF0 | CCombatActionBase CCreatureAction_DragonRetreat CSoundPair | none |
| 0x008F4F40 | CCombatActionBase CCreatureAction_DragonSwoop CSoundPair | none |
| 0x009082D0 | CCombatActionBase CCreatureAction_TrollGetProjectile CSoundPair | none |
| 0x00910570 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionListenToStory CCombatActionBase CCreatureActionBase CCreatureAction_GetUpFromSitting CModeBase CSoundPair CTCCreatureModeManager CThingCreatureBase | CBrainOutput |
| 0x00938A10 | CAIBrain CAIStateGroupBase CAIStateGroup_UsesSeat CCombatActionBase CCreatureActionBase CCreatureAction_GetUpFromSitting CSoundPair CTCCreatureModeManager CTCUserActionPointBase CThingCreatureBase CThingObject | none |
| 0x0093AFC0 | CBaseIntelligentPointer CCombatActionBase CCreatureActionBase CCreatureAction_StandUp CIntelligentPointer CSoundPair CThingCreatureBase | CAIBrain CAIStateGroupBase CAIStateGroup_BanditSitRoundCampfire CBrainOutput CModeBase CNavigationInput CTCCreatureModeManager CTCUserActionPointBase CWorld |
| 0x00953120 | CCharString CCombatActionBase CCreatureAction_DragonRearUpFull CSoundPair | none |
| 0x009531C0 | CCharString CCombatActionBase CCreatureAction_SnapDragon CSoundPair | none |
| 0x00953260 | CCharString CCombatActionBase CCreatureAction_SnapDragonFast CSoundPair | none |
| 0x00953300 | CCharString CCombatActionBase CCreatureAction_DragonRoar CSoundPair | none |
| 0x00953370 | CCharString CCombatActionBase CCreatureAction_DragonLand CSoundPair | none |
| 0x0095CB80 | CCharString CCombatActionBase CCreatureAction_QueenHornetShootBabies CSoundPair | none |
| 0x00967A20 | CCreatureActionBase CCreatureAction_PutDownJug CCreatureAction_PutDownThingAtTable CIntelligentPointerObject CIntelligentPointerThing | CAIBrain CAIStateGroupBase CAIStateGroup_TavernServer CTCJugHolder |
| 0x00968070 | CCreatureActionBase CCreatureAction_PutDownJug | none |
| 0x0096AF60 | CAIBrain CAIStateGroupBase CAIStateGroup_WhisperPotionCombat CBaseIntelligentPointer CCharString CCombatActionBase CCreatureActionBase CCreatureAction_WhisperJumpIntoSky CCreatureAction_WhisperLand CIntelligentPointer CMainGameComponent CSoundPair CThing CThingCreature CThingGraphic CWorld vector | none |
| 0x0096C010 | CCombatActionBase CCreatureAction_WhisperJumpIntoSky CSoundPair | none |
| 0x00976F30 | CCharString CCombatActionBase CCreatureAction_JackShotFloat CSoundPair | none |
| 0x0097C760 | CCharString CCombatActionBase CCreatureAction_ScorpionUnblockableLeftTurnAttack CSoundPair | none |
| 0x0097C830 | CCharString CCombatActionBase CCreatureAction_ScorpionUnblockableRightTurnAttack CSoundPair | none |

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_PutDownJug.h
- engine/CCreatureAction_ScorpionTailPlunge.h: 0x120 bytes with the member `TargetPos` at +0x114 (both PDBs). Fable.exe: Clone 0x008E4F60 allocates 0x120 bytes, and the copy constructor 0x008E4F90 copies +0x114 to +0x11C. The constructor 0x008E4640 does not set the member.
- engine/CCreatureAction_WaspQueenDie.h

**Sizes of the creature actions.** clone_size.py compares the `sizeof` lines of the kit's headers with the bytes that the class's own Clone allocates in Fable.exe: 29 compared, 0 different, 1 without a `sizeof` line (engine/CCreatureAction_DragonRoar.h, landed without one; Fable.exe allocates 0x114). The own members of all classes in the kit's headers were compared with the class records of Ego_r.pdb and FableWin.pdb: none is missing.

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAIStateGroup_WhisperPotionCombat.h | FABLE_RETAIL_WHISPER_POTION_COMBAT_JUMP_HELPER | a member function JumpIntoSky with the first part of DisappearJump; 0x0096AF60 has it expanded in place | 0x0096AF60 |
| engine/CCreatureAction_BalverineBreakOffFromCombat.h | FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBAT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CCCB0 0x008CCCD0 |
| engine/CCreatureAction_BalverineBreakOffFromCombatLong.h | FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBATLONG_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CCD10 |
| engine/CCreatureAction_BalverineDropInFromSky.h | FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CCBD0 0x008CCC10 |
| engine/CCreatureAction_BalverineLungeAttack.h | FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CCC50 |
| engine/CCreatureAction_BattleChargeImpact.h | FABLE_RETAIL_CCREATUREACTION_BATTLECHARGEIMPACT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CE4B0 |
| engine/CCreatureAction_BattleChargeMiss.h | FABLE_RETAIL_CCREATUREACTION_BATTLECHARGEMISS_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CE570 |
| engine/CCreatureAction_BlockBase.h | FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00855AF0 |
| engine/CCreatureAction_BlockBase.h | FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_DIRECTION_MEMBER | the member MovementDirection as a C3DVector, as in Ego_r.pdb | 0x00855AF0 |
| engine/CCreatureAction_BlockBase.h | FABLE_RETAIL_VT_CCREATUREACTION_BLOCKBASE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | none by itself: the switch of a derived class sets it |
| engine/CCreatureAction_CastAssassinRush.h | FABLE_RETAIL_VT_CCREATUREACTION_CASTASSASSINRUSH | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008CE040 0x008CE100 0x008CE1B0 |
| engine/CCreatureAction_CastBattleCharge.h | FABLE_RETAIL_CCREATUREACTION_CASTBATTLECHARGE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CE290 0x008CE2F0 0x008CE340 0x008CE3C0 |
| engine/CCreatureAction_CastBattleCharge.h | FABLE_RETAIL_VT_CCREATUREACTION_CASTBATTLECHARGE | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008CE290 0x008CE2F0 0x008CE340 0x008CE3C0 |
| engine/CCreatureAction_CastSkillMultiArrow.h | FABLE_RETAIL_CCREATUREACTION_CASTSKILLMULTIARROW_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CE6F0 0x008CE900 |
| engine/CCreatureAction_CastStrengthMultiStrike.h | FABLE_RETAIL_CCREATUREACTION_CASTSTRENGTHMULTISTRIKE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E6A70 |
| engine/CCreatureAction_DragonLand.h | FABLE_RETAIL_CCREATUREACTION_DRAGONLAND_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00953370 |
| engine/CCreatureAction_DragonRearUpFull.h | FABLE_RETAIL_VT_CCREATUREACTION_DRAGONREARUPFULL | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00953120 |
| engine/CCreatureAction_DragonRetreat.h | FABLE_RETAIL_CCREATUREACTION_DRAGONRETREAT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008F4EF0 |
| engine/CCreatureAction_DragonRoar.h | FABLE_RETAIL_VT_CCREATUREACTION_DRAGONROAR | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x00953300 |
| engine/CCreatureAction_DragonSwoop.h | FABLE_RETAIL_CCREATUREACTION_DRAGONSWOOP_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008F4F40 |
| engine/CCreatureAction_HobbeLungeAttack.h | FABLE_RETAIL_CCREATUREACTION_HOBBELUNGEATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C9CC0 0x008C9D20 |
| engine/CCreatureAction_JackShotFloat.h | FABLE_RETAIL_CCREATUREACTION_JACKSHOTFLOAT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00976F30 |
| engine/CCreatureAction_PutDownJug.h | FABLE_RETAIL_CCREATUREACTION_PUTDOWNJUG_INLINE_CTOR | the constructor with its body in the class | 0x00967A20 |
| engine/CCreatureAction_QueenHornetShootBabies.h | FABLE_RETAIL_CCREATUREACTION_QUEENHORNETSHOOTBABIES_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0095CB80 |
| engine/CCreatureAction_ScorpionSummon.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONSUMMON_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E46D0 |
| engine/CCreatureAction_ScorpionTailWithdraw.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONTAILWITHDRAW_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E45B0 |
| engine/CCreatureAction_ScorpionUnblockableLeftTurnAttack.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONUNBLOCKABLELEFTTURNATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0097C760 |
| engine/CCreatureAction_ScorpionUnblockableRightTurnAttack.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONUNBLOCKABLERIGHTTURNATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0097C830 |
| engine/CCreatureAction_SnapDragon.h | FABLE_RETAIL_CCREATUREACTION_SNAPDRAGON_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x009531C0 |
| engine/CCreatureAction_SnapDragonFast.h | FABLE_RETAIL_CCREATUREACTION_SNAPDRAGONFAST_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00953260 |
| engine/CCreatureAction_SnapDragonOutOf.h | FABLE_RETAIL_CCREATUREACTION_SNAPDRAGONOUTOF_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008E49C0 |
| engine/CCreatureAction_TrollGetProjectile.h | FABLE_RETAIL_CCREATUREACTION_TROLLGETPROJECTILE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x009082D0 |
| engine/CCreatureAction_WhisperJumpIntoSky.h | FABLE_RETAIL_CCREATUREACTION_WHISPERJUMPINTOSKY_INLINE_CTOR | the constructor with its body in the class | 0x0096AF60 |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_UNSHEATHEDEFAULTWEAPON_DECL | declares CThingCreatureBase::UnsheatheDefaultWeapon | 0x0093AFC0 |

**Right name against the old home name.** The rows call two constructors of CCombatActionBase by their PDB names: 0x00857F30 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` and 0x00857E40 `??0CCombatActionBase@@IAE@J@Z`. The homes still have old names; C_SIG_4 gives them these.

**One constructor changes from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 734efb7f47):** 0x0096C010, CCreatureAction_WhisperJumpIntoSky. In Fable.exe it stands between 0x0096BFF0 and 0x0096C070, where only class-body and compiler-made functions stand. 0x0096AF60 has it expanded in place, and the object of 0x0096AF60 writes it as pick-any with Fable.exe's bytes, so the row is a thin row of that file.

**A helper with a plain name.** 0x0096AF60 keeps the member function JumpIntoSky, the first part of DisappearJump, that the row had at HEAD. No PDB has it; the order of the blocks in Fable.exe needs a function there. It is declared in the shared header behind a switch now.

**Callers outside the kit.** Three of the renamed constructors have call sites outside the kit that the check of the callers lists (its 3 "groups to look at"). 0x00855AF0 (CCreatureAction_BlockBase): the rows 0x00855B50 and 0x00855B90 call it by its new name already, since C_ACTION_3. 0x008E49C0 (CCreatureAction_SnapDragonOutOf): the second call, at 0x008F546B, stands behind the end of 0x008F5220 (528 bytes, up to 0x008F5430), in a function that has no row yet. 0x008CE1B0 (CCreatureAction_CastAssassinRush): the call at 0x00973591 stands behind 0x00972F30, in the function 0x00973340, which has no row yet; 0x00972F30 itself does not call it.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00855AF0, 0x008BFA40, 0x008BFA60, 0x008BFB00, 0x008BFB20, 0x008C5370, 0x008C9CC0, 0x008C9D20, 0x008CCBD0, 0x008CCC10, 0x008CCC50, 0x008CCCB0, 0x008CCCD0, 0x008CCD10, 0x008CE040, 0x008CE100, 0x008CE1B0, 0x008CE290, 0x008CE2F0, 0x008CE340, 0x008CE3C0, 0x008CE4B0, 0x008CE570, 0x008CE6F0, 0x008CE900, 0x008E45B0, 0x008E4640, 0x008E46D0, 0x008E49C0, 0x008E6A70, 0x008F4EF0, 0x008F4F40, 0x009082D0, 0x00910570, 0x00938A10, 0x0093AFC0, 0x00953120, 0x009531C0, 0x00953260, 0x00953300, 0x00953370, 0x0095CB80, 0x00967A20, 0x0096AF60, 0x0096C010, 0x00976F30, 0x0097C760, 0x0097C830.
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x008CCD70: `?GetSubDef@CDefClassBase@@QAE_NAAV?$CDefPointer@VCBalverineBattleDef@@@@@Z` (home 0x008CD0D0, 29 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (home 0x00485033) in 0x008CE6F0, 0x008CE900, 0x008DF510
  - `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (home 0x0048550C) in 0x008CE6F0, 0x008CE900, 0x008DF510
  - `?GetPItem@?$CIntelligentPointer@VCThing@@@@QBEPAVCThing@@XZ` (home 0x00A01B50) in 0x008DF510, 0x008E06E0

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00857E40, 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00857F30: 12 rows; 0x0125A858: 0x007B85F0, 0x008D5480.
- Slot 81 of the table 0x01280D84 (CCreatureAction_WaspQueenDie), HasFrameUpdate 0x008C5B70, has no landed row yet.
- 0x00962920 (constructor of CCreatureAction_IceTrollIcicleAttack) and 0x009621F0, which has it expanded, are not in the kit: the new name of the constructor and the copy in 0x009621F0 have to change together, in C_SIG_4.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_9, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 53.
- Behaviour tests (`logs/kit_tests.log`): 53 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 53 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_10: 447 references, 0 BAD, 0 BAD VALUE, 34 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_10: 53 rows read, 38 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 53 row objects, 0 clashes; 21 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_10 renamed homes 21 call sites 24 groups to look at 3
- Local classes (`local_models.py`): 53 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 596 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x00968070, 0x0096C010, go from strong to pick-any: 1 deleting destructor, 1 with the reason in HOME_CHANGE.tsv (0x0096C010).
- Full gate, all steps, on this stage: GATES_PASS on 20a275dd12 (`logs/land_check.log`).

## Landing

- Queue subject: land: 34 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 14 functions of the tables get their real names. No function changes.
