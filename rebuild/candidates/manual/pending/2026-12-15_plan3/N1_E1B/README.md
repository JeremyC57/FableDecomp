# PLAN3 kit N1_E1B: 77 RTTI deleting destructors become Option S thin rows of the units both PDBs put them in (E1 bulk)

Staged and gated; nothing is landed. PLAN3 family E1, N1 round 9: the first bulk kits after the N1_E1A pilot (38 / 40). Same route, same scripts
(`tools_used/`), K02's shape. Gated on the origin tip `c1a93d51d6` (`logs/GATED_AT.txt`, `logs/land_check.log`); the last line is `KIT_N1_E1B_GATES_PASS`.

**Tracker moves: 79** (EXPECTED_MOVES.tsv = tracker): 77 rtti_identified -> agree_pdb, 2 split_fixable -> agree_pdb.

**Pool and result.** These are the 154 screen-clean, sound-map-pair E1 rows N1_E1A's selection did not pick (its funnel: 304 EQ, 290 PDB
membership, 289 not in a pending kit, 232 clean, 194 with sound map pairs). They were re-screened at the tip `eae406f5fe`, with fresh compiles:
154 / 154 clean, every map pair sound. The added parent vtgate2 slot check (the E1 slot must read OK) holds one row, 0x008E4D00. Its parent
0x008DFF50 puts `?v00@CCreatureAction_ForcePushOutOf@@UAEXXZ` in slot 0, the K02b case; it has a T3 line in N1_E1B and is not built.
The 153 left are split by address: N1_E1B takes the first 77 (0x0044F883..0x008BE1F0) and N1_E1C the other 76 (0x008BFFC0..0x00BACDE0). Both are
built from the same screen. **Bulk result: 154 opened, 153 passed, 1 failed (vftable slot), 0 unopened.**

**Extra moves.** Some deleted table lines were stand-in destructor names that only the old row bound at a callee address, as with
0x00953470 in N1_E1A. With them gone, that callee address keeps only its PDB spelling, and the tracker reads it agree_pdb (listed in
EXPECTED_MOVES). Where the line was the callee row's own self, it is rewitnessed to that row instead of deleted (0x00458B9D
`??1CHeroCombatDef@@UAE@XZ`; the gate's residual census stopped the first build on it).

**Protected deleting destructors.** Where the RTTI class declares a protected virtual destructor, its leaf is `??_G<Class>@@MAEPAXI@Z`, read
from the RTTI name and the parent's COMDAT (in N1_E1C: 0x008FE105 CAIStateGroup_HoverMovementBase).


## Rows (in place; was -> now, parent unit, the one PDB object both Ego_r and FableWin give the destructor and the parent's own function)

| address | was (old self) | now | parent unit | PDB object | `??_G` in | `??_E` in |
|---|---|---|---|---|---|---|
| 0x0044F883 | `?ScalarDeletingDestructor@CSpecialAbilitiesDrainLifeDataDef@@QAEPAXI@Z` | `??_GCSpecialAbilitiesDrainLifeDataDef@@UAEPAXI@Z` | 0x0044F85F | definition_manager.obj | FableWin | Ego_d |
| 0x0044F8C9 | `?ScalarDeletingDestructor@CSpecialAbilitiesForcePushDataDef@@QAEPAXI@Z` | `??_GCSpecialAbilitiesForcePushDataDef@@UAEPAXI@Z` | 0x0044F8A5 | definition_manager.obj | FableWin | Ego_d |
| 0x0044F90F | `?ScalarDeletingDestructor@CCreatureStatsDef@@QAEPAXI@Z` | `??_GCCreatureStatsDef@@UAEPAXI@Z` | 0x0044F8EB | definition_manager.obj | Ego_d | FableWin |
| 0x0044FA19 | `?ScalarDeletingDestructor@CHeroTitleDef@@QAEPAXI@Z` | `??_GCHeroTitleDef@@UAEPAXI@Z` | 0x0044F9F5 | definition_manager.obj | FableWin | Ego_d |
| 0x0044FABA | `?CHairCardDef_scalar_deleting_destructor@@YIPAXPAVCHairCardDef@@HI@Z` | `??_GCHairCardDef@@UAEPAXI@Z` | 0x0044FA96 | definition_manager.obj | FableWin | Ego_d |
| 0x0044FE5F | `?ScalarDeletingDestructor@CDragonActionSwoopDef@@QAEPAXI@Z` | `??_GCDragonActionSwoopDef@@UAEPAXI@Z` | 0x0044FE3B | definition_manager.obj | Ego_d | FableWin |
| 0x0044FEA5 | `?ScalarDeletingDestructor@CDragonActionNapalmDef@@QAEPAXI@Z` | `??_GCDragonActionNapalmDef@@UAEPAXI@Z` | 0x0044FE81 | definition_manager.obj | FableWin | Ego_r |
| 0x0044FF77 | `?ScalarDeletingDestructor@CAbilityDef@@QAEPAXI@Z` | `??_GCAbilityDef@@UAEPAXI@Z` | 0x0044FF53 | definition_manager.obj | Ego_d | FableWin |
| 0x0044FFBD | `?ScalarDeletingDestructor@CJackDragonDef@@QAEPAXI@Z` | `??_GCJackDragonDef@@UAEPAXI@Z` | 0x0044FF99 | definition_manager.obj | Ego_d | FableWin |
| 0x00450003 | `?ScalarDeletingDestructor@CBriarRoseDef@@QAEPAXI@Z` | `??_GCBriarRoseDef@@UAEPAXI@Z` | 0x0044FFDF | definition_manager.obj | Ego_d | FableWin |
| 0x00450049 | `?ScalarDeletingDestructor@CSnowTrollDef@@QAEPAXI@Z` | `??_GCSnowTrollDef@@UAEPAXI@Z` | 0x00450025 | definition_manager.obj | Ego_d | FableWin |
| 0x004500D5 | `?ScalarDeletingDestructor@CSummonerDef@@QAEPAXI@Z` | `??_GCSummonerDef@@UAEPAXI@Z` | 0x004500B1 | definition_manager.obj | FableWin | Ego_d |
| 0x0045011B | `?ScalarDeletingDestructor@CExplosiveTrailDef@@QAEPAXI@Z` | `??_GCExplosiveTrailDef@@UAEPAXI@Z` | 0x004500F7 | definition_manager.obj | Ego_d | FableWin |
| 0x00450B79 | `?CThingMultiArrowShotDef_scalar_deleting_destructor@@YIPAXPAVCThingMultiArrowShotDef@@HI@Z` | `??_GCThingMultiArrowShotDef@@UAEPAXI@Z` | 0x00450B55 | definition_manager.obj | Ego_d | FableWin |
| 0x00458B81 | `?CHeroCombatDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCHeroCombatDef@@UAEPAXI@Z` | 0x00458AA7 | definition_manager.obj | Ego_d | Ego_r,FableWin |
| 0x004D7BC5 | `?CWifeDef_scalar_deleting_destructor@@YIPAXPAVCWifeDef@@HI@Z` | `??_GCWifeDef@@UAEPAXI@Z` | 0x004D7BA1 | tc_register.obj | Ego_d | FableWin |
| 0x004D7C0B | `?CDoorDef_scalar_deleting_destructor@@YIPAXPAVCDoorDef@@HI@Z` | `??_GCDoorDef@@UAEPAXI@Z` | 0x004D7BE7 | tc_register.obj | Ego_d | FableWin |
| 0x004D7C51 | `?CKickableDef_scalar_deleting_destructor@@YIPAXPAVCKickableDef@@HI@Z` | `??_GCKickableDef@@UAEPAXI@Z` | 0x004D7C2D | tc_register.obj | Ego_d | FableWin |
| 0x004D7C97 | `?CLightDef_scalar_deleting_destructor@@YIPAXPAVCLightDef@@HI@Z` | `??_GCLightDef@@UAEPAXI@Z` | 0x004D7C73 | tc_register.obj | Ego_d | FableWin |
| 0x004D7D23 | `?CHeroDef_scalar_deleting_destructor@@YIPAXPAVCHeroDef@@HI@Z` | `??_GCHeroDef@@UAEPAXI@Z` | 0x004D7CFF | tc_register.obj | FableWin | Ego_d |
| 0x004D7EDA | `?CPerceivedThingDef_scalar_deleting_destructor@@YIPAXPAVCPerceivedThingDef@@HI@Z` | `??_GCPerceivedThingDef@@UAEPAXI@Z` | 0x004D7EB6 | tc_register.obj | Ego_d | FableWin |
| 0x004D7F20 | `?CStealthDef_scalar_deleting_destructor@@YIPAXPAVCStealthDef@@HI@Z` | `??_GCStealthDef@@UAEPAXI@Z` | 0x004D7EFC | tc_register.obj | FableWin | Ego_d |
| 0x004D80C2 | `?CExplodingObjectDef_scalar_deleting_destructor@@YIPAXPAVCExplodingObjectDef@@HI@Z` | `??_GCExplodingObjectDef@@UAEPAXI@Z` | 0x004D809E | tc_register.obj | Ego_d | FableWin |
| 0x004D837E | `?CEnemyDef_scalar_deleting_destructor@@YIPAXPAVCEnemyDef@@HI@Z` | `??_GCEnemyDef@@UAEPAXI@Z` | 0x004D835A | tc_register.obj | Ego_d | FableWin |
| 0x004D84EC | `?CTimeAppearanceFadeDef_scalar_deleting_destructor@@YIPAXPAVCTimeAppearanceFadeDef@@HI@Z` | `??_GCTimeAppearanceFadeDef@@UAEPAXI@Z` | 0x004D84C8 | tc_register.obj | FableWin | Ego_d |
| 0x004D856B | `?CGiftDef_scalar_deleting_destructor@@YIPAXPAVCGiftDef@@HI@Z` | `??_GCGiftDef@@UAEPAXI@Z` | 0x004D8547 | tc_register.obj | Ego_d | FableWin |
| 0x004D8714 | `?CHeroCentreDef_scalar_deleting_destructor@@YIPAXPAVCHeroCentreDef@@HI@Z` | `??_GCHeroCentreDef@@UAEPAXI@Z` | 0x004D86F0 | tc_register.obj | Ego_d | FableWin |
| 0x004D875A | `?CBoastingPodiumDef_scalar_deleting_destructor@@YIPAXPAVCBoastingPodiumDef@@HI@Z` | `??_GCBoastingPodiumDef@@UAEPAXI@Z` | 0x004D8736 | tc_register.obj | FableWin | Ego_d |
| 0x004D87BD | `?CShipDef_scalar_deleting_destructor@@YIPAXPAVCShipDef@@HI@Z` | `??_GCShipDef@@UAEPAXI@Z` | 0x004D8799 | tc_register.obj | FableWin | Ego_d |
| 0x004D883C | `?CExpressionSubDef_scalar_deleting_destructor@@YIPAXPAVCExpressionSubDef@@HI@Z` | `??_GCExpressionSubDef@@UAEPAXI@Z` | 0x004D8818 | tc_register.obj | FableWin | Ego_d |
| 0x004D8A8E | `?CCrateStackDef_scalar_deleting_destructor@@YIPAXPAVCCrateStackDef@@HI@Z` | `??_GCCrateStackDef@@UAEPAXI@Z` | 0x004D8A6A | tc_register.obj | FableWin | Ego_d |
| 0x004D8AD4 | `?COverheadDisplayDef_scalar_deleting_destructor@@YIPAXPAVCOverheadDisplayDef@@HI@Z` | `??_GCOverheadDisplayDef@@UAEPAXI@Z` | 0x004D8AB0 | tc_register.obj | Ego_d | FableWin |
| 0x004D8B1A | `?CTavernTableDef_scalar_deleting_destructor@@YIPAXPAVCTavernTableDef@@HI@Z` | `??_GCTavernTableDef@@UAEPAXI@Z` | 0x004D8AF6 | tc_register.obj | Ego_d | FableWin |
| 0x004D8C05 | `?CTavernDef_scalar_deleting_destructor@@YIPAXPAVCTavernDef@@HI@Z` | `??_GCTavernDef@@UAEPAXI@Z` | 0x004D8BE1 | tc_register.obj | FableWin | Ego_d |
| 0x004D8D34 | `?CFireballSpellLevelDef_scalar_deleting_destructor@@YIPAXPAVCFireballSpellLevelDef@@HI@Z` | `??_GCFireballSpellLevelDef@@UAEPAXI@Z` | 0x004D8D10 | tc_register.obj | Ego_d | FableWin |
| 0x004D8D7A | `?CThingDrainLifeShotDef_scalar_deleting_destructor@@YIPAXPAVCThingDrainLifeShotDef@@HI@Z` | `??_GCThingDrainLifeShotDef@@UAEPAXI@Z` | 0x004D8D56 | tc_register.obj | FableWin | Ego_d |
| 0x004D8EE9 | `?CGoldDef_scalar_deleting_destructor@@YIPAXPAVCGoldDef@@HI@Z` | `??_GCGoldDef@@UAEPAXI@Z` | 0x004D8EC5 | tc_register.obj | FableWin | Ego_d |
| 0x004D8F2F | `?CCoinGameObstacleDef_scalar_deleting_destructor@@YIPAXPAVCCoinGameObstacleDef@@HI@Z` | `??_GCCoinGameObstacleDef@@UAEPAXI@Z` | 0x004D8F0B | tc_register.obj | FableWin | Ego_d |
| 0x004D8FBB | `?CTavernGameCoinGolfDef_scalar_deleting_destructor@@YIPAXPAVCTavernGameCoinGolfDef@@HI@Z` | `??_GCTavernGameCoinGolfDef@@UAEPAXI@Z` | 0x004D8F97 | tc_register.obj | Ego_d | FableWin |
| 0x004D906B | `?CDecapitationDef_scalar_deleting_destructor@@YIPAXPAVCDecapitationDef@@HI@Z` | `??_GCDecapitationDef@@UAEPAXI@Z` | 0x004D9047 | tc_register.obj | Ego_d | FableWin |
| 0x004D90EA | `?CWallMountEffectsDef_scalar_deleting_destructor@@YIPAXPAVCWallMountEffectsDef@@HI@Z` | `??_GCWallMountEffectsDef@@UAEPAXI@Z` | 0x004D90C6 | tc_register.obj | Ego_d | FableWin |
| 0x004D9130 | `?CFishDef_scalar_deleting_destructor@@YIPAXPAVCFishDef@@HI@Z` | `??_GCFishDef@@UAEPAXI@Z` | 0x004D910C | tc_register.obj | FableWin | Ego_d |
| 0x004D91BC | `?CHeroSpecialMovementDef_scalar_deleting_destructor@@YIPAXPAVCHeroSpecialMovementDef@@HI@Z` | `??_GCHeroSpecialMovementDef@@UAEPAXI@Z` | 0x004D9198 | tc_register.obj | FableWin | Ego_d |
| 0x004D9202 | `?CResurrectionItemDef_scalar_deleting_destructor@@YIPAXPAVCResurrectionItemDef@@HI@Z` | `??_GCResurrectionItemDef@@UAEPAXI@Z` | 0x004D91DE | tc_register.obj | FableWin | Ego_d |
| 0x004D9248 | `?CKrakenTentacleDef_scalar_deleting_destructor@@YIPAXPAVCKrakenTentacleDef@@HI@Z` | `??_GCKrakenTentacleDef@@UAEPAXI@Z` | 0x004D9224 | tc_register.obj | Ego_d | FableWin |
| 0x004D928E | `?CAICreatureWillPowerIndicatorDef_scalar_deleting_destructor@@YIPAXPAVCAICreatureWillPowerIndicatorDef@@HI@Z` | `??_GCAICreatureWillPowerIndicatorDef@@UAEPAXI@Z` | 0x004D926A | tc_register.obj | Ego_d | FableWin |
| 0x004D93C4 | `?CNymphDef_scalar_deleting_destructor@@YIPAXPAVCNymphDef@@HI@Z` | `??_GCNymphDef@@UAEPAXI@Z` | 0x004D93A0 | tc_register.obj | Ego_d | FableWin |
| 0x004D940A | `?CSummonDef_scalar_deleting_destructor@@YIPAXPAVCSummonDef@@HI@Z` | `??_GCSummonDef@@UAEPAXI@Z` | 0x004D93E6 | tc_register.obj | Ego_d | FableWin |
| 0x004D94EC | `?CTCVolumeContainmentTrackerDef_scalar_deleting_destructor@@YIPAXPAVCTCVolumeContainmentTrackerDef@@HI@Z` | `??_GCTCVolumeContainmentTrackerDef@@UAEPAXI@Z` | 0x004D94C8 | tc_register.obj | Ego_d | FableWin |
| 0x004D964D | `?CWillResponseDef_scalar_deleting_destructor@@YIPAXPAVCWillResponseDef@@HI@Z` | `??_GCWillResponseDef@@UAEPAXI@Z` | 0x004D9629 | tc_register.obj | Ego_d | FableWin |
| 0x004D980D | `?COracleMinigameDef_scalar_deleting_destructor@@YIPAXPAVCOracleMinigameDef@@HI@Z` | `??_GCOracleMinigameDef@@UAEPAXI@Z` | 0x004D97E9 | tc_register.obj | FableWin | Ego_d |
| 0x004D98A6 | `?CLightningOrbDef_scalar_deleting_destructor@@YIPAXPAVCLightningOrbDef@@HI@Z` | `??_GCLightningOrbDef@@UAEPAXI@Z` | 0x004D9882 | tc_register.obj | FableWin | Ego_d |
| 0x004D98EC | `?CHasNameDef_scalar_deleting_destructor@@YIPAXPAVCHasNameDef@@HI@Z` | `??_GCHasNameDef@@UAEPAXI@Z` | 0x004D98C8 | tc_register.obj | FableWin | Ego_d |
| 0x004DA84F | `?CSmokeGeneratorDef_scalar_deleting_destructor@@YIPAXPAVCSmokeGeneratorDef@@HI@Z` | `??_GCSmokeGeneratorDef@@UAEPAXI@Z` | 0x004DA82B | tc_register.obj | Ego_d | FableWin |
| 0x004DA895 | `?CCreatureNavigationDef_scalar_deleting_destructor@@YIPAXPAVCCreatureNavigationDef@@HI@Z` | `??_GCCreatureNavigationDef@@UAEPAXI@Z` | 0x004DA871 | tc_register.obj | Ego_d | FableWin |
| 0x004DAA32 | `?CReadableDef_scalar_deleting_destructor@@YIPAXPAVCReadableDef@@HI@Z` | `??_GCReadableDef@@UAEPAXI@Z` | 0x004DAA0E | tc_register.obj | Ego_d | FableWin |
| 0x0066A710 | `?CCombatAction_GenericResponseToDecapitation_scalar_deleting_destructor@@YIPAXPAVCCombatAction_GenericResponseToDecapitation@@HI@Z` | `??_GCCombatAction_GenericResponseToDecapitation@@UAEPAXI@Z` | 0x0066A780 | thing_creature_base.obj | FableWin | Ego_d |
| 0x006A0970 | `?CCreatureAction_SheatheItemToInventory_ForDivineWrath_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SheatheItemToInventory_ForDivineWrath@@HI@Z` | `??_GCCreatureAction_SheatheItemToInventory_ForDivineWrath@@UAEPAXI@Z` | 0x0069F090 | creature_action_use.obj | FableWin | Ego_r |
| 0x006A0990 | `?ScalarDeletingDestructor@CCreatureAction_SheatheItemToInventory_ForUnholyPower@@QAEPAXI@Z` | `??_GCCreatureAction_SheatheItemToInventory_ForUnholyPower@@UAEPAXI@Z` | 0x0069F0C0 | creature_action_use.obj | Ego_d | FableWin |
| 0x006F8260 | `?CCreatureAction_CastWillDrainLifeSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillDrainLifeSpell@@HI@Z` | `??_GCCreatureAction_CastWillDrainLifeSpell@@UAEPAXI@Z` | 0x006F8280 | creature_action_register.obj | Ego_d | FableWin |
| 0x00739CC0 | `?ScalarDeletingDestructor@CCreatureAction_BlockBroken@@QAEPAXI@Z` | `??_GCCreatureAction_BlockBroken@@UAEPAXI@Z` | 0x00739A00 | tc_combat.obj | Ego_d | FableWin |
| 0x0074DE30 | `?CCreatureAction_UndeadIdleUnderground_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UndeadIdleUnderground@@HI@Z` | `??_GCCreatureAction_UndeadIdleUnderground@@UAEPAXI@Z` | 0x0074DFD0 | tc_creature_generator.obj | FableWin | Ego_d |
| 0x007EB0E0 | `?CCreatureAction_PickupGameObject_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickupGameObject@@UAEPAXI@Z` | 0x007EB030 | tc_action_use_pick_up.obj | FableWin | Ego_d |
| 0x0084ABC0 | `?CCreatureAction_AlertAllNearbyToThing_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_AlertAllNearbyToThing@@HI@Z` | `??_GCCreatureAction_AlertAllNearbyToThing@@UAEPAXI@Z` | 0x0084C800 | creature_action.obj | Ego_d | FableWin |
| 0x0084ABE0 | `?CCreatureAction_PutDownThingAtTable_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_PutDownThingAtTable@@HI@Z` | `??_GCCreatureAction_PutDownThingAtTable@@UAEPAXI@Z` | 0x0084C9F0 | creature_action.obj | FableWin | Ego_d |
| 0x00867F20 | `?CCreatureAction_BeStunned_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BeStunned@@HI@Z` | `??_GCCreatureAction_BeStunned@@UAEPAXI@Z` | 0x00868390 | combat_action_generic_response.obj | FableWin | Ego_d |
| 0x008B5530 | `?CCombatSequence_WillPhysicalShieldNonMelee_scalar_deleting_destructor@@YIPAXPAUCCombatSequence_WillPhysicalShieldNonMelee@@HI@Z` | `??_GCCombatSequence_WillPhysicalShieldNonMelee@@UAEPAXI@Z` | 0x008B64D0 | combat_sequence.obj | Ego_d | FableWin |
| 0x008B8780 | `?CCreatureAction_GoUnderground_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_GoUnderground@@HI@Z` | `??_GCCreatureAction_GoUnderground@@UAEPAXI@Z` | 0x008B8970 | combat_action.obj | FableWin | Ego_d |
| 0x008B87E0 | `?CCreatureAction_Charge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_Charge@@HI@Z` | `??_GCCreatureAction_Charge@@UAEPAXI@Z` | 0x008B8A60 | combat_action.obj | Ego_d | FableWin |
| 0x008BDE00 | `?CCreatureAction_ReleasePhysicalShieldSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ReleasePhysicalShieldSpell@@HI@Z` | `??_GCCreatureAction_ReleasePhysicalShieldSpell@@UAEPAXI@Z` | 0x008BE4C0 | creature_action_will.obj | FableWin | Ego_d |
| 0x008BDE40 | `?CCreatureAction_CastWillTurncoatSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillTurncoatSpell@@HI@Z` | `??_GCCreatureAction_CastWillTurncoatSpell@@UAEPAXI@Z` | 0x008BE520 | creature_action_will.obj | FableWin | Ego_d |
| 0x008BDEE0 | `?CCreatureAction_CastWillHealLifeSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillHealLifeSpell@@HI@Z` | `??_GCCreatureAction_CastWillHealLifeSpell@@UAEPAXI@Z` | 0x008BE620 | creature_action_will.obj | Ego_d | FableWin |
| 0x008BDF40 | `?CCreatureAction_CastWillGhostSwordSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillGhostSwordSpell@@HI@Z` | `??_GCCreatureAction_CastWillGhostSwordSpell@@UAEPAXI@Z` | 0x008BE6C0 | creature_action_will.obj | FableWin | Ego_d |
| 0x008BE110 | `?CCreatureAction_FinishFireballSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_FinishFireballSpell@@HI@Z` | `??_GCCreatureAction_FinishFireballSpell@@UAEPAXI@Z` | 0x008BEA50 | creature_action_will.obj | FableWin | Ego_d |
| 0x008BE150 | `?CCreatureAction_TeleportIn_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TeleportIn@@HI@Z` | `??_GCCreatureAction_TeleportIn@@UAEPAXI@Z` | 0x008BEB00 | creature_action_will.obj | Ego_d | FableWin |
| 0x008BE170 | `?CCreatureAction_BeingForcePushed_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BeingForcePushed@@HI@Z` | `??_GCCreatureAction_BeingForcePushed@@UAEPAXI@Z` | 0x008BEB40 | creature_action_will.obj | Ego_d | FableWin |
| 0x008BE1F0 | `?CCreatureAction_ReleaseAndLoopDivineWrathSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ReleaseAndLoopDivineWrathSpell@@HI@Z` | `??_GCCreatureAction_ReleaseAndLoopDivineWrathSpell@@UAEPAXI@Z` | 0x008BEC00 | creature_action_will.obj | Ego_d | FableWin |

Evidence per address is N1_E1A's: retail RTTI slot (`rebuild/manifest/rtti-vtables.tsv`), both PDBs' object membership (`proc_name` only),
the parent's `??_G` equal to the HEAD leaf under a map whose every pair binds the same retail target, pk_all EQ at the address, and the parent's
vtgate2 reading OK at the E1 slot. The body is scalar, so the leaf is `??_G` (GOTCHAS NF424); the `??_E` / `??_G` publics split across the PDB
sets as the table shows (both spellings noted, the N1_DIS 0x00996ED0 precedent). Each thin row: comments, the full `// Leaf:`, the parent's
`// Flags:` line when it has catalog flags, one `#include` of the parent source. Files move to `<Class>_ScalarDeletingDestructor_<addr>`; tests
keep their text (self-contained, no row include). Oracle names and manifest labels take `scalar deleting destructor'`.

## Gates (`logs/land_check.log`; tip `c1a93d51d6`)
| gate | result |
|---|---|
| 0e / 1e header policy | 154 staged sources / tests, 0 gained warnings, 0 notes (HDR_GATE.txt) |
| 2 | 154 catalog edits, 77 oracle edits, relabel 77 |
| 3 tables | {'delete': 58, 'add': 77, 'rewitness': 1} misses 0; multi-target before 44 after 44 new [] |
| 3c | self_symbols symbols at 2+ addresses: HEAD 1027, now 1027; widened or new 0 |
| 3d | 93 symbols lose their last address; 1840 landed candidate objects; uncleared 0 (the gate stops otherwise) |
| 3b | residual binders: 0 |
| 4 regrade | regrade 77 / 77 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 pk_all | pk_all EQ 190 NOADDR 192 NEQ 0 (gained, NEQ_AMBIG included, of them debt copies changed: 0; owners' NEQ copies their HEAD objects also have, unchanged: 0; PK_DEBT copies object-identical to the landed emitter's: 0); no-home pick-any copies gained: 0 stopping, 192 listed (unbooked, unreached; NOHOME_gained.txt) |
| 6 vtgate2 | 77 objects with a vftable, 43 OK, 34 as recorded in VT_ACCEPT.tsv (VT_ACCEPT 34: the parent's own verdict, the thin row's slot OK) |
| 6b | 77 row objects, 113 self hits compiled, 0 clashes, 55 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next  |
| 7d LEAFEQ | 77 / 77 PASS (19 rows with no map pair, 46 with one, 12 with two) |
| 7b owner link | 77 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0 |
| 8 tracker | moves 79 expected 79; addresses that gain a spelling outside EXPECTED_MOVES: 0 |
| 8b | T3_PORT_QUEUE lines added 1 |

**N1_TOOLS3 lines:** step 5 NEQ 0 gained, no-home stopping 0; 3d uncleared 0; 6b clashes 0. **LNK2005:** 0 (LNK1169 none). **Multi-target** and
**step 3c** as in the table (unchanged).

## Tables
`reloc_bindings.tsv`: 77 adds (`??_G<Class>` at each address, witness the parent) and 58 deletes of stand-in names whose only
binder was the old row (targets: 0x01230BA0 x43, 0x009FC550 x12, 0x0048C950 x2, 0x008B0A60 x1). One rewitness: `??1CHeroCombatDef@@UAE@XZ` at 0x00458B9D goes to its own row. No rename map, no bookings, no descriptive
names, no labels, no shared header staged.

## Rows at or above 0x00840000 (14, all E1 rows: N1's range)
0x0084ABC0 0x0084ABE0 0x00867F20 0x008B5530 0x008B8780 0x008B87E0 0x008BDE00 0x008BDE40 0x008BDEE0 0x008BDF40 0x008BE110 0x008BE150 0x008BE170 0x008BE1F0

## T3 lines (T3_ADD.tsv, 1; every row address grepped in T3_PORT_QUEUE.tsv: none named)

- 0x008E4D00 (thin-row parent vftable slot): E1 thin row held (PLAN3 E1, kit N1_E1B): the parent unit 0x008DFF50 emits ??_GCCreatureAction_ForcePushOutOf@@UAEPAXI@Z equal to retail here (pk_all addr: EQ; Ego_r and FableWin put the destructor in the parent's object)...

**nf424 family lines.** Every row of this kit, like every N1_E1A row, is listed in the nf424 per-address files
(`pending/2026-11-25_nf424_r2_handback/T3_r2.txt`, `pending/2026-11-25_nf424_handback/T3.txt`). The 37 `nf424 family` T3 lines point to
those files and do not list addresses, so the grep finds none of them. Their counts drop by this kit's addresses once it lands: a strike or
reword for the coordinator.

## Landing block
- Queue subject: `land: 77 more RTTI deleting destructors become Option S thin rows of the units that emit them with retail's bytes (PLAN3 kit N1_E1B, E1 bulk 1)`
- Body: `E1 bulk after the N1_E1A pilot: 77 rtti_identified stand-in deleting-destructor rows are rewritten in place as thin rows of the landed unit both PDBs name for the destructor, whose ??_G<Class> equals retail (LEAFEQ 77/77, regrade 77/77). Tracker 79 moves (77 rtti_identified -> agree_pdb; 0x0048C950 and 0x008B0A60 split_fixable -> agree_pdb as their only-old-row stand-in lines go); LNK2005 0; multi-target 44 -> 44; step 3c 1,027 -> 1,027; 1 T3 line (0x008E4D00, parent vftable placeholder). Independent of N1_E1C.`
