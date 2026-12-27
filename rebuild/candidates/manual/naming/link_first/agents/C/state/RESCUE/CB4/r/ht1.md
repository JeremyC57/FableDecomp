`*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.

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
