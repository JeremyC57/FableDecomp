# C_ACTION_8: 25 class tables of the creature actions get their whole list of functions, seventh part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

43 rows. 8 functions take another name; the others keep theirs and only call by better names. Shared headers: 20 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_8.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008B84A0 | `CCreatureAction_Charge::CCreatureAction_Charge(CThingCreatureBase *, CThing *)` | `CCreatureAction_Charge::CCreatureAction_Charge(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008B8500 | `CCreatureAction_ChargeStrike::CCreatureAction_ChargeStrike(CThingCreatureBase *, CThing *)` | `CCreatureAction_ChargeStrike::CCreatureAction_ChargeStrike(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BB0B0 | `CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBa...` | `CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BB130 | `CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBa...` | `CCreatureAction_CastWillForceSpell::CCreatureAction_CastWillForceSpell(CThingCreatureBase &, CThingCreatureBase &, long, bool, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BDD00 | `void * CCreatureAction_CastWillForceSpell_scalar_deleting_destructor(CCreatureAction_Ca...` | `void * CCreatureAction_CastWillForceSpell::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008BE130 | `void * CCreatureAction_TeleportOut_scalar_deleting_destructor(CCreatureAction_TeleportO...` | `void * CCreatureAction_TeleportOut::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C27B0 | `CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend::CCreatureAction_JackOfBladesUn...` | `CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend::CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C5C90 | `void * CCreatureAction_ScorpionCharge_scalar_deleting_destructor(CCreatureAction_Scorpi...` | `void * CCreatureAction_ScorpionCharge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00857E40 | `CCombatActionBase::CCombatActionBase(long)` | 11 rows |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 13 rows |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 43 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 25 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x0127655C | CCreatureActionHero180RunningTurn | 81 | 1 | 1 | 81 | 0x0085BB10 |
| 0x01276C2C | CCreatureAction_GetUpFromSitting | 81 | 70 | 34, 35 | 81 | 0x0085FF10 0x00860150 |
| 0x012783D4 | CCreatureAction_ForcePushInto | 81 | 1 | 0 | 81 | 0x008ADFE0 |
| 0x0127A604 | CCreatureAction_PlayCombatAnimation | 81 | 1 | 1 | 81 | 0x008B7F80 0x008B7FF0 |
| 0x0127AB3C | CCreatureAction_MidAttackSide | 81 | 1 | 1 | 81 | 0x008B81E0 |
| 0x0127AF24 | CCreatureAction_Charge | 81 | 1 | 1 | 81 | 0x008B84A0 0x008B84E0 |
| 0x0127B06C | CCreatureAction_ChargeStrike | 81 | 1 | 1 | 81 | 0x008B8500 0x008B8540 |
| 0x0127B50C | CCreatureAction_CastWillForceSpell | 81 | 1 | 1 | 81 | 0x008BB0B0 0x008BB130 0x008BB200 0x008BDD00 |
| 0x0127B87C | CCreatureAction_FinishWillForceSpell | 81 | 1 | 1 | 81 | 0x008BB320 |
| 0x0127CBC4 | CCreatureAction_BuildHealLifeSpell | 81 | 1 | 1 | 81 | 0x008BBE40 |
| 0x0127CD34 | CCreatureAction_FinishHealLifeSpell | 81 | 1 | 1 | 81 | 0x008BBEB0 |
| 0x0127CE7C | CCreatureAction_CastWillGhostSwordSpell | 81 | 1 | 0, 1 | 81 | 0x008BBF20 0x008BBF90 |
| 0x0127E1FC | CCreatureAction_FinishFireballSpell | 81 | 1 | 1 | 81 | 0x008BCE10 0x008BCE50 |
| 0x0127E344 | CCreatureAction_TeleportOut | 81 | 1 | 1 | 81 | 0x008BCEA0 0x008BCF20 0x008BCFB0 0x008BE130 |
| 0x0127F4CC | CCreatureAction_GenericLoadProjectileWeapon | 81 | 1 | 1 | 81 | 0x008BFAA0 0x008BFAC0 |
| 0x0127F75C | CCreatureAction_GenericLeaderCommand | 81 | 1 | 1 | 81 | 0x008BFB60 |
| 0x0127F8A4 | CCreatureAction_UnblockableMidAttack | 82 | 1 | 1 | 82 | 0x008BFBC0 |
| 0x0127F9F4 | CCreatureAction_DiagonalStrafeBL | 81 | 1 | 1 | 81 | 0x008BFC20 0x008BFC40 |
| 0x0127FB3C | CCreatureAction_DiagonalStrafeBR | 81 | 1 | 1 | 81 | 0x008BFC80 0x008BFCA0 |
| 0x0127FC84 | CCreatureAction_StrafeForward | 81 | 1 | 1 | 81 | 0x008BFCE0 0x008BFD00 |
| 0x0127FDCC | CCreatureAction_StrafeBackward | 81 | 1 | 1 | 81 | 0x008BFD40 0x008BFD60 |
| 0x0127FF14 | CCreatureAction_Ambush | 81 | 1 | 1 | 81 | 0x008BFDA0 |
| 0x0128005C | CCreatureAction_BodgeSideStrike | 81 | 1 | 1 | 81 | 0x008BFE00 |
| 0x01280A44 | CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend | 82 | 1 | 1 | 82 | 0x008C27B0 |
| 0x01281024 | CCreatureAction_ScorpionCharge | 83 | 1 | 1 | 83 | 0x008C4EA0 0x008C5C90 |

**Renamed homes.** 8 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008B84A0 | `??0CCreatureAction_Charge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_Charge@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008B8500 | `??0CCreatureAction_ChargeStrike@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ChargeStrike@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008BB0B0 | `??0CCreatureAction_CastWillForceSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_CastWillForceSpell@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008BB130 | `??0CCreatureAction_CastWillForceSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@J_NABVCCharString@@@Z` | `??0CCreatureAction_CastWillForceSpell@@QAE@AAVCThingCreatureBase@@0J_NABVCCharString@@@Z` |
| 0x008C27B0 | `??0CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008BDD00 | `?CCreatureAction_CastWillForceSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillForceSpell@@HI@Z` | `??_GCCreatureAction_CastWillForceSpell@@UAEPAXI@Z` |
| 0x008BE130 | `?CCreatureAction_TeleportOut_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TeleportOut@@HI@Z` | `??_GCCreatureAction_TeleportOut@@UAEPAXI@Z` |
| 0x008C5C90 | `?CCreatureAction_ScorpionCharge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionCharge@@HI@Z` | `??_GCCreatureAction_ScorpionCharge@@UAEPAXI@Z` |

**Deleting destructors.** 3 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008BDD00 0x008BE130 0x008C5C90. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0085BB10 | CCombatActionBase CCreatureActionHero180RunningTurn CSoundPair | none |
| 0x008ADFE0 | CCombatActionBase CCreatureAction_ForcePushInto CSoundPair | none |
| 0x008B7F80 | CCombatActionBase CCreatureAction_PlayCombatAnimation | none |
| 0x008B7FF0 | CCombatActionBase CCreatureAction_PlayCombatAnimation CSoundPair | none |
| 0x008B81E0 | CBase_00857e40 CCreatureAction_MidAttackSide | none |
| 0x008B84A0 | CCombatActionBase CCreatureAction_Charge CSoundPair | none |
| 0x008B84E0 | CBase_00857e40 CCreatureAction_Charge | none |
| 0x008B8500 | CCombatActionBase CCreatureAction_ChargeStrike CSoundPair | none |
| 0x008B8540 | CBase_00857e40 CCreatureAction_ChargeStrike | none |
| 0x008BB0B0 | CCharString CCombatActionBase CCreatureAction_CastWillForceSpell CSoundPair | none |
| 0x008BB130 | CBasicString CCharString CCharStringData CCombatActionBase CCreatureAction_CastWillForceSpell CSoundPair | none |
| 0x008BB200 | CBasicString CCharString CCharStringData CCombatActionBase CCreatureAction_CastWillForceSpell CSoundPair | none |
| 0x008BB320 | CCharString CCombatActionBase CCreatureAction_FinishWillForceSpell CSoundPair CThingCreatureBase | none |
| 0x008BBE40 | CCharString CCombatActionBase CCreatureAction_BuildHealLifeSpell CSoundPair | none |
| 0x008BBEB0 | CCharString CCombatActionBase CCreatureAction_FinishHealLifeSpell CSoundPair | none |
| 0x008BBF20 | CCharString CCombatActionBase CCreatureAction_CastWillGhostSwordSpell CSoundPair | none |
| 0x008BBF90 | CCombatActionBase CCreatureAction_CastWillGhostSwordSpell CSoundPair | none |
| 0x008BCE10 | CCombatActionBase CCreatureAction_FinishFireballSpell CSoundPair | none |
| 0x008BCE50 | CCombatActionBase CCreatureAction_FinishFireballSpell CSoundPair | none |
| 0x008BCEA0 | CCombatActionBase CCreatureAction_TeleportOut CSoundPair | none |
| 0x008BCF20 | CCombatActionBase CCreatureAction_TeleportOut CSoundPair | none |
| 0x008BCFB0 | CCombatActionBase CCreatureAction_TeleportOut CSoundPair | none |
| 0x008BDD00 | CCombatActionBase CCreatureAction_CastWillForceSpell | none |
| 0x008BE130 | CCombatActionBase CCreatureAction_TeleportOut | none |
| 0x008BFAA0 | CBase_00857e40 CCreatureAction_GenericLoadProjectileWeapon | none |
| 0x008BFAC0 | CCombatActionBase CCreatureAction_GenericLoadProjectileWeapon CSoundPair | none |
| 0x008BFB60 | CBase_00857e40 CCreatureAction_GenericLeaderCommand | none |
| 0x008BFBC0 | CBase_00857e40 CCreatureAction_UnblockableMidAttack | none |
| 0x008BFC20 | CBase_00857e40 CCreatureAction_DiagonalStrafeBL | none |
| 0x008BFC40 | CCombatActionBase CCreatureAction_DiagonalStrafeBL CSoundPair | none |
| 0x008BFC80 | CBase_00857e40 CCreatureAction_DiagonalStrafeBR | none |
| 0x008BFCA0 | CCombatActionBase CCreatureAction_DiagonalStrafeBR CSoundPair | none |
| 0x008BFCE0 | CBase_00857e40 CCreatureAction_StrafeForward | none |
| 0x008BFD00 | CCombatActionBase CCreatureAction_StrafeForward CSoundPair | none |
| 0x008BFD40 | CBase_00857e40 CCreatureAction_StrafeBackward | none |
| 0x008BFD60 | CCombatActionBase CCreatureAction_StrafeBackward CSoundPair | none |
| 0x008BFDA0 | CCombatActionBase CCreatureAction_Ambush CSoundPair | none |
| 0x008BFE00 | CBase_00857e40 CCreatureAction_BodgeSideStrike | none |
| 0x008C27B0 | CCharString CCombatActionBase CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend CSoundPair | none |
| 0x008C4EA0 | CCombatActionBase CCreatureAction_ScorpionCharge CSoundPair CThingCreatureBase | none |
| 0x008C5C90 | CCombatActionBase CCreatureAction_ScorpionCharge | none |

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_ChargeStrike.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureActionHero180RunningTurn.h | FABLE_RETAIL_CCREATUREACTIONHERO180RUNNINGTURN_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x0085BB10 |
| engine/CCreatureAction_Ambush.h | FABLE_RETAIL_CCREATUREACTION_AMBUSH_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFDA0 |
| engine/CCreatureAction_BodgeSideStrike.h | FABLE_RETAIL_CCREATUREACTION_BODGESIDESTRIKE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFE00 |
| engine/CCreatureAction_BuildHealLifeSpell.h | FABLE_RETAIL_CCREATUREACTION_BUILDHEALLIFESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BBE40 |
| engine/CCreatureAction_CastWillForceSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTWILLFORCESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB0B0 0x008BB130 0x008BB200 |
| engine/CCreatureAction_CastWillForceSpell.h | FABLE_RETAIL_VT_CCREATUREACTION_CASTWILLFORCESPELL | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008BB0B0 0x008BB130 0x008BB200 |
| engine/CCreatureAction_CastWillGhostSwordSpell.h | FABLE_RETAIL_CCREATUREACTION_CASTWILLGHOSTSWORDSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BBF20 0x008BBF90 |
| engine/CCreatureAction_Charge.h | FABLE_RETAIL_CCREATUREACTION_CHARGE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008B84A0 0x008B84E0 |
| engine/CCreatureAction_DiagonalStrafeBL.h | FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFC20 0x008BFC40 |
| engine/CCreatureAction_DiagonalStrafeBR.h | FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBR_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFC80 0x008BFCA0 |
| engine/CCreatureAction_FinishFireballSpell.h | FABLE_RETAIL_CCREATUREACTION_FINISHFIREBALLSPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BCE10 0x008BCE50 |
| engine/CCreatureAction_FinishHealLifeSpell.h | FABLE_RETAIL_CCREATUREACTION_FINISHHEALLIFESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BBEB0 |
| engine/CCreatureAction_FinishWillForceSpell.h | FABLE_RETAIL_CCREATUREACTION_FINISHWILLFORCESPELL_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BB320 |
| engine/CCreatureAction_ForcePushInto.h | FABLE_RETAIL_CCREATUREACTION_FORCEPUSHINTO_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008ADFE0 |
| engine/CCreatureAction_GenericLeaderCommand.h | FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFB60 |
| engine/CCreatureAction_GenericLoadProjectileWeapon.h | FABLE_RETAIL_CCREATUREACTION_GENERICLOADPROJECTILEWEAPON_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFAA0 0x008BFAC0 |
| engine/CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend.h | FABLE_RETAIL_CCREATUREACTION_JACKOFBLADESUNBLOCKABLEMIDATTACKNOBLEND_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C27B0 |
| engine/CCreatureAction_ScorpionCharge.h | FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008C4EA0 |
| engine/CCreatureAction_StrafeBackward.h | FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFD40 0x008BFD60 |
| engine/CCreatureAction_StrafeForward.h | FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFCE0 0x008BFD00 |
| engine/CCreatureAction_UnblockableMidAttack.h | FABLE_RETAIL_CCREATUREACTION_UNBLOCKABLEMIDATTACK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008BFBC0 |

**Right name against the old home name.** The rows call two constructors of CCombatActionBase by their PDB names: 0x00857F30 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` and 0x00857E40 `??0CCombatActionBase@@IAE@J@Z`. The homes still have old names; C_SIG_4 gives them these.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0085BB10, 0x0085FF10, 0x00860150, 0x008ADFE0, 0x008B7F80, 0x008B7FF0, 0x008B81E0, 0x008B84A0, 0x008B84E0, 0x008B8500, 0x008B8540, 0x008BB0B0, 0x008BB130, 0x008BB200, 0x008BB320, 0x008BBE40, 0x008BBEB0, 0x008BBF20, 0x008BBF90, 0x008BCE10, 0x008BCE50, 0x008BCEA0, 0x008BCF20, 0x008BCFB0, 0x008BFAA0, 0x008BFAC0, 0x008BFB60, 0x008BFBC0, 0x008BFC20, 0x008BFC40, 0x008BFC80, 0x008BFCA0, 0x008BFCE0, 0x008BFD00, 0x008BFD40, 0x008BFD60, 0x008BFDA0, 0x008BFE00, 0x008C27B0, 0x008C4EA0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00857E40, 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00857E40: 0x008BFA40, 0x008BFB00, 0x008C9D20, 0x008CCC50, 0x008CCCB0, 0x008CCD10; 0x00857F30: 44 rows.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 43.
- Behaviour tests (`logs/kit_tests.log`): 43 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 43 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_8: 193 references, 0 BAD, 0 BAD VALUE, 26 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_8: 43 rows read, 29 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 43 row objects, 0 clashes; 13 new self names, 10 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_8 renamed homes 13 call sites 11 groups to look at 1 (read by hand: the call of 0x008C27B0 stands at 0x0097354B, in the function 0x00973340 behind 0x00972F30, which has no row yet; 0x00972F30 itself does not call it).
- Local classes (`local_models.py`): 43 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 321 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 3 homes, 0x008BDD00, 0x008BE130, 0x008C5C90, go from strong to pick-any: 3 deleting destructors.
- Full gate, all steps, on this stage: GATES_PASS on b428fb46f8 (`logs/land_check.log`).

## Landing

- Queue subject: land: 25 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 8 functions of the tables get their real names. No function changes.
