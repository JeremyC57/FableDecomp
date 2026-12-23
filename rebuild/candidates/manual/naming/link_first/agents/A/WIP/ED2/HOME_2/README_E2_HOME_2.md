# E2_HOME_2: 80 landed functions become pick-any homes

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`), groups HOME, HOME_SAME and HOME_EQUAL. 80 rows; no header, flag or test changes.
Built with `respell_batch.py prep / build --model` at 871dca389a; every check below ran on that commit.

## 1. What changes, and why

**Problem.** Each of these functions is landed as a strong definition, while other landed objects hold pick-any copies of it. The link then reports a double definition. In retail every object that used the function had a pick-any copy.

**Edit.** The definition becomes `inline`, and a small helper in an anonymous namespace refers to it, so that the object still emits it. This is the confirmed rule 3 form (a), "inline + address-of scaffolding helper", as in E2_HOME_1. The helper is never called.

**Home changes: 0x004131A0, 0x004131D0, 0x00415E50, 0x0041C800, 0x0042F7C1, 0x00431061, 0x00431102, 0x00431493, 0x00431BE0, 0x0043314A, 0x00433F90, 0x004340D0, 0x00434240, 0x00434870, 0x00436D30, 0x0043E3D0, 0x00441380, 0x00447BB0, 0x0044C146, 0x0044C301, 0x0044C317, 0x0044C368, 0x0044C37E, 0x0044C394, 0x0044C3D8, 0x0044C5BD, 0x0044C5D3, 0x0044C5E9, 0x0044C5FF, 0x0044C615, 0x0044C62B, 0x0044C641, 0x0044C657, 0x0044C66D, 0x0044C683, 0x0044C699, 0x0044F607, 0x00454EFF, 0x00455572, 0x004556B8, 0x0045654C, 0x00456802, 0x0045686D, 0x00456DE3, 0x004579F7, 0x00457EFD, 0x00457F73, 0x004588FB, 0x00458C87, 0x0045933D, 0x00459537, 0x0045956C, 0x004595FF, 0x004596EE, 0x0045974E, 0x00459783, 0x00466813, 0x0046A130, 0x0046F1B4, 0x00473046, 0x0047318D, 0x004784B3, 0x0047BDE0, 0x00485400, 0x00487520, 0x004935F8, 0x004B73A0, 0x004C4160, 0x004D324B, 0x004D3291, 0x0050B420, 0x0052ADA0, 0x00579C35, 0x006E6B60, 0x006F46D0, 0x006F4990, 0x006F5610, 0x006F5650, 0x006F5AC0, 0x0070B930**

Why each may be pick-any (the table names it per row):
- 67: compiler-generated in Ego_r.pdb and FableWin.pdb (type record flag)
- 5: template functions, pick-any by the compiler's own rule
- 1: taken from different objects by two builds
- 5: one object only, and it is not the class's own
- 0x0041C800: static function of STLport's tree node, inline in _tree.h
- 0x00487520: place in another object: 0x0087C580 in player_global_event.obj (home from player.obj); on the MAY list since E2_HOME_1

75 of the 80 are stated in HOME_CHANGE.tsv; the others are templates.

**Copies.** Step 6b compares every pick-any copy of these names in the other landed objects with the home: 199 are equal, 55 differ. 16 homes have differing copies; 64 have equal ones only; 0 have no copy at all.

| Home | Function | Why | Equal copies | Differing copies (used) |
|---|---|---|---|---|
| 0x004131A0 | `??0CMainGameComponentInit@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004131D0 | `??1CMainGameComponentInit@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x00415E50 | `??0CNetworkServer@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0041C800 | `?_S_maximum@_Rb_tree_node_base@std@@SAPAU12@PAU12@@Z` | static function of STLport's tree node, inline in _tree.h | 23 | 1 (0) |
| 0x0042F7C1 | `??1CEngineInit@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00431061 | `??$Transfer@M@CPersistContext@@QAEXAAM@Z` | template | 0 | 2 (0) |
| 0x00431102 | `??$Transfer@J@CPersistContext@@QAEXAAJ@Z` | template | 0 | 5 (0) |
| 0x00431493 | `??$TransferMap@JVCCharString@@@CPersistContext@@QAEXAAV?$map@VCCharString@@JU?$less@VCCharString@@@s` | template | 0 | 1 (0) |
| 0x00431BE0 | `??0CUIIconsDef@NUISystem@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0043314A | `??$Transfer@_N@CPersistContext@@QAEXAA_N@Z` | template | 0 | 3 (0) |
| 0x00433F90 | `??0CEngineDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004340D0 | `??0CEngineVideoOptionsDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00434240 | `??0CConfigOptionsDefaultsDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00434870 | `?Update@CFadeInFadeOutBase@@QAEXM@Z` | two builds took it from different objects: subtitle_renderer.obj (Ego_d, FableWin), display_engine.obj (Ego_r) | 2 | 1 (1) |
| 0x00436D30 | `??0CEngineManager@@QAE@XZ` | compiler-generated | 5 | 0 (0) |
| 0x0043E3D0 | `??1CSetTextInfo@CSubtitleRenderer@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00441380 | `??1CManager@NHeroInformationScreens@@QAE@XZ` | compiler-generated | 3 | 0 (0) |
| 0x00447BB0 | `??0CSavedInputEvent@@QAE@XZ` | compiler-generated | 4 | 0 (0) |
| 0x0044C146 | `??0CPhysicsDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C301 | `??0CSpecialAbilitiesDrainLifeDataDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C317 | `??0CSpecialAbilitiesForcePushDataDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C368 | `??0CContextSensitiveItemDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0044C37E | `??0CBonusItemDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C394 | `??0CHeroTitleDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C3D8 | `??0CHairCardDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C5BD | `??0CDragonActionSwoopDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C5D3 | `??0CDragonActionNapalmDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C5E9 | `??0CDragonActionHoverDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0044C5FF | `??0CAugmentationDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C615 | `??0CAbilityDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C62B | `??0CJackDragonDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C641 | `??0CBriarRoseDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C657 | `??0CSnowTrollDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C66D | `??0CGuildMasterDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C683 | `??0CSummonerDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044C699 | `??0CExplosiveTrailDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0044F607 | `??0CThingMultiArrowShotDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x00454EFF | `??0CThingSwitchDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x00455572 | `??0CInventoryCategoryDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004556B8 | `??0CMessageEventDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0045654C | `??0CCameraModeDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00456802 | `??0CCameraManagerSetDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0045686D | `??0CHeroPostcardGeneratorDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x00456DE3 | `??0CCombatDialogueDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004579F7 | `??0CSpecialAbilitiesGhostSwordDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00457EFD | `??0CSpecialAbilitiesDrunkennessDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00457F73 | `??0CSpecialAbilitiesThunderLightningStormDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004588FB | `??0CLightningDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00458C87 | `??0CMeleeCombatKnockdownEffects@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0045933D | `??0CCreatureAbilityDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00459537 | `??0CThingGroupDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0045956C | `??0CPlayerDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004595FF | `??0CPlayerMovementDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004596EE | `??0CSimBuildingDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0045974E | `??0CEngineThemeGroupDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00459783 | `??0CEngineThemeDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00466813 | `??$TransferMap@MW4EHeroTrainableStatType@@@CPersistContext@@QAEXAAV?$map@W4EHeroTrainableStatType@@M` | template | 0 | 1 (0) |
| 0x0046A130 | `??0CAppearanceDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0046F1B4 | `??0CAbilityButtonGuiDef@@QAE@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x00473046 | `??4CEnvironmentThemeDef@@QAEAAV0@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x0047318D | `??0CEnvironmentThemeDef@@QAE@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x004784B3 | `??0CAppearanceModifierScalingDef@@QAE@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x0047BDE0 | `??0CQuestDesc@CHeroLogBook@@QAE@ABV01@@Z` | compiler-generated | 0 | 4 (0) |
| 0x00485400 | `??0CMemoryDataInputStream@@QAE@XZ` | one object, not the class's own: tc_in_game_menu.obj (Ego_r, FableWin) | 8 | 2 (2) |
| 0x00487520 | `?IsMainPlayer@CPlayer@@QBE_NXZ` | place in another object: 0x0087C580 in player_global_event.obj (home from player.obj); on the MAY list since E2_HOME_1 | 0 | 6 (0) |
| 0x004935F8 | `??0CEmbeddedGraphic@CSubtitleRenderer@@QAE@ABV01@@Z` | compiler-generated | 1 | 0 (0) |
| 0x004B73A0 | `??0CBoast@CQuestManager@@QAE@ABV01@@Z` | compiler-generated | 2 | 0 (0) |
| 0x004C4160 | `??1CPrimitive@NGraphicAppearance@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D324B | `??0CBuyHouseDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004D3291 | `??0CWifeDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0050B420 | `??0CWADBank@@QAE@XZ` | compiler-generated | 0 | 2 (0) |
| 0x0052ADA0 | `??0CCompressorZlib@@QAE@XZ` | one object, not the class's own: FableWin thing_manager.obj | 29 | 2 (0) |
| 0x00579C35 | `??0SExpSpendUndo@@QAE@ABU0@@Z` | compiler-generated | 4 | 5 (5) |
| 0x006E6B60 | `??0CScriptConversation@@QAE@ABV0@@Z` | compiler-generated | 0 | 1 (1) |
| 0x006F46D0 | `??0CDefendingCombatantInfo@@QAE@ABV0@@Z` | compiler-generated | 2 | 0 (0) |
| 0x006F4990 | `??0CCombatantInfo@@QAE@ABU0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x006F5610 | `??0CCreatureAction_ScreamerAdvance@@QAE@XZ` | one object, not the class's own: FableWin creature_action_register.obj | 18 | 0 (0) |
| 0x006F5650 | `??0CCreatureAction_ScreamerBackOff@@QAE@XZ` | one object, not the class's own: FableWin creature_action_register.obj | 18 | 0 (0) |
| 0x006F5AC0 | `??0CCreatureAction_HobbeSpellcasterFire@@QAE@XZ` | one object, not the class's own: FableWin creature_action_register.obj | 0 | 18 (0) |
| 0x0070B930 | `??1CCompleteAnimation@CAnimateThing@@QAE@XZ` | compiler-generated | 0 | 1 (0) |

**Names.** 6 of the homes called a made-up name although the callee is landed under its PDB name. They now stand on the shared headers and call the landed names; a pick-any home that stands first in the link must not bring such a name along.

| Row | Old callee name | Landed name |
|---|---|---|
| 0x00485400 | `??0CBase_00993b20@@QAE@XZ` | `??0CDataInputStream@@QAE@XZ` |
| 0x00579C35 | `??0CLongList@@QAE@ABU0@@Z` | `??0?$list@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z` |
| 0x006F46D0 | `??0CAttackerMap@@QAE@ABU0@@Z` | `??0?$map@_KPAVCThingCreatureBase@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@3@@std@@QAE@ABV01@@Z` |
| 0x006F46D0 | `??0CCombatRingVector@@QAE@ABU0@@Z` | `??0?$vector@VCCombatRing@CDefendingCombatantInfo@@V?$allocator@VCCombatRing@CDefendingCombatantInfo@@@std@@@std@@QAE@ABV01@@Z` |
| 0x006F4990 | `??0CCountedPointerSequenceVector@@QAE@ABU0@@Z` | `??0?$vector@V?$CCountedPointer@VCCombatSequenceBase@@@@V?$allocator@V?$CCountedPointer@VCCombatSequenceBase@@@@@std@@@std@@QAE@ABV01@@Z` |
| 0x006F5610 | `??0C3DAnimFileHelpersChunk@N_008bfce0@@QAE@XZ` | `??0CCreatureAction_StrafeForward@@QAE@XZ` |
| 0x006F5650 | `??0C3DAnimFileHelpersChunk@N_008bfd40@@QAE@XZ` | `??0CCreatureAction_StrafeBackward@@QAE@XZ` |

- 0x00485400: the same new name as in account C's plan C3. C renamed the local base class; here the local classes go and the shared header `engine/CMemoryDataInputStream.h` comes in.
- 0x00579C35, 0x006F46D0, 0x006F5610, 0x006F5650: only the shared header stands in the row; the constructor is the implicit one. The class tables that 0x006F5610 and 0x006F5650 emit had one slot at HEAD and are now complete and right (81 slots, GATE2 OK).
- 0x006F4990: on the shared header `engine/CCombatantInfo.h`, with the constructor written out. The implicit form gives the same bytes, but it brings a copy of `~CDefendingCombatantInfo` that differs from its home 0x006F48A0.
- **Two rows keep a made-up name**: 0x0050B420 (`CBase_009d5f80`, account C's plan C3 asks for `CBankFileAsync`) and 0x006F5AC0 (`N_008bfa40::C3DAnimFileHelpersChunk`, landed `CCreatureAction_GenericFireProjectileWeapon`). With the shared headers both give retail's bytes, but their class tables then stop the gate: 0x0050B450, 0x009CC9F0 and 0x006F88E0 are landed under names that the table does not want. Those rows need their names first.
- 0x0070B930 calls `CAnimSetList::clear`, while 0x0070B8A0 is landed under the made-up name `CRetailList_0070b8a0::Clear`. Neither is the retail name. I left both.

## 2. Differing copies that stay

All 55 behave like the home (owner, 2026-12-23: harmless copies may stay). The kit changes none of these objects. 9 are used by the code of their object; those that step 6b would stop stand in DIFFCOPY_REF.tsv. "Not used" means that nothing in the object refers to the copy.

| Home | Copies in the objects of | Used | Shown by |
|---|---|---|---|
| 0x0041C800 | 0x0045D7FE | no | my emulator run: same, 84 runs, every block ran (home/copy 4/4 4/4), 3 of 3 of the mistakes put in were found |
| 0x00431061 | 0x006D8F10 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 12 of the mistakes put in were found (not found: a wrong +36 lea ecx, [esp + 0xc] before a call; the callee overwrites ecx at once and never reads it) |
| 0x00431061 | 0x00830FE0 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 12 of the mistakes put in were found (not found: a wrong +34 lea ecx, [esp + 0x10] before a call; the callee overwrites ecx at once and never reads it) |
| 0x00431102 | 0x00520670 0x00521620 0x00524290 0x00524EC0 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 12 of the mistakes put in were found (not found: a wrong +34 lea ecx, [esp + 0x10] before a call; the callee overwrites ecx at once and never reads it) |
| 0x00431102 | 0x00675E20 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 12 of the mistakes put in were found (not found: a wrong +36 lea ecx, [esp + 0xc] before a call; the callee overwrites ecx at once and never reads it) |
| 0x00431493 | 0x00675E20 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 11 of the mistakes put in were found |
| 0x0043314A | 0x004C84B0 0x004CA390 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 12 of the mistakes put in were found (not found: a wrong +36 lea ecx, [esp + 0x10] before a call; the callee overwrites ecx at once and never reads it) |
| 0x0043314A | 0x00675E20 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 12 of the mistakes put in were found (not found: a wrong +38 lea ecx, [esp + 0xc] before a call; the callee overwrites ecx at once and never reads it) |
| 0x00434870 | 0x0048E78E | yes | my emulator run: same, 90 runs, every block ran (home/copy 10/10 11/11), 5 of 5 of the mistakes put in were found |
| 0x00466813 | 0x00675E20 | no | my emulator run: same, 89 runs, every block ran (home/copy 5/5 5/5), 11 of 11 of the mistakes put in were found |
| 0x0047BDE0 | 0x0047C290 0x0047C2E0 0x0047CCD0 0x0047CDE0 | no | the home's bytes, checked against Fable.exe: every address in it is the home's, only under another name in that row |
| 0x00485400 | 0x0047F58B 0x00597228 | yes | every block ran, 90 runs, blocks 1/1 1/1 (RS4, COVERAGE.tsv) |
| 0x00487520 | 0x00487AA0 0x00487BD0 0x004888C0 0x00489D40 0x0048A210 0x0087C580 | no | every block ran, 86 runs, blocks 1/1 1/1 (RS4, COVERAGE.tsv) |
| 0x0050B420 | 0x004FDAB0 0x00502170 | no | the home's bytes, checked against Fable.exe: every address in it is the home's, only under another name in that row |
| 0x0052ADA0 | 0x009967E0 0x00996A40 | no | the home's bytes, checked against Fable.exe: every address in it is the home's, only under another name in that row |
| 0x00579C35 | 0x00579CDE 0x00579E1B 0x00579E4E 0x00579FD8 0x0057A060 | yes | every block ran, 48 runs, blocks 1/1 1/1 (RS4, COVERAGE.tsv) |
| 0x006E6B60 | 0x006E61A0 | yes | the home's bytes, checked against Fable.exe: every address in it is the home's, only under another name in that row |
| 0x006F5AC0 | 0x006F5C10 | no | the home's bytes, checked against Fable.exe: every address in it is the home's, only under another name in that row |
| 0x0070B930 | 0x0070E710 | no | the home's bytes, checked against Fable.exe: every address in it is the home's, only under another name in that row |
| 0x006F5AC0 | 0x006F7E20 0x006F7E60 0x006F7E80 0x006F7EA0 0x006F7EE0 0x006F7F20 0x006F7F50 0x006F7F70 0x006F7FF0 0x006F8050 0x006F8070 0x006F8090 0x006F80B0 0x006F80D0 0x006F8140 0x006F81D0 0x006F81F0 | no | the home's bytes, checked against Fable.exe: every address in it is the home's, only under another name in that row (thin row of 0x006F5C10) |

**Link order.** `order_link.py` read all 55 pairs: in 3 the home stands later than the copy. No ring. Please add them to `rebuild/oracles/link_order_first.tsv` with `order_link.py --write 0050b420:004fdab0 0050b420:00502170 006e6b60:006e61a0`.

## 3. Checks

- Strict leaf: 85 of 85 (the 80 rows and 5 that include one of them). Own functions: bytes as in HEAD's objects, references too except the 7 callee names above; the selection changes.
- Behaviour tests: 80 rows, 0 not PASS. No test was changed.
- Pre-check: KIT_E2_HOME_2_PRECHECK_PASS, 7 tracker moves: 0x00579A1C split_fixable to agree_pdb, 0x006F19F0 split_fixable to agree_pdb, 0x006F33A0 split_fixable to agree_pdb, 0x006F43C0 split_fixable to agree_pdb, 0x008BFCE0 split_fixable to agree_pdb, 0x008BFD40 split_fixable to agree_pdb, 0x00993B20 split_fixable to agree_pdb.
- Call targets: 187 references, 0 bad, 4 stand-in. Pick-any copies (gate step 5): PASS. Orphaned names: 0.
- Class tables: 59 objects compared with HEAD's, 0 refused. Wrong entries that stood there at HEAD are still there; they are not part of this kit.
- As at HEAD: the object of 0x004C4160 also holds a pick-any copy of `??1CEnginePrimitiveHandle@@UAE@XZ`, whose home 0x0041C4A0 is strong.

## 4. Not done, and left open

- The full gate and a whole link were not run by me.
- I did not try to remove the differing copies from the other objects.
- 0x005B1E5A and 0x005DA240 (`GetSubDef` templates) are not in this or the next home kits: other rows hold copies of them that behave differently. They follow with 0x005130A0.
- Ten written constructors of the list stay strong (0x00493AC2 0x0049D000 0x005508D0 0x0069DF80 0x006AF570 0x0073E9D0 0x0076DE20 0x0077BD70 0x0082C4C0 0x008AC3C0).

## Landing
- Queue subject: `land: 80 functions become pick-any homes (E2_HOME_2)`
- Body: `Name-risk work, research list RS4. In retail these functions were written by the compiler, were templates, or stood inline in a header, but their landed rows defined them strongly beside the copies in other objects. Own functions keep their bytes. 6 homes also call the landed names instead of made-up ones. 55 copies with other bytes or names and the same behaviour stay in other landed objects.`
