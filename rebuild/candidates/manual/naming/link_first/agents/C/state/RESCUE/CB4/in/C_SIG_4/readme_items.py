SW='with switches of the headers in item 5'
SOURCE='the draft kit SIG_4 of account A (agent ED1), cut again on today\'s text, and reader R3\'s sheet for the priority constructor'
HEADERS='Seventeen shared headers change, all add-only and off by default (item 5).'
TITLE='the constructors of the combat actions take the signatures of the PDBs, NROWS landed rows'
PROBLEM='The constructor `CCombatActionBase` 0x00857F30 and 34 other constructors had landed with pointers where both PDBs have references, or with another parameter list. The bytes are the same, so no byte check saw it. Callers and homes used different names for one address, and those links stayed open.'
ITEMS=['''**0x00857E40 is `CCombatActionBase::CCombatActionBase(long)`, protected** (Ego_r.pdb 0x00838AC0, FableWin.pdb 0x02823960: `??0CCombatActionBase@@IAE@J@Z`). At HEAD the parameter was a `CThingCreatureBase*`. The body passes it on as the priority: `CCreatureActionBase(100, priority)` 0x00693DC0, the only call of that function in Fable.exe. 0x00693DC0 is protected too (Ego_r.pdb 0x0051B460, FableWin.pdb 0x01DB5CB0: `??0CCreatureActionBase@@IAE@JJ@Z`); it was public at HEAD, and the caller had a third spelling. 19 callers named a class `CBase_00857e40`, `CCreatureActionBase` or `C3DAnimFileHelpersChunk`; they use the shared class of their action now. Nine others had the right name already.''',
'''**0x00857F30 is `CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&)`** (Ego_r.pdb and FableWin.pdb). It changes together with all its landed callers. 0x00857E40, 0x00857F30 and 0x00858030 use engine/CCombatActionBase.h in place of three class models of their own. 0x00858030 does not set the byte +0xE0 `HasResetMeleeCombatAbilityEffects`; the other two do.''',
'''**34 constructors of derived actions take references too.** 27 stand in both PDBs or, for 0x008C9620 and 0x009082D0, in FableWin.pdb; there most take two `CThingCreatureBase&`. Seven have a class in an anonymous namespace in the PDBs (six Kraken actions and 0x009702D0 `CCreatureAction_SummonerCharge`): they get the parameters of the PDBs here, and stay at global scope like the other landed rows of these classes.''',
'''**0x008C9620, the one-argument constructor of `CCreatureAction_BanditKingUnstuck`, takes `CThingCreatureBase&`** (FableWin.pdb 0x02A077C0, one PDB). Fable.exe has no call of it: 0x008C8F70 and 0x008C91E0 expand it in place and keep an own copy under its name, so they change with it. Without them the old name would stay in two landed objects.''',
'''**Two callers named a wrong class, not only a wrong parameter.** 0x008CCD70 called 0x008CCC10 as a constructor of `CCreatureAction_BalverineLungeAttack`; it is `CCreatureAction_BalverineDropInFromSky`, whose class table 0x0128390C the constructor stores. That name is right now. 0x0096AF60 calls 0x008CCBD0, the other constructor of the same class, as `CCreatureAction_WhisperLand`. The kit changes only its call of 0x00857F30; the wrong class name stays, see Open work.''',
'''**The headers.** Each edit adds a declaration, or a class model, below a new switch. With the switch off the text of each header is the text at HEAD. No unit outside the kit sets a new switch; the last column lists the rows that do.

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
| engine/CCreatureAction_UnblockableMidAttack.h | `FABLE_RETAIL_CCREATUREACTION_UNBLOCKABLEMIDATTACK_DEFAULTCTOR` | 0x008BFBC0 |''',
'''**0x008561C0 `ResetStrikeState` had three names.** 0x00857E40, 0x00857F30 and 0x00858030 called it `InitialiseStrikeState`, 0x00857520 `ResetCombatState`. No PDB name set has the function; the landed name stays, one address has one name.''',
'''**0x006F5AC0, the constructor of `CCreatureAction_HobbeSpellcasterFire`, had a base class named after another function** (`C3DAnimFileHelpersChunk`). Its base is `CCreatureAction_GenericFireProjectileWeapon` 0x008BFA40. The class table 0x01263E3C names `PerformAction` in slot 3 and `Clone` in slot 11 now. COPYLINE''',
]
DIRECTION='No old name is in a PDB where the new one is not.'
SIGS='The own names agree with the PDBs in class, function and parameters, except for the anonymous namespace of item 3. Four callee names keep a landed spelling that differs from the PDBs, as at HEAD: 0x00693030 and 0x00734570 in 0x00857520, 0x0097DA40 and 0x00747B80 in 0x0096FF10.'
OPEN='0x0096AF60 still calls 0x008CCBD0 as `CCreatureAction_WhisperLand`; the right name needs the shared headers in the whole source. 0x00924520 calls 0x009255E0 with the anonymous namespace of the PDBs, the home is at global scope.'
SUBJECT='the constructors of the combat actions take the PDB signatures, NROWS rows'
BODY='CCombatActionBase and 33 constructors of derived actions had landed with pointer parameters where Ego_r.pdb and FableWin.pdb have references, and the constructor from a priority had a wrong parameter. Homes and callers take the names of the PDBs together. Seventeen shared headers get declarations or class models behind new switches that are off by default.'
ITEMS.append('**Every own name that changes**, with its address in both PDBs and every call site of Fable.exe. `none` means that the name stands in the other PDB only; twice `none` marks a descriptive name (DESCRIPTIVE.tsv). '+open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/ht4.md').read().strip())
HEADERS+=' In the headers whose size checks have no fixed number, comment lines above them are joined: the names of the checks hold their line number, and no other source sees another text.'
ITEMS.append("""**0x009702D0 and 0x0096FF10 use the classes of engine/CAIStateGroup_SummonerCharge.h**, with a switch that exists already (text from account B's hand-over). FableWin.pdb has `CCreatureAction_SummonerCharge` and `CCreatureAction_SummonerChargeSuccess` in an unnamed namespace (`??0CCreatureAction_SummonerCharge@?A0x0ef6cb01@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z`, 0x02C6EEB0). At HEAD 0x009702D0 had a global class, and 0x0096FF10 called the two actions `..._SummonerChargeInto` and `..._SummonerChargeOutOf`; its two constructor calls go to 0x00970420 and 0x00970370, and the table it stores is 0x012971EC. The callees `CTCStealth::SetAsInDanger`, `CCreatureActionBase::GetActionID` and `AIAction_CombatPerformActionAndWait` get their PDB names in it too.""")
