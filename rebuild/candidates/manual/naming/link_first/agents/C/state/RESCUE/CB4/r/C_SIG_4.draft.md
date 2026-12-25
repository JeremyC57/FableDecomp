# C_SIG_4: the constructors of the combat actions take the signatures of the PDBs, 98 landed rows

Account C kit (builder CB4), built from the edits of the draft kit SIG_4 of account A (agent ED1), cut again on today's text, and reader R3's sheet for the priority constructor. Built at BASESHA. Gated at GATEDSHA. Seventeen shared headers change, all add-only and off by default (item 5).

**Problem.** The constructor `CCombatActionBase` 0x00857F30 and 34 other constructors had landed with pointers where both PDBs have references, or with another parameter list. The bytes are the same, so no byte check saw it. Callers and homes used different names for one address, and those links stayed open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **0x00857E40 is `CCombatActionBase::CCombatActionBase(long)`, protected** (Ego_r.pdb 0x00838AC0, FableWin.pdb 0x02823960: `??0CCombatActionBase@@IAE@J@Z`). At HEAD the parameter was a `CThingCreatureBase*`. The body passes it on as the priority: `CCreatureActionBase(100, priority)` 0x00693DC0, the only call of that function in Fable.exe. 0x00693DC0 is protected too (Ego_r.pdb 0x0051B460, FableWin.pdb 0x01DB5CB0: `??0CCreatureActionBase@@IAE@JJ@Z`); it was public at HEAD, and the caller had a third spelling. 19 callers named a class `CBase_00857e40`, `CCreatureActionBase` or `C3DAnimFileHelpersChunk`; they use the shared class of their action now. Nine others had the right name already.

2. **0x00857F30 is `CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&)`** (Ego_r.pdb and FableWin.pdb). It changes together with all its landed callers. 0x00857E40, 0x00857F30 and 0x00858030 use engine/CCombatActionBase.h in place of three class models of their own. 0x00858030 does not set the byte +0xE0 `HasResetMeleeCombatAbilityEffects`; the other two do.

3. **34 constructors of derived actions take references too.** 27 stand in both PDBs or, for 0x008C9620 and 0x009082D0, in FableWin.pdb; there most take two `CThingCreatureBase&`. Seven have a class in an anonymous namespace in the PDBs (six Kraken actions and 0x009702D0 `CCreatureAction_SummonerCharge`): they get the parameters of the PDBs here, and stay at global scope like the other landed rows of these classes.

4. **0x008C9620, the one-argument constructor of `CCreatureAction_BanditKingUnstuck`, takes `CThingCreatureBase&`** (FableWin.pdb 0x02A077C0, one PDB). Fable.exe has no call of it: 0x008C8F70 and 0x008C91E0 expand it in place and keep an own copy under its name, so they change with it. Without them the old name would stay in two landed objects.

5. **Two callers named a wrong class, not only a wrong parameter.** 0x008CCD70 called 0x008CCC10 as a constructor of `CCreatureAction_BalverineLungeAttack`; it is `CCreatureAction_BalverineDropInFromSky`, whose class table 0x0128390C the constructor stores. That name is right now. 0x0096AF60 calls 0x008CCBD0, the other constructor of the same class, as `CCreatureAction_WhisperLand`. The kit changes only its call of 0x00857F30; the wrong class name stays, see Open work.

6. **The headers.** Each edit adds a declaration, or a class model, below a new switch. With the switch off the text of each header is the text at HEAD. No unit outside the kit sets a new switch; the last column lists the rows that do.

| Header | New switch | Rows |
|---|---|---|
| engine/CCombatActionBase.h | `FABLE_RETAIL_CCOMBATACTIONBASE_RESETSTRIKESTATE` | 0x00857E40 0x00857F30 0x00858030 |
| engine/CCreatureActionBase.h | `FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR` | 0x00857E40 0x00857F30 0x00858030 |
| engine/CCreatureAction_BalverineBreakOffFromCombat.h | `FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBAT_DEFAULTCTOR` | 0x008CCCB0 |
| engine/CCreatureAction_BalverineBreakOffFromCombatLong.h | `FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBATLONG_DEFAULTCTOR` | 0x008CCD10 |
| engine/CCreatureAction_BalverineLungeAttack.h | `FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_DEFAULTCTOR` | 0x008CCC50 |
| engine/CCreatureAction_BodgeSideStrike.h | `FABLE_RETAIL_CCREATUREACTION_BODGESIDESTRIKE_DEFAULTCTOR` | 0x008BFE00 |
| engine/CCreatureAction_Charge.h | `FABLE_RETAIL_CCREATUREACTION_CHARGE_DEFAULTCTOR` | 0x008B84E0 |
| engine/CCreatureAction_DiagonalStrafeBL.h | `FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBL_DEFAULTCTOR` | 0x008BFC20 |
| engine/CCreatureAction_DiagonalStrafeBR.h | `FABLE_RETAIL_CCREATUREACTION_DIAGONALSTRAFEBR_DEFAULTCTOR` | 0x008BFC80 |
| engine/CCreatureAction_GenericAimProjectileWeapon.h | `FABLE_RETAIL_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON_DEFAULTCTOR` | 0x008BFB00 |
| engine/CCreatureAction_GenericFireProjectileWeapon.h | `FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_DEFAULTCTOR` | 0x006F5AC0 0x008BFA40 |
| engine/CCreatureAction_GenericLeaderCommand.h | `FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_DEFAULTCTOR` | 0x008BFB60 |
| engine/CCreatureAction_GenericLoadProjectileWeapon.h | `FABLE_RETAIL_CCREATUREACTION_GENERICLOADPROJECTILEWEAPON_DEFAULTCTOR` | 0x008BFAA0 |
| engine/CCreatureAction_HobbeLungeAttack.h | `FABLE_RETAIL_CCREATUREACTION_HOBBELUNGEATTACK_DEFAULTCTOR` | 0x008C9D20 |
| engine/CCreatureAction_StrafeBackward.h | `FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_DEFAULTCTOR` | 0x008BFD40 |
| engine/CCreatureAction_StrafeForward.h | `FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_DEFAULTCTOR` | 0x008BFCE0 |
| engine/CCreatureAction_UnblockableMidAttack.h | `FABLE_RETAIL_CCREATUREACTION_UNBLOCKABLEMIDATTACK_DEFAULTCTOR` | 0x008BFBC0 |

7. **0x008561C0 `ResetStrikeState` had three names.** 0x00857E40, 0x00857F30 and 0x00858030 called it `InitialiseStrikeState`, 0x00857520 `ResetCombatState`. No PDB name set has the function; the landed name stays, one address has one name.

8. **0x006F5AC0, the constructor of `CCreatureAction_HobbeSpellcasterFire`, had a base class named after another function** (`C3DAnimFileHelpersChunk`). Its base is `CCreatureAction_GenericFireProjectileWeapon` 0x008BFA40. The class table 0x01263E3C names `PerformAction` in slot 3 and `Clone` in slot 11 now. COPYLINE

9. **Every own name that changes**, with its address in both PDBs and every call site of Fable.exe. `none` means that the name stands in the other PDB only; twice `none` marks a descriptive name (DESCRIPTIVE.tsv). `*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.

| Function | Name at HEAD | New name | Ego_r.pdb | FableWin.pdb | Call sites in Fable.exe |
|---|---|---|---|---|---|
| 0x00693DC0 | `??0CCreatureActionBase@@QAE@JJ@Z` | `??0CCreatureActionBase@@IAE@JJ@Z` | 0x0051B460 | 0x01DB5CB0 | 0x00857E40* |
| 0x00855AF0 | `??0CCreatureAction_BlockBase@@QAE@PAVCThingCreatureBase@@PAVCThing@@JJ@Z` | `??0CCreatureAction_BlockBase@@QAE@AAVCThingCreatureBase@@0JJ@Z` | 0x00852460 | 0x029ECA50 | 0x00855B50+ |
| 0x00857E40 | `??0CCombatActionBase@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCombatActionBase@@IAE@J@Z` | 0x00838AC0 | 0x02823960 | 0x006F5B50+, 0x006F5C10+, 0x00867950+, 0x008B81E0*, 0x008B84E0*, 0x008B8540*, 0x008B8560+, 0x008B9110+, 0x008BBB10*, 0x008BFA40*, 0x008BFAA0*, 0x008BFB00*, 0x008BFB60*, 0x008BFBC0*, 0x008BFC20*, 0x008BFC80*, 0x008BFCE0*, 0x008BFD40*, 0x008BFE00*, 0x008C91B0+, 0x008C9D20*, 0x008CCC50*, 0x008CCCB0*, 0x008CCD10*, 0x008CE3C0+, at 0x006F5588?, at 0x006F55D5?, at 0x006F5778?, at 0x006F57C9?, at 0x006F57F8?, at 0x006F5818?, at 0x006F5868?, at 0x006F5888?, at 0x006F58C5?, at 0x006F5908?, at 0x006F5925?, at 0x006F5955?, at 0x006F5988?, at 0x006F59A8?, at 0x006F59C5?, at 0x006F59F5?, at 0x006F5A25?, at 0x006F5B98?, at 0x006F5BE8?, at 0x008B83C8?, at 0x008CF8F8? |
| 0x00857F30 | `??0CCombatActionBase@@QAE@PAVCThingCreatureBase@@PAVCThing@@JABVCSoundPair@@@Z` | `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` | 0x00838C40 | 0x02823AE0 | 0x0066A690*, 0x00739A00+, 0x0074DAC0*, 0x00855AF0*, 0x0085C190+, 0x0087CF90+, 0x0087FDF0*, 0x008B7F80+, 0x008B8200+, 0x008B84A0*, 0x008B8500*, 0x008BB0B0*, 0x008BB130*, 0x008BCE50*, 0x008BCFB0*, 0x008BFC40*, 0x008BFCA0*, 0x008BFD00*, 0x008BFD60*, 0x008BFDA0*, 0x008C27B0*, 0x008C39A0*, 0x008C4EA0*, 0x008C4F50*, 0x008C7400*, 0x008C94D0*, 0x008C95B0*, 0x008C9CC0*, 0x008CA7C0*, 0x008CBCA0*, 0x008CBD90*, 0x008CCC10*, 0x008CCCD0*, 0x008CE040*, 0x008E45B0*, 0x008E4640*, 0x008E46D0*, 0x008E49C0*, 0x008E6A70*, 0x008EDA90*, 0x008F4D00*, 0x009082D0*, 0x00909E30*, 0x0090A1F0*, 0x00925330*, 0x00925440*, 0x009254C0*, 0x00925560*, 0x009255E0*, 0x00925700*, 0x00953120*, 0x009531C0*, 0x00953260*, 0x00953300*, 0x00953370*, 0x00953630*, 0x009621F0*, 0x00962920*, 0x0096AF60*, 0x0096C010*, 0x009702D0*, 0x00976F30*, 0x0097C760*, 0x0097C830*, 0x0097C920*, at 0x00855C66?, at 0x0087CE18?, at 0x0087FD46?, at 0x008AE186?, at 0x008B81B9?, at 0x008B906A?, at 0x008B91B6?, at 0x008BC0E6?, at 0x008BFA86?, at 0x008BFAE3?, at 0x008BFB43?, at 0x008BFBA3?, at 0x008BFC06?, at 0x008C4E59?, at 0x008C5446?, at 0x008C73B7?, at 0x008C9449?, at 0x008CA5D6?, at 0x008CA6B6?, at 0x008CA736?, at 0x008CBD16?, at 0x008CCBA6?, at 0x008CCC96?, at 0x008CCD53?, at 0x008CE2BC?, at 0x008CE416?, at 0x008E6BDD?, at 0x008F4FF3?, at 0x009063F8?, at 0x00906449?, at 0x009065D6?, at 0x00906701?, at 0x00906755?, at 0x009067F1?, at 0x00906842?, at 0x009068DE?, at 0x0090697E?, at 0x00906A1E?, at 0x00906AA3?, at 0x00906AE3?, at 0x00906B23?, at 0x00906B79?, at 0x00906BC6?, at 0x00907356?, at 0x009073D6?, at 0x00907476?, at 0x009074F3?, at 0x00907791?, at 0x009077E5?, at 0x00907881?, at 0x009078D5?, at 0x00907FD6?, at 0x00908026?, at 0x009080D6?, at 0x00908216?, at 0x00908293?, at 0x00908366?, at 0x009083C6?, at 0x00908426?, at 0x00908A61?, at 0x00908AB5?, at 0x00908B91?, at 0x00908BE5?, at 0x00908CC1?, at 0x00909C55?, at 0x00909CF1?, at 0x00909D45?, at 0x0090A011?, at 0x0090A0EE?, at 0x0090A18E?, at 0x0090A6C9?, at 0x0090A739?, at 0x009257A6?, at 0x0094E616?, at 0x009535E9?, at 0x009551F7?, at 0x00955B47?, at 0x00955BB0?, at 0x009566F9?, at 0x009571A9?, at 0x0095CA36?, at 0x0095CAF6?, at 0x0095CBB9?, at 0x009619E6?, at 0x009629B6?, at 0x0096BF39?, at 0x0096BFB9?, at 0x0096DB86?, at 0x0096DEC6?, at 0x0096E3A1?, at 0x0096FFB8?, at 0x00970446?, at 0x009738C5?, at 0x00976736?, at 0x00976EB9?, at 0x00976FF9?, at 0x00977099?, at 0x0097B429?, at 0x0097CF66?, at 0x0097CFC6?, at 0x0097D023?, at 0x0097D083? |
| 0x008B84A0 | `??0CCreatureAction_Charge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_Charge@@QAE@AAVCThingCreatureBase@@0@Z` | 0x008F1220 | 0x02A009A0 | none |
| 0x008B8500 | `??0CCreatureAction_ChargeStrike@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ChargeStrike@@QAE@AAVCThingCreatureBase@@0@Z` | 0x008F1280 | 0x02A00BD0 | none |
| 0x008BB0B0 | `??0CCreatureAction_CastWillForceSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_CastWillForceSpell@@QAE@AAVCThingCreatureBase@@0@Z` | 0x008F35B0 | 0x02A162D0 | none |
| 0x008BB130 | `??0CCreatureAction_CastWillForceSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@J_NABVCCharString@@@Z` | `??0CCreatureAction_CastWillForceSpell@@QAE@AAVCThingCreatureBase@@0J_NABVCCharString@@@Z` | 0x008F3630 | 0x02A163C0 | none |
| 0x008C27B0 | `??0CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_JackOfBladesUnblockableMidAttackNoBlend@@QAE@AAVCThingCreatureBase@@0@Z` | 0x008FABA0 | 0x02A10400 | at 0x0097354B? |
| 0x008C39A0 | `??0CCreatureAction_BriarRoseShotFarOutof@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BriarRoseShotFarOutof@@QAE@AAVCThingCreatureBase@@0@Z` | 0x008FB6A0 | 0x02A12520 | at 0x008C2C7F? |
| 0x008C7390 | none | `??0CCreatureAction_TrollThrowProjectile@@QAE@AAVCThingCreatureBase@@0ABVC3DVector@@@Z` | 0x008FED60 | 0x02A28910 | none |
| 0x008C94D0 | `??0CCreatureAction_BanditKingStuck@@QAE@PAVCThingCreatureBase@@PAVCThing@@J11@Z` | `??0CCreatureAction_BanditKingStuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@JPAV2@2@Z` | 0x00900CE0 | 0x02A074C0 | 0x008C8F70*, at 0x008C8EB6? |
| 0x008C95B0 | `??0CCreatureAction_BanditKingUnstuck@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | 0x02A081B0 | 0x008C8F70* |
| 0x008C9620 | `??0CCreatureAction_BanditKingUnstuck@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@@Z` | none | 0x02A077C0 | none |
| 0x008C9CC0 | `??0CCreatureAction_HobbeLungeAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_HobbeLungeAttack@@QAE@AAVCThingCreatureBase@@0@Z` | 0x00901380 | 0x029F5E30 | none |
| 0x008CA7C0 | `??0CCreatureAction_NymphTeleportLimboBase@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_NymphTeleportLimboBase@@QAE@AAVCThingCreatureBase@@0@Z` | 0x00901F20 | 0x02A2DC70 | none |
| 0x008CBCA0 | `??0CCreatureAction_SummonerFlameSlice@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_SummonerFlameSlice@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | 0x00903420 | 0x029EFEE0 | none |
| 0x008CCBD0 | `??0CCreatureAction_BalverineDropInFromSky@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_BalverineDropInFromSky@@QAE@AAVCThingCreatureBase@@@Z` | 0x00904150 | 0x029F6F00 | 0x008CCD70*, 0x0096AF60* |
| 0x008CCC10 | `??0CCreatureAction_BalverineDropInFromSky@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BalverineDropInFromSky@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | 0x00904190 | 0x029F70A0 | 0x008CCD70* |
| 0x008CCCD0 | `??0CCreatureAction_BalverineBreakOffFromCombat@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BalverineBreakOffFromCombat@@QAE@AAVCThingCreatureBase@@0@Z` | 0x00904250 | 0x029F7B00 | none |
| 0x008E45B0 | `??0CCreatureAction_ScorpionTailWithdraw@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionTailWithdraw@@QAE@AAVCThingCreatureBase@@0@Z` | 0x00826800 | 0x02855080 | 0x008DF510* |
| 0x008E46D0 | `??0CCreatureAction_ScorpionSummon@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionSummon@@QAE@AAVCThingCreatureBase@@0@Z` | 0x00826900 | 0x02851620 | at 0x008E0BE4?, at 0x0097C5A0? |
| 0x008E49C0 | `??0CCreatureAction_SnapDragonOutOf@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_SnapDragonOutOf@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | 0x02864A60 | 0x008E06E0*, at 0x008F546B? |
| 0x008F4D00 | `??0CCreatureAction_DragonFlight@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z` | 0x0091AE40 | 0x02AF57C0 | none |
| 0x009082D0 | `??0CCreatureAction_TrollGetProjectile@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_TrollGetProjectile@@QAE@AAVCThingCreatureBase@@0@Z` | none | 0x02B42C20 | 0x00907E00+ |
| 0x00925330 | `??0CCreatureAction_KrakenRiseUp@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenRiseUp@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | none | at 0x00924E29? |
| 0x00925440 | `??0CCreatureAction_KrakenLowPoseInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenLowPoseInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | none | at 0x00924FC6? |
| 0x009254C0 | `??0CCreatureAction_KrakenLowChargeLoop@@QAE@PAVCThingCreatureBase@@PAVCThing@@J@Z` | `??0CCreatureAction_KrakenLowChargeLoop@@QAE@AAVCThingCreatureBase@@AAVCThing@@J@Z` | none | none | 0x00924720*, 0x00924880+ |
| 0x00925560 | `??0CCreatureAction_KrakenLowAttackInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenLowAttackInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | none | 0x00924720* |
| 0x009255E0 | `??0CCreatureAction_KrakenLowAttackLoop@@QAE@PAVCThingCreatureBase@@PAVCThing@@J_N@Z` | `??0CCreatureAction_KrakenLowAttackLoop@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z` | none | none | 0x00924520!, 0x00924670+ |
| 0x00925700 | `??0CCreatureAction_KrakenHighAttackInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_KrakenHighAttackInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | none | at 0x00924F56? |
| 0x00962920 | `??0CCreatureAction_IceTrollIcicleAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_IceTrollIcicleAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | 0x02C2E140 | none |
| 0x0096C010 | `??0CCreatureAction_WhisperJumpIntoSky@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_WhisperJumpIntoSky@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | 0x02C4DFB0 | none |
| 0x009702D0 | `??0CCreatureAction_SummonerCharge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_SummonerCharge@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | none | none | none |
| 0x00976F30 | `??0CCreatureAction_JackShotFloat@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_JackShotFloat@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@@Z` | 0x0099C640 | 0x02BF1B50 | at 0x00975213?, at 0x0097526D? |
| 0x0097C760 | `??0CCreatureAction_ScorpionUnblockableLeftTurnAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionUnblockableLeftTurnAttack@@QAE@AAVCThingCreatureBase@@0@Z` | 0x009A1660 | 0x02C31D90 | 0x0097BDA0+ |
| 0x0097C830 | `??0CCreatureAction_ScorpionUnblockableRightTurnAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionUnblockableRightTurnAttack@@QAE@AAVCThingCreatureBase@@0@Z` | 0x009A16E0 | 0x02C31FD0 | 0x0097BDA0+ |
| 0x0097C920 | `??0CCreatureAction_ScorpionPrepareTailPlunge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_ScorpionPrepareTailPlunge@@QAE@AAVCThingCreatureBase@@0@Z` | 0x009A1760 | 0x02C32210 | 0x0097BDA0+ |

10. **22 rows use more shared headers**, with switches of the headers in item 5, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 5: 0x00857E40 0x00857F30 0x00858030 0x008B8540 0x008BBB10 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_GenericFireProjectileWeapon.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 2: 0x006F5AC0 0x008BFA40 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_MidAttackSide.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008B81E0 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_Charge.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008B84E0 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_GenericLoadProjectileWeapon.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFAA0 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_GenericAimProjectileWeapon.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFB00 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_GenericLeaderCommand.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFB60 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_UnblockableMidAttack.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFBC0 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_DiagonalStrafeBL.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFC20 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_DiagonalStrafeBR.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFC80 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_StrafeForward.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFCE0 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_StrafeBackward.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFD40 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_BodgeSideStrike.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008BFE00 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_HobbeLungeAttack.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008C9D20 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_BalverineLungeAttack.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008CCC50 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_BalverineBreakOffFromCombat.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008CCCB0 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_BalverineBreakOffFromCombatLong.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008CCD10 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. The own names agree with the PDBs in class, function and parameters, except for the anonymous namespace of item 3. Four callee names keep a landed spelling that differs from the PDBs, as at HEAD: 0x00693030 and 0x00734570 in 0x00857520, 0x0097DA40 and 0x00747B80 in 0x0096FF10.

**Rows (98)**


**Own functions.** All 98 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** 0x0096AF60 still calls 0x008CCBD0 as `CCreatureAction_WhisperLand`; the right name needs the shared headers in the whole source. 0x00924520 calls 0x009255E0 with the anonymous namespace of the PDBs, the home is at global scope.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: the constructors of the combat actions take the PDB signatures, 98 rows (C_SIG_4)`
- Body: `CCombatActionBase and 33 constructors of derived actions had landed with pointer parameters where Ego_r.pdb and FableWin.pdb have references, and the constructor from a priority had a wrong parameter. Homes and callers take the names of the PDBs together. Seventeen shared headers get declarations or class models behind new switches that are off by default.`
