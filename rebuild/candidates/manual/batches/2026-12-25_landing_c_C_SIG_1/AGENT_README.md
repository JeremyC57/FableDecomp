# C_SIG_1: constructors of components and actions take the references of the PDBs, 55 landed rows

Account C kit (builder CB4), built from the edits of the draft kit SIG_1 of account A (agent ED1), cut again on today's text. Built at e1b1e6835d. Gated at 3f10b4bf42. Two shared headers change, by addition only, and one is new. New: engine/NCreatureMode_CModeDragonFireBeam.h, the whole class (Ego_r.pdb and FableWin.pdb; table 0x01285900), used by 0x008D8620. engine/NCreatureMode_CModeDragonHover.h gets the switch `FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_FILTER_PROTECTED` (off by default): the constructors 0x008D8620 and 0x008D86E0 of the derived class assign `Filter`, so it cannot be private; access only. Both texts were written by builder CB2 for C_MODETAB_2, which takes them from HEAD after this kit. The other one: engine/CTCDegradableBase.h gets the switch `FABLE_RETAIL_CTCDEGRADABLEBASE_CTOR` (off by default) with the declarations of the constructor 0x008EC850 (FableWin.pdb: protected, `CThing&`) and of the override `OnInitialActivate` 0x008ECBE0 (both PDBs, slot 6). Only 0x007710D0 sets it. C_DEL1_1 has the same text and takes it from the landed header.

**Problem.** These constructors had landed with pointer parameters (`CThing*`, `CThingCreatureBase*`). Ego_r.pdb and FableWin.pdb have references. The bytes are the same, so no byte check saw it, but every correct caller missed them.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Each constructor takes the signature of the two PDBs, together with all its landed callers.** No caller of a changed name outside the kit is left with the old one.

2. **The factories of the component registry are `CLASS::Alloc(CThing&)`** (static, `__fastcall`), as in both PDBs. The landed registry 0x004EE23F calls them by that name already. 0x00742FA0 is the factory of the dragon hover mode, `NCreatureMode::CModeDragonHover::Alloc`.

3. **0x007A7BF0 `CTCBattleCharge::FinishMove(CThingCreatureBase&, bool)` is private** (Ego_r.pdb 0x007AC9A0, FableWin.pdb 0x026C7420). It was public with a pointer. Its caller 0x007A7D10 is in the kit; the other one, 0x007A8700, has the right name already.

4. **One local class changes its name.** 0x0089B110 `StartMovieSequence` has a class of its own for the movie object; it was `MovieResource` and is `CScriptGameResourceObjectMovie` now, as in the PDBs. No shared header has this class. Its base comes from engine/CScriptGameResourceObjectMovieBase.h, as at HEAD.

5. **Six units held a constructor of their own under the PDB name, in most cases with an empty body, only to make the compiler write a destructor.** With the right name on the homes 0x006DDAE0, 0x006E7630, 0x007026A0, 0x007710D0, 0x0077C3E0 and 0x008D8620 each of these names would have had two different definitions. Their own functions stay byte-equal; the constructor is gone from them: 0x006DFB40 and 0x006E7C90 (deleting destructors of `CTCTrophy` and `CScriptGameResourceObjectMovie`) get the class table through the implicit copy constructor; 0x00702A50 `~CTCQuestCard`, 0x007710A0 `~CTCDegradableBase` and 0x008E31A0 `~CModeDragonHover` are called by a function of the file, which needs no object and writes no class table (the tables that they wrote at HEAD come from other rows of the kit now, see the class tables below); 0x0077C7E0 (deleting destructor of `CTCGraphicAppearanceSprite`) uses a constructor with a marker type of the file, and calls `CTCBase(CThing&)` 0x00686800 by its landed name.

6. **Every own name that changes**, with its address in both PDBs and every call site of Fable.exe. `none` means that the name stands in the other PDB only. `*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.

| Function | Name at HEAD | New name | Ego_r.pdb | FableWin.pdb | Call sites in Fable.exe |
|---|---|---|---|---|---|
| 0x004D29E1 | `?CTCPhysicsNavigator_Alloc@@YIPAUCTCPhysicsNavigator@@PAVCThing@@@Z` | `?Alloc@CTCPhysicsNavigator@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F114B | 0x01B97424 | data 0x004EE966 |
| 0x004D2E44 | `?CTCQuestCard_Alloc@@YIPAVCTCQuestCard@@PAVCThing@@@Z` | `?Alloc@CTCQuestCard@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F12A5 | 0x01B9AFF1 | data 0x004F3449 |
| 0x004D36CE | `?CTCTrophy_Alloc@@YIPAVCTCTrophy@@PAVCThing@@@Z` | `?Alloc@CTCTrophy@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F173B | 0x01BA06B5 | data 0x004F1059 |
| 0x004D4488 | `?CTCGraphicAppearanceSprite_Alloc@@YIPAUCTCGraphicAppearanceSprite@@PAVCThing@@@Z` | `?Alloc@CTCGraphicAppearanceSprite@NGraphicAppearance@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F1EA4 | 0x01BAA1D2 | data 0x004CA654, data 0x004F2ECF |
| 0x004D4D71 | `?CTCGraphicAppearanceReplaceableMesh_Alloc@@YIPAUCTCGraphicAppearanceReplaceableMesh@@PAVCThing@@@Z` | `?Alloc@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F2317 | 0x01BAF301 | data 0x004F2F3A |
| 0x004D5FAB | `?CTCBoastUI_Alloc@@YIPAVCTCBoastUI@@J@Z` | `?Alloc@CTCBoastUI@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F2BA0 | 0x01BBC6FD | data 0x004F7DFB |
| 0x0056AC10 | `??0CTCBoastUI@@QAE@PAVCThing@@@Z` | `??0CTCBoastUI@@QAE@AAVCThing@@@Z` | 0x005E1740 | 0x0239B880 | 0x004D5FAB* |
| 0x006DDAE0 | `??0CTCTrophy@@QAE@PAVCThing@@@Z` | `??0CTCTrophy@@QAE@AAVCThing@@@Z` | 0x0070B570 | 0x02498BA0 | 0x004D36CE* |
| 0x006E7630 | `??0CScriptGameResourceObjectMovie@@QAE@PAVCGameScriptInterface@@_N@Z` | `??0CScriptGameResourceObjectMovie@@QAE@AAVCGameScriptInterface@@_N@Z` | 0x00710840 | 0x02467AD0 | at 0x0089B1DC? |
| 0x007026A0 | `??0CTCQuestCard@@QAE@PAVCThing@@@Z` | `??0CTCQuestCard@@QAE@AAVCThing@@@Z` | 0x00723F10 | 0x02553100 | 0x004D2E44* |
| 0x007266C0 | `??0CTCPhysicsNavigator@@QAE@PAVCThing@@@Z` | `??0CTCPhysicsNavigator@@QAE@AAVCThing@@@Z` | 0x0073D770 | 0x0252B2F0 | 0x004D29E1* |
| 0x00741B60 | `??0CModeDragonHover@NCreatureMode@@QAE@PAVCThing@@@Z` | `??0CModeDragonHover@NCreatureMode@@QAE@AAVCThing@@@Z` | 0x00755080 | 0x024BF720 | 0x00742FA0*, 0x008D8620* |
| 0x00742FA0 | `?Alloc@CModeDragonHover@@QAEPAUundefined@@XZ` | `?Alloc@CModeDragonHover@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` | 0x00755CC0 | 0x024BF690 | data 0x0073C9C0 |
| 0x007710D0 | `??0CTCDegradableBarrier@@QAE@PAVCThing@@@Z` | `??0CTCDegradableBarrier@@QAE@AAVCThing@@@Z` | 0x0077EB60 | 0x026176F0 | 0x004D3E99* |
| 0x0077C3E0 | `??0CTCGraphicAppearanceSprite@NGraphicAppearance@@QAE@PAVCThing@@@Z` | `??0CTCGraphicAppearanceSprite@NGraphicAppearance@@QAE@AAVCThing@@@Z` | 0x00785C90 | 0x0263D020 | 0x004D4488* |
| 0x007A66A0 | `??0CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@QAE@PAVCThing@@@Z` | `??0CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@QAE@AAVCThing@@@Z` | 0x007AB450 | 0x026C3FA0 | 0x004D4D71* |
| 0x007A7BF0 | `?FinishMove@CTCBattleCharge@@QAEXPAVCThingCreatureBase@@_N@Z` | `?FinishMove@CTCBattleCharge@@AAEXAAVCThingCreatureBase@@_N@Z` | 0x007AC9A0 | 0x026C7420 | 0x007A7D10*, 0x007A8700+ |
| 0x007E14C0 | `??0CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@QAE@PAVCThing@@@Z` | `??0CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@QAE@AAVCThing@@@Z` | 0x007DCE40 | 0x02781DD0 | 0x004D5E44* |
| 0x007E2730 | `??0CTCFineDialogue@@QAE@PAVCThing@@@Z` | `??0CTCFineDialogue@@QAE@AAVCThing@@@Z` | 0x007DE320 | 0x0278DFB0 | 0x004D60A2* |
| 0x008530B0 | `??0CScriptModuleOpenChest@NCameraModes@@QAE@PBVCThing@@0J@Z` | `??0CScriptModuleOpenChest@NCameraModes@@QAE@ABVCThing@@0J@Z` | 0x008281E0 | 0x0283B640 | none |
| 0x00853190 | `??0CScriptModuleOpenGate@NCameraModes@@QAE@PBVCThing@@J@Z` | `??0CScriptModuleOpenGate@NCameraModes@@QAE@ABVCThing@@J@Z` | 0x008282C0 | 0x0283C320 | none |
| 0x0085BB10 | `??0CCreatureActionHero180RunningTurn@@QAE@PAVCThingCreatureBase@@ABVC3DVector@@@Z` | `??0CCreatureActionHero180RunningTurn@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@@Z` | 0x00852A50 | 0x029EE3A0 | none |
| 0x008BB320 | `??0CCreatureAction_FinishWillForceSpell@@QAE@PAVCThingCreatureBase@@J@Z` | `??0CCreatureAction_FinishWillForceSpell@@QAE@AAVCThingCreatureBase@@J@Z` | 0x008F3860 | 0x02A16A40 | none |
| 0x008BBE40 | `??0CCreatureAction_BuildHealLifeSpell@@QAE@PAVCThingCreatureBase@@_N@Z` | `??0CCreatureAction_BuildHealLifeSpell@@QAE@AAVCThingCreatureBase@@_N@Z` | 0x008F43A0 | 0x02A1AB60 | none |
| 0x008BBEB0 | `??0CCreatureAction_FinishHealLifeSpell@@QAE@PAVCThingCreatureBase@@_N@Z` | `??0CCreatureAction_FinishHealLifeSpell@@QAE@AAVCThingCreatureBase@@_N@Z` | 0x008F4410 | 0x02A1AD60 | none |
| 0x008BC5E0 | `??0CCreatureAction_CastWillReclaimUndeadFollower@@QAE@PAVCThingCreatureBase@@PAVCThingGameObject@@@Z` | `??0CCreatureAction_CastWillReclaimUndeadFollower@@QAE@AAVCThingCreatureBase@@AAVCThingGameObject@@@Z` | 0x008F4BC0 | 0x02A1CB90 | none |
| 0x008C2CB0 | `??0CCreatureAction_BriarRoseConcentrateOutof@@QAE@PAVCThingCreatureBase@@0@Z` | `??0CCreatureAction_BriarRoseConcentrateOutof@@QAE@AAVCThingCreatureBase@@0@Z` | 0x008FB150 | 0x02A13670 | 0x008E8760* |
| 0x008CDEF0 | `??0CCreatureAction_CastTimeSpell@@QAE@PAVCThingCreatureBase@@_NABVCCharString@@@Z` | `??0CCreatureAction_CastTimeSpell@@QAE@AAVCThingCreatureBase@@_NABVCCharString@@@Z` | 0x00905390 | 0x029F8350 | none |
| 0x008CDF40 | `??0CCreatureAction_CastTimeSpell@@QAE@PAVCThingCreatureBase@@ABVCCharString@@@Z` | `??0CCreatureAction_CastTimeSpell@@QAE@AAVCThingCreatureBase@@ABVCCharString@@@Z` | 0x009053E0 | 0x029F8540 | none |
| 0x008CE340 | `??0CCreatureAction_CastBattleCharge@@QAE@PAVCThingCreatureBase@@ABVC3DVector@@MJ@Z` | `??0CCreatureAction_CastBattleCharge@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@MJ@Z` | 0x00905810 | 0x029F9A30 | none |
| 0x008CE4B0 | `??0CCreatureAction_BattleChargeImpact@@QAE@PAVCThingCreatureBase@@V?$CIntelligentPointer@VCThing@@@@1@Z` | `??0CCreatureAction_BattleChargeImpact@@QAE@AAVCThingCreatureBase@@V?$CIntelligentPointer@VCThing@@@@1@Z` | 0x00905980 | 0x029FA150 | 0x007A7BF0* |
| 0x008CE570 | `??0CCreatureAction_BattleChargeMiss@@QAE@PAVCThingCreatureBase@@V?$CIntelligentPointer@VCThing@@@@1@Z` | `??0CCreatureAction_BattleChargeMiss@@QAE@AAVCThingCreatureBase@@V?$CIntelligentPointer@VCThing@@@@1@Z` | 0x00905A50 | 0x029FAC40 | none |
| 0x008CE900 | `??0CCreatureAction_CastSkillMultiArrow@@QAE@PAVCThingCreatureBase@@J@Z` | `??0CCreatureAction_CastSkillMultiArrow@@QAE@AAVCThingCreatureBase@@J@Z` | 0x00905E30 | 0x029FC1C0 | data 0x005A0020, data 0x005A6DDE, data 0x006464CF, data 0x00784355, data 0x007BA0F0, data 0x00C61389, data 0x00D5CA01, data 0x00DAFA04 |
| 0x008D8620 | `??0CModeDragonFireBeam@NCreatureMode@@QAE@PAVCThing@@@Z` | `??0CModeDragonFireBeam@NCreatureMode@@QAE@AAVCThing@@@Z` | 0x008194F0 | 0x02865400 | 0x0073A540* |
| 0x008F4CB0 | `??0CCreatureAction_DragonFlight@@QAE@PAVCThingCreatureBase@@ABVCCharString@@@Z` | `??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@ABVCCharString@@@Z` | 0x0091ADE0 | 0x02AF5590 | 0x007DDCC0* |
| 0x008F4D60 | `??0CCreatureAction_DragonFlight@@QAE@PAVCThingCreatureBase@@ABVCCharString@@ABVC3DVector@@@Z` | `??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVC3DVector@@@Z` | 0x0091AEA0 | 0x02AF5870 | none |
| 0x008F4EF0 | `??0CCreatureAction_DragonRetreat@@QAE@PAVCThingCreatureBase@@ABVCCharString@@@Z` | `??0CCreatureAction_DragonRetreat@@QAE@AAVCThingCreatureBase@@ABVCCharString@@@Z` | 0x0091B030 | 0x02AF5D30 | none |
| 0x008F4F40 | `??0CCreatureAction_DragonSwoop@@QAE@PAVCThingCreatureBase@@ABVCCharString@@ABVC3DVector@@22@Z` | `??0CCreatureAction_DragonSwoop@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVC3DVector@@22@Z` | 0x0091B080 | 0x02AF5F10 | none |

7. **Class tables of CAnimFilterBase and CAnimFilterOfGroup** (list of wrong class tables, `table_sweep_2026-12-24`: table 0x0122FFCC, one wrong slot in 0x008D8620). 0x008D8620 and 0x00741B60 had filter classes of their own, one with an invented base `CAnimFilter`. They use engine/CAnimFilterOfGroup.h now, and both tables have all three slots:

| Table | Row | Wrong or missing slots at HEAD | Now |
|---|---|---|---|
| `CAnimFilterBase` 0x0122FFCC (3 slots) | 0x008D8620 | 3 (slot 0 a function where Fable.exe has __purecall, slots 1 and 2 missing) | 0 |
| `CAnimFilterOfGroup` 0x01267568 (3 slots) | 0x008D8620, 0x00741B60 | 3 (slot 0 an invented name, slots 1 and 2 missing) | 0 |
| `NCreatureMode::CModeDragonFireBeam` 0x01285900 (12 slots) | 0x008D8620 | 12 (one slot with an invented name, the others missing) | 0; slot 0 is the compiler's deleting destructor, whose home 0x008E3860 still has a descriptive name |

With the size setting that the shared header has for it, the copy of the deleting destructor of CAnimFilterBase is byte-equal to its home 0x0041CCE4 in these two rows and in 0x008E31A0, where it had 31 bytes instead of 29 at HEAD.

**Class tables of CTCDegradableBarrier** 0x0126A6A4 **and CTCQuestCard** 0x01264C44. The constructors 0x007710D0 and 0x007026A0 modelled the class with one slot (0x007710D0 with a base under the wrong name `CTCCameraCollision`). They use engine/CTCDegradableBase.h and engine/CTCQuestCard.h now and write all 31 and 28 slots of Fable.exe. The deleting destructors in slot 0, 0x00771120 and 0x00702A30, take their real names `??_GCTCDegradableBarrier` (Ego_r.pdb 0x0077EBB0) and `??_GCTCQuestCard` (Ego_r.pdb 0x007245F0, FableWin.pdb 0x02553480) and are Option S thin rows on these units.

**0x00741B60 keeps a class of its own** for `CModeDragonHover` (one slot of 12, as at HEAD). Its whole table 0x0126845C names 0x008D6A30 in slot 5, and that home still has a made-up name. C_MODETAB_2 takes it out again: that kit renames 0x008D6A30 and puts 0x00741B60 on engine/NCreatureMode_CModeDragonHover.h.

**Five tables leave a row**, each with its line in VT_GONE.tsv: 0x007710A0 and 0x00702A50 no longer write the two tables above (0x007710D0 and 0x007026A0 write them), 0x008E31A0 no longer writes `CIntelligentPointer<CThing>` 0x01238C6C (0x008D8620 writes it, right) and `CModeDragonFireBeam` 0x01285900, which a class of its own wrote there (0x008D8620, its constructor, writes it now with the shared class), and 0x008D8620 writes `CAnimFilterBase` in place of the invented `CAnimFilter`.

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x0122FFCC `CAnimFilterBase` | 3 | 1 slot, 1 wrong | right | 0x00741B60 0x008D8620 0x008E31A0 |
| 0x01264C44 `CTCQuestCard` | 28 | 1 slot, 1 unnamed | right | 0x007026A0 0x00702A30 0x00702A50 |
| 0x01267568 `CAnimFilterOfGroup` | 3 | 1 slot, 1 unnamed | right | 0x00741B60 0x008D8620 |
| 0x0126A6A4 `CTCDegradableBarrier` | 31 | 1 slot, 1 unnamed | right | 0x007710A0 0x007710D0 0x00771120 |
| 0x01285900 `NCreatureMode::CModeDragonFireBeam` | 12 | 1 slot, 1 unnamed | 12 slots, 1 unnamed | 0x008D8620 0x008E31A0 |

These 35 tables stay as they are at HEAD: the rows model the class with fewer virtual functions than it has (or with one more), so the table in the object is not the one of Fable.exe. No table is worse than at HEAD, and none is new. "Unnamed" is a slot whose name leads to no landed function. They are open work of the kits that give each class its whole virtual list:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01237F1C `CIntelligentPointer_CThingConst` | 1 | 2 slots, 1 wrong, 1 unnamed | 2 slots, 1 wrong, 1 unnamed | 0x008530B0 0x00853190 |
| 0x01238C6C `CIntelligentPointer<class CThing>` | 1 | 2 slots, 1 wrong, 1 unnamed | 2 slots, 1 wrong, 1 unnamed | 0x00741B60 0x007A7BF0 0x008CE4B0 0x008CE570 0x008D8620 0x008E31A0 |
| 0x0124DCFC `CTCBoastUI` | 28 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x0056AC10 |
| 0x0125A170 `NGraphicAppearance::CAGraphicAppearanceComponent` | 5 | 1 slot, 1 wrong | 1 slot, 1 wrong | 0x0077C3E0 0x0077C7E0 0x007A66A0 0x007E14C0 |
| 0x0125FC54 `CTCTrophy` | 28 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x006DDAE0 0x006DFB40 |
| 0x0126008C `CScriptGameResourceObjectBase` | 2 | 3 slots, 1 wrong | 3 slots, 1 wrong | 0x006E7630 |
| 0x01260EF4 `CScriptGameResourceObjectMovieBase` | 2 | 3 slots, 1 wrong | 3 slots, 1 wrong | 0x006E7630 |
| 0x01260F00 `CScriptGameResourceObjectMovie` | 2 | 3 slots, 1 wrong | 3 slots, 1 wrong | 0x006E7630 0x006E7C90 |
| 0x01266314 `CTCPhysicsNavigator` | 99 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x007266C0 |
| 0x0126845C `NCreatureMode::CModeDragonHover` | 12 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x00741B60 |
| 0x0126AE78 `NGraphicAppearance::CTCGraphicAppearanceSprite{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x0077C3E0 0x0077C7E0 |
| 0x0126AE94 `NGraphicAppearance::CTCGraphicAppearanceSprite{for `CTCBase'}` | 28 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x0077C3E0 0x0077C7E0 |
| 0x0126CB60 `NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x007A66A0 |
| 0x0126CB7C `NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh{for `CTCBase'}` | 28 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x007A66A0 |
| 0x0126FFB4 `NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x007E14C0 |
| 0x0126FFCC `NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes{for `CTCBase'}` | 28 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x007E14C0 |
| 0x01270274 `CTCFineDialogue` | 28 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x007E2730 |
| 0x012759CC `NCameraModes::CScriptModuleSelfTerminateBase` | 9 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008530B0 0x00853190 |
| 0x01275ABC `NCameraModes::CScriptModuleOpenChest` | 9 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008530B0 |
| 0x01275B0C `NCameraModes::CScriptModuleOpenGate` | 9 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x00853190 |
| 0x0127655C `CCreatureActionHero180RunningTurn` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x0085BB10 |
| 0x0127B4D8 `CIntelligentPointer<class CThingGameObject>` | 1 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008BC5E0 |
| 0x0127B87C `CCreatureAction_FinishWillForceSpell` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008BB320 |
| 0x0127CBC4 `CCreatureAction_BuildHealLifeSpell` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008BBE40 |
| 0x0127CD34 `CCreatureAction_FinishHealLifeSpell` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008BBEB0 |
| 0x0127D5BC `CCreatureAction_CastWillReclaimUndeadFollower` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008BC5E0 |
| 0x01280BB4 `CCreatureAction_BriarRoseConcentrateOutof` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008C2CB0 |
| 0x01283E4C `CCreatureAction_CastTimeSpell` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008CDEF0 0x008CDF40 |
| 0x0128439C `CCreatureAction_CastBattleCharge` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008CE340 |
| 0x01284664 `CCreatureAction_BattleChargeImpact` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008CE4B0 |
| 0x012847C4 `CCreatureAction_BattleChargeMiss` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008CE570 |
| 0x01284BDC `CCreatureAction_CastSkillMultiArrow` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008CE900 |
| 0x01288544 `CCreatureAction_DragonFlight` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008F4CB0 0x008F4D60 |
| 0x0128868C `CCreatureAction_DragonRetreat` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008F4EF0 |
| 0x012887D4 `CCreatureAction_DragonSwoop` | 81 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x008F4F40 |

8. **Three constructors of the draft are not in this kit:** 0x008B9150 `CCreatureAction_ScreamerDrainOutOf`, 0x008C5B30 `CCreatureAction_WaspQueenDie` and 0x0090A760 `CCreatureAction_ForcePushInto`. Retail has them inline as well (at 0x008B9010, 0x008C52C0, 0x008C5370 and 0x0090A550), so the home has to become a pick-any copy with the name. They follow in a kit of their own.

9. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x00702A30 | 0x007026A0 |
| 0x00771120 | 0x007710D0 |

10. **5 rows use more shared headers**, with one new header and one new switch each in two others, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CQuestCardDef.h, engine/CTCQuestCard.h, engine/CThing.h, engine/CThingBaseDef.h, fable_string.h | 1: 0x007026A0 |
| engine/CAnimFilterOfGroup.h, fable_string.h | 1: 0x00741B60 |
| engine/CTCCreatureModeManager.h, engine/ETCInterfaceType.h | 1: 0x00742FA0 |
| engine/CTCDegradableBase.h, engine/ETCInterfaceType.h, fable_string.h, rebuild_abi.h | 1: 0x007710D0 |
| engine/NCreatureMode_CModeDragonFireBeam.h | 1: 0x008D8620 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. Callee names that keep a landed spelling different from the PDBs, as at HEAD: 0x007A74A0 `CleanUpEffects` (private in the PDBs) and 0x008BBBA0 `CCreatureAction_CastWillDrainLifeSpell`.

**Rows (55)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x004D29E1 | `CTCPhysicsNavigator_Alloc(CThing *)` | `CTCPhysicsNavigator::Alloc(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x004D2E44 | `CTCQuestCard_Alloc(CThing *)` | `CTCQuestCard::Alloc(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x004D36CE | `CTCTrophy_Alloc(CThing *)` | `CTCTrophy::Alloc(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x004D3E99 | (caller) | own name unchanged; new callee names: 0x007710D0 | |
| 0x004D4488 | `CTCGraphicAppearanceSprite_Alloc(CThing *)` | `NGraphicAppearance::CTCGraphicAppearanceSprite::Alloc(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x004D4D71 | `CTCGraphicAppearanceReplaceableMesh_Alloc(CThing *)` | `NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::Alloc(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x004D5E44 | (caller) | own name unchanged; new callee names: 0x007E14C0 | |
| 0x004D5FAB | `CTCBoastUI_Alloc(long)` | `CTCBoastUI::Alloc(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x004D60A2 | (caller) | own name unchanged; new callee names: 0x007E2730 | |
| 0x0056AC10 | `CTCBoastUI::CTCBoastUI(CThing *)` | `CTCBoastUI::CTCBoastUI(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x006DDAE0 | `CTCTrophy::CTCTrophy(CThing *)` | `CTCTrophy::CTCTrophy(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x006DFB40 | (caller) | own name unchanged; new callee names: none | |
| 0x006E7630 | `CScriptGameResourceObjectMovie::CScriptGameResourceObjectMovie(CGameScriptInterface *, bool)` | `CScriptGameResourceObjectMovie::CScriptGameResourceObjectMovie(CGameScriptInterface &, bool)` | Ego_r.pdb and FableWin.pdb |
| 0x006E7C90 | (caller) | own name unchanged; new callee names: none | |
| 0x007026A0 | `CTCQuestCard::CTCQuestCard(CThing *)` | `CTCQuestCard::CTCQuestCard(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x00702A30 | `CTCQuestCard_scalar_deleting_destructor(CTCQuestCard *, int, unsigned int)` | `CTCQuestCard::deleting destructor(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x00702A50 | (caller) | own name unchanged; new callee names: none | |
| 0x007266C0 | `CTCPhysicsNavigator::CTCPhysicsNavigator(CThing *)` | `CTCPhysicsNavigator::CTCPhysicsNavigator(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x0073A540 | (caller) | own name unchanged; new callee names: 0x008D8620 | |
| 0x00741B60 | `NCreatureMode::CModeDragonHover::CModeDragonHover(CThing *)` | `NCreatureMode::CModeDragonHover::CModeDragonHover(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x00742FA0 | `CModeDragonHover::Alloc(void)` | `NCreatureMode::CModeDragonHover::Alloc(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x007710A0 | (caller) | own name unchanged; new callee names: none | |
| 0x007710D0 | `CTCDegradableBarrier::CTCDegradableBarrier(CThing *)` | `CTCDegradableBarrier::CTCDegradableBarrier(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x00771120 | `CTCDegradableBarrier_scalar_deleting_destructor(CTCDegradableBarrier *, int, unsigned int)` | `CTCDegradableBarrier::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x0077C3E0 | `NGraphicAppearance::CTCGraphicAppearanceSprite::CTCGraphicAppearanceSprite(CThing *)` | `NGraphicAppearance::CTCGraphicAppearanceSprite::CTCGraphicAppearanceSprite(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x0077C7E0 | (caller) | own name unchanged; new callee names: none | |
| 0x007A66A0 | `NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::CTCGraphicAppearanceReplaceableMesh(CThing *)` | `NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::CTCGraphicAppearanceReplaceableMesh(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x007A7BF0 | `CTCBattleCharge::FinishMove(CThingCreatureBase *, bool)` | `CTCBattleCharge::FinishMove(CThingCreatureBase &, bool)` | Ego_r.pdb and FableWin.pdb |
| 0x007A7D10 | (caller) | own name unchanged; new callee names: 0x007A7BF0 | |
| 0x007DDCC0 | (caller) | own name unchanged; new callee names: 0x008F4CB0 | |
| 0x007DDDA0 | (caller) | own name unchanged; new callee names: 0x008F4CB0 | |
| 0x007E14C0 | `NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::CTCGraphicAppearanceMultipleStaticMeshes(CThing ` | `NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::CTCGraphicAppearanceMultipleStaticMeshes(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x007E2730 | `CTCFineDialogue::CTCFineDialogue(CThing *)` | `CTCFineDialogue::CTCFineDialogue(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x008530B0 | `NCameraModes::CScriptModuleOpenChest::CScriptModuleOpenChest(CThing const *, CThing const *, long)` | `NCameraModes::CScriptModuleOpenChest::CScriptModuleOpenChest(CThing const &, CThing const &, long)` | Ego_r.pdb and FableWin.pdb |
| 0x00853190 | `NCameraModes::CScriptModuleOpenGate::CScriptModuleOpenGate(CThing const *, long)` | `NCameraModes::CScriptModuleOpenGate::CScriptModuleOpenGate(CThing const &, long)` | Ego_r.pdb and FableWin.pdb |
| 0x0085BB10 | `CCreatureActionHero180RunningTurn::CCreatureActionHero180RunningTurn(CThingCreatureBase *, C3DVector const &)` | `CCreatureActionHero180RunningTurn::CCreatureActionHero180RunningTurn(CThingCreatureBase &, C3DVector const &)` | Ego_r.pdb and FableWin.pdb |
| 0x0089B110 | (caller) | own name unchanged; new callee names: 0x006E7630 | |
| 0x008BB320 | `CCreatureAction_FinishWillForceSpell::CCreatureAction_FinishWillForceSpell(CThingCreatureBase *, long)` | `CCreatureAction_FinishWillForceSpell::CCreatureAction_FinishWillForceSpell(CThingCreatureBase &, long)` | Ego_r.pdb and FableWin.pdb |
| 0x008BBE40 | `CCreatureAction_BuildHealLifeSpell::CCreatureAction_BuildHealLifeSpell(CThingCreatureBase *, bool)` | `CCreatureAction_BuildHealLifeSpell::CCreatureAction_BuildHealLifeSpell(CThingCreatureBase &, bool)` | Ego_r.pdb and FableWin.pdb |
| 0x008BBEB0 | `CCreatureAction_FinishHealLifeSpell::CCreatureAction_FinishHealLifeSpell(CThingCreatureBase *, bool)` | `CCreatureAction_FinishHealLifeSpell::CCreatureAction_FinishHealLifeSpell(CThingCreatureBase &, bool)` | Ego_r.pdb and FableWin.pdb |
| 0x008BC5E0 | `CCreatureAction_CastWillReclaimUndeadFollower::CCreatureAction_CastWillReclaimUndeadFollower(CThingCreatureBas` | `CCreatureAction_CastWillReclaimUndeadFollower::CCreatureAction_CastWillReclaimUndeadFollower(CThingCreatureBase &, CThingGameObject &)` | Ego_r.pdb and FableWin.pdb |
| 0x008C2CB0 | `CCreatureAction_BriarRoseConcentrateOutof::CCreatureAction_BriarRoseConcentrateOutof(CThingCreatureBase *, CTh` | `CCreatureAction_BriarRoseConcentrateOutof::CCreatureAction_BriarRoseConcentrateOutof(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb and FableWin.pdb |
| 0x008CDEF0 | `CCreatureAction_CastTimeSpell::CCreatureAction_CastTimeSpell(CThingCreatureBase *, bool, CCharString const &)` | `CCreatureAction_CastTimeSpell::CCreatureAction_CastTimeSpell(CThingCreatureBase &, bool, CCharString const &)` | Ego_r.pdb and FableWin.pdb |
| 0x008CDF40 | `CCreatureAction_CastTimeSpell::CCreatureAction_CastTimeSpell(CThingCreatureBase *, CCharString const &)` | `CCreatureAction_CastTimeSpell::CCreatureAction_CastTimeSpell(CThingCreatureBase &, CCharString const &)` | Ego_r.pdb and FableWin.pdb |
| 0x008CE340 | `CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge(CThingCreatureBase *, C3DVector const &, fl` | `CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge(CThingCreatureBase &, C3DVector const &, float, long)` | Ego_r.pdb and FableWin.pdb |
| 0x008CE4B0 | `CCreatureAction_BattleChargeImpact::CCreatureAction_BattleChargeImpact(CThingCreatureBase *, CIntelligentPoint` | `CCreatureAction_BattleChargeImpact::CCreatureAction_BattleChargeImpact(CThingCreatureBase &, CIntelligentPointer<CThing>, CIntelligentPointer<CThing>)` | Ego_r.pdb and FableWin.pdb |
| 0x008CE570 | `CCreatureAction_BattleChargeMiss::CCreatureAction_BattleChargeMiss(CThingCreatureBase *, CIntelligentPointer<C` | `CCreatureAction_BattleChargeMiss::CCreatureAction_BattleChargeMiss(CThingCreatureBase &, CIntelligentPointer<CThing>, CIntelligentPointer<CThing>)` | Ego_r.pdb and FableWin.pdb |
| 0x008CE900 | `CCreatureAction_CastSkillMultiArrow::CCreatureAction_CastSkillMultiArrow(CThingCreatureBase *, long)` | `CCreatureAction_CastSkillMultiArrow::CCreatureAction_CastSkillMultiArrow(CThingCreatureBase &, long)` | Ego_r.pdb and FableWin.pdb |
| 0x008D8620 | `NCreatureMode::CModeDragonFireBeam::CModeDragonFireBeam(CThing *)` | `NCreatureMode::CModeDragonFireBeam::CModeDragonFireBeam(CThing &)` | Ego_r.pdb and FableWin.pdb |
| 0x008E31A0 | (caller) | own name unchanged; new callee names: none | |
| 0x008E8760 | (caller) | own name unchanged; new callee names: 0x008C2CB0 | |
| 0x008F4CB0 | `CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase *, CCharString const &)` | `CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase &, CCharString const &)` | Ego_r.pdb and FableWin.pdb |
| 0x008F4D60 | `CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase *, CCharString const &, C3DVecto` | `CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase &, CCharString const &, C3DVector const &)` | Ego_r.pdb and FableWin.pdb |
| 0x008F4EF0 | `CCreatureAction_DragonRetreat::CCreatureAction_DragonRetreat(CThingCreatureBase *, CCharString const &)` | `CCreatureAction_DragonRetreat::CCreatureAction_DragonRetreat(CThingCreatureBase &, CCharString const &)` | Ego_r.pdb and FableWin.pdb |
| 0x008F4F40 | `CCreatureAction_DragonSwoop::CCreatureAction_DragonSwoop(CThingCreatureBase *, CCharString const &, C3DVector ` | `CCreatureAction_DragonSwoop::CCreatureAction_DragonSwoop(CThingCreatureBase &, CCharString const &, C3DVector const &, C3DVector const &, C3DVector const &)` | Ego_r.pdb and FableWin.pdb |

**Own functions.** All 55 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at b372828d21: pre-check PASS; step 4: 56 of 56 graded; step 4c: 378 references, 0 BAD, 5 stand-in names as at HEAD; step 4d: 55 rows, 0 differ; step 6b: exit code 0, 0 clashes, 2 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 20 OK, 35 BETTER. Behaviour tests, `logs/kit_tests.log`: 55 rows, 0 not PASS.

**Used copies.** The tool `usedcopies.py` prints two NONAME lines. Both name the home's own landed name, which has no line in `reloc_bindings.tsv` yet: 0x007026A0 (copy of 0x00702A30) calls `??1CTCQuestCard@@UAE@XZ`, the name of 0x00702A50, and 0x007710D0 (copy of 0x00771120) calls `??1CTCDegradableBase@@UAE@XZ`, the name of 0x007710A0. Eleven copies differ from their homes, all unchanged from HEAD; five of them are used, in the rows named under "Open". No outside copy of a new name differs. Step 6b also lists two pairs that HEAD has: 0x008530B0 and 0x00853190 hold a copy of the constructor 0x00852490 `CScriptModuleSelfTerminateBase`, a strong function.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** Two constructors write their class tables with a class of their own, slot 0 under an invented name and the other slots missing, as at HEAD: 0x006DDAE0 (`CTCTrophy`, table 0x0125FC54, 28 slots) and 0x0077C3E0 (`CTCGraphicAppearanceSprite`, tables 0x0126AE94 with 28 and 0x0126AE78 with 5 slots). The tables of 0x0077C3E0 are cured in the kit that follows C_CTCTAB_3, that of 0x006DDAE0 in a later table kit of the same builder (CB3), whose list has all three. The two callee names of the section on signatures. Five rows write a deleting destructor or an adjuster function for a class table that differs from its home, as at HEAD; the row models the class with too little of it, and the kits that give each class its whole virtual list cure them: 0x006E7630 (homes 0x006E70A0, 0x006E7BD0), 0x0077C3E0 (0x0077C4D0), 0x007A66A0 (0x007A6760), 0x007A7BF0 (`CIntelligentPointer<CThing>`), 0x007E14C0 (0x007E15C0).

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 11 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 5 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 6.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 1: 0x006E7630 | none |
| `??_GCScriptGameResourceObjectBase@@UAEPAXI@Z` | 0x006E70A0 | 1: 0x006E7630 | 0x006E7630 |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 1: 0x006E7630 | 0x006E7630 |
| `?v00@CTCGraphicAppearanceSprite@NGraphicAppearance@@WM@AEXXZ` | 0x0077C4D0 | 1: 0x0077C3E0 | 0x0077C3E0 |
| `?v00@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@WM@AEXXZ` | 0x007A6760 | 1: 0x007A66A0 | 0x007A66A0 |
| `?v00@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@WM@AEXXZ` | 0x007E15C0 | 1: 0x007E14C0 | 0x007E14C0 |
| `?GetPItem@?$CIntelligentPointer@VCThing@@@@QBEPAVCThing@@XZ` | 0x00A01B50 | 3: 0x008CE4B0 0x008CE570 0x008CE900 | none |
| `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | 0x0048550C | 1: 0x008CE900 | none |
| `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | 0x00485033 | 1: 0x008CE900 | none |

One more used copy differs and is not counted in the table: `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` in 0x007A7BF0, as at HEAD. It is named under "Open" and remains open work too.

## Landing

- Queue subject: `land: component and action constructors take the PDB references, 55 rows (C_SIG_1)`
- Body: `Constructors of components, creature actions and script modules had landed with pointers where both PDBs have references. Each one changes together with all its landed callers. The factories of the component registry carry their PDB names CLASS::Alloc(CThing&).`
