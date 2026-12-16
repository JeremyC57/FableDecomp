# PLAN3 kit N1_E1C: 76 RTTI deleting destructors become Option S thin rows of the units both PDBs put them in (E1 bulk)

Staged and gated; nothing is landed. PLAN3 family E1, N1 round 9: the first bulk kits after the N1_E1A pilot (38 / 40). Same route, same scripts
(`tools_used/`), K02's shape. Gated on the origin tip `06ac9dfcc1` (`logs/GATED_AT.txt`, `logs/land_check.log`); the last line is `KIT_N1_E1C_GATES_PASS`.

**Tracker moves: 76** (EXPECTED_MOVES.tsv = tracker): 76 rtti_identified -> agree_pdb.

The pool, screen and route are N1_E1B's. This kit takes the second half, 76 rows (0x008BFFC0..0x00BACDE0); N1_E1B's README has the bulk
funnel. **Result for this half: 76 opened, 76 passed, 0 failed, 0 unopened.**

**Protected deleting destructor.** 0x008FE105's RTTI class CAIStateGroup_HoverMovementBase declares a protected virtual destructor, so the
leaf is `??_GCAIStateGroup_HoverMovementBase@@MAEPAXI@Z`. The RTTI name and the parent's COMDAT both read that spelling.

**Extra moves and rewitnesses** follow N1_E1B's rule. A deleted line that was a stand-in name only the old row bound can leave its callee
address agree_pdb (EXPECTED_MOVES). A line that is the callee row's own self is rewitnessed to that row, not deleted.

## Unlocking the 31 held "callee self first" rows (N1_E1A MAP_NO_HOME.tsv), ranked by the E1 rows each callee fix would release
The rows split three ways:
- 12 callee addresses have no landed row yet ("no self line");
- several have a stand-in self (the Maze `@FableDestVal`, `?CActiveFile_OnReadFinished`, `_Derived_` / `_Retail` placeholders);
- the rest are identity questions like N1_E1A's 7. At 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` four parents bind a derived destructor
  at that address. 0x009B02E0, 0x00446BE0 (QAE v UAE) and 0x00BC7B20 (a sibling class) are the same kind.

So the T3 tag "callee self first" covers more than stand-in selves. The table below is the work list.

| callee row | its self now | PDB-style name the parents bind | E1 rows it unlocks |
|---|---|---|---:|
| 0x008FDF0F | `@FableDestVal_008fdf0f@4` | `??1CAIStateGroup_MazeBase@@UAE@XZ` | 8 (0x00900776 0x009007AB 0x009007DD 0x0090080F 0x00900841 0x00900873 0x009008A5 0x009026CB) |
| 0x0099A300 | `??1CBaseClassNonCopyable@@MAE@XZ` | `??1CEngineWaterSettings@@UAE@XZ` | 4 (0x00BBD660 0x00BC5E10 0x00BE25D0 0x00BEA760) |
| 0x00446BE0 | `??1CGamePlayerInterface@@QAE@XZ` | `??1CGamePlayerInterface@@UAE@XZ` | 1 (0x00449420) |
| 0x00451981 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `??1?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAE@XZ` | 1 (0x00456CFF) |
| 0x004519C2 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `??1?$_Rb_tree@W4EOpinionDeedType@@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@U?$less@W4EOpinionDeedType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@QAE@XZ` | 1 (0x00456D43) |
| 0x006ED480 | `(no self line)` | `??1CCombatManager@@UAE@XZ` | 1 (0x006F5120) |
| 0x007ACAC0 | `??1CDefPointeeBase_Derived_007acac0@@UAE@XZ` | `??1CAIScratchpadDef@@UAE@XZ` | 1 (0x007ACAA0) |
| 0x009B02E0 | `??1CDefinitionManager@@QAE@XZ` | `??1CStartupDefinitionManager@@UAE@XZ` | 1 (0x00433D19) |
| 0x00A0A150 | `(no self line)` | `??1CMeshBankManager@@UAE@XZ` | 1 (0x00A0A8A0) |
| 0x00A45D20 | `(no self line)` | `??1?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@QAE@XZ` | 1 (0x00A46420) |
| 0x00A6B5B0 | `(no self line)` | `??1CManagedTextureData@@UAE@XZ` | 1 (0x00A6B590) |
| 0x00A87140 | `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 1 (0x00A87120) |
| 0x00A996D0 | `(no self line)` | `??1C3DAnimFileXLoader@@UAE@XZ` | 1 (0x00AA4A20) |
| 0x00A9A900 | `(no self line)` | `??1C3DMeshFileXLoader@@UAE@XZ` | 1 (0x00AA7440) |
| 0x00A9D3A0 | `(no self line)` | `??1C3DMeshFilePrimitiveChunk@@UAE@XZ` | 1 (0x00ABEEB0) |
| 0x00A9D3C0 | `(no self line)` | `??1C3DMeshFileClothChunk@@UAE@XZ` | 1 (0x00AC69D0) |
| 0x00AA4170 | `(no self line)` | `??1C3DAnimationManager@@UAE@XZ` | 1 (0x00AA4150) |
| 0x00B94B50 | `(no self line)` | `??1CEngineScene@@UAE@XZ` | 1 (0x00B98A10) |
| 0x00BB6730 | `(no self line)` | `??1CEngineClothRenderer@@UAE@XZ` | 1 (0x00BB6710) |
| 0x00BC7B20 | `??1CEnginePrimitiveManager2DSprites@@UAE@XZ` | `??1CEnginePrimitiveManagerText@@UAE@XZ` | 1 (0x00BC7B00) |
| 0x00BEBC50 | `(no self line)` | `??1CEngineInternalPrimitiveStaticMesh@@UAE@XZ` | 1 (0x00BA80F0) |

**nf424 family lines.** As in N1_E1B: every row here is in the nf424 per-address files, and the 37 `nf424 family` T3 lines count those files
without listing addresses (one names 0x008E6E90 as an example; that row is in this kit). Their counts drop once this kit lands: a strike or
reword for the coordinator.


## Rows (in place; was -> now, parent unit, the one PDB object both Ego_r and FableWin give the destructor and the parent's own function)

| address | was (old self) | now | parent unit | PDB object | `??_G` in | `??_E` in |
|---|---|---|---|---|---|---|
| 0x008BFFC0 | `?CCreatureAction_GenericAimProjectileWeapon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_GenericAimProjectileWeapon@@HI@Z` | `??_GCCreatureAction_GenericAimProjectileWeapon@@UAEPAXI@Z` | 0x008C0120 | creature_action_register.obj | FableWin | Ego_d |
| 0x008BFFE0 | `?CCreatureAction_GenericLoadProjectileWeapon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_GenericLoadProjectileWeapon@@HI@Z` | `??_GCCreatureAction_GenericLoadProjectileWeapon@@UAEPAXI@Z` | 0x008C0150 | combat_action_bandit.obj | Ego_d | FableWin |
| 0x008C0000 | `?CCreatureAction_GenericFireProjectileWeapon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_GenericFireProjectileWeapon@@HI@Z` | `??_GCCreatureAction_GenericFireProjectileWeapon@@UAEPAXI@Z` | 0x008C0180 | creature_action_register.obj | FableWin | Ego_d |
| 0x008C0080 | `?CCreatureAction_DiagonalStrafeBR_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DiagonalStrafeBR@@HI@Z` | `??_GCCreatureAction_DiagonalStrafeBR@@UAEPAXI@Z` | 0x008C0240 | combat_action_bandit.obj | Ego_d | FableWin |
| 0x008C00A0 | `?CCreatureAction_StrafeForward_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_StrafeForward@@HI@Z` | `??_GCCreatureAction_StrafeForward@@UAEPAXI@Z` | 0x006F8330 | creature_action_register.obj | Ego_d | FableWin |
| 0x008C00C0 | `?CCreatureAction_StrafeBackward_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_StrafeBackward@@HI@Z` | `??_GCCreatureAction_StrafeBackward@@UAEPAXI@Z` | 0x006F8360 | creature_action_register.obj | FableWin | Ego_d |
| 0x008C0100 | `?CCreatureAction_BodgeSideStrike_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BodgeSideStrike@@HI@Z` | `??_GCCreatureAction_BodgeSideStrike@@UAEPAXI@Z` | 0x008C0340 | combat_action_bandit.obj | FableWin | Ego_d |
| 0x008C9D70 | `?CCreatureAction_HobbeLungeAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_HobbeLungeAttack@@HI@Z` | `??_GCCreatureAction_HobbeLungeAttack@@UAEPAXI@Z` | 0x008C9D90 | combat_action_hobbe.obj | FableWin | Ego_d |
| 0x008CA980 | `?CCreatureAction_NymphSummonInto_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphSummonInto@@HI@Z` | `??_GCCreatureAction_NymphSummonInto@@UAEPAXI@Z` | 0x008CAA40 | combat_action_nymph.obj | Ego_d | FableWin |
| 0x008CC3F0 | `?CCreatureAction_SheatheWeapons_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SheatheWeapons@@HI@Z` | `??_GCCreatureAction_SheatheWeapons@@UAEPAXI@Z` | 0x008CC500 | combat_action_summoner.obj | Ego_d | FableWin |
| 0x008CC430 | `?CCreatureAction_SummonerSummonOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerSummonOutOf@@HI@Z` | `??_GCCreatureAction_SummonerSummonOutOf@@UAEPAXI@Z` | 0x008CC570 | combat_action_summoner.obj | Ego_d | FableWin |
| 0x008CC4A0 | `?CCreatureAction_SummonerLightningOrbOutOfGroundSmash_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerLightningOrbOutOfGroundSmash@@HI@Z` | `??_GCCreatureAction_SummonerLightningOrbOutOfGroundSmash@@UAEPAXI@Z` | 0x008CBEA0 | combat_action_summoner.obj | FableWin | Ego_d |
| 0x008CD2C0 | `?CCreatureAction_BalverineBreakOffFromCombat_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BalverineBreakOffFromCombat@@HI@Z` | `??_GCCreatureAction_BalverineBreakOffFromCombat@@UAEPAXI@Z` | 0x008CD3A0 | combat_action_balverine.obj | FableWin | Ego_d |
| 0x008CD2E0 | `?CCreatureAction_BalverineBreakOffFromCombatLong_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BalverineBreakOffFromCombatLong@@HI@Z` | `??_GCCreatureAction_BalverineBreakOffFromCombatLong@@UAEPAXI@Z` | 0x008CCD30 | combat_action_balverine.obj | Ego_d | FableWin |
| 0x008CED00 | `?CCreatureAction_ReleaseTimeSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ReleaseTimeSpell@@HI@Z` | `??_GCCreatureAction_ReleaseTimeSpell@@UAEPAXI@Z` | 0x008CEEE0 | creature_action_special_abilities.obj | FableWin | Ego_d |
| 0x008CFB20 | `?CCreatureAction_TentacleStrikeGetHit_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TentacleStrikeGetHit@@HI@Z` | `??_GCCreatureAction_TentacleStrikeGetHit@@UAEPAXI@Z` | 0x008CFC00 | combat_action_kraken_tentacle.obj | FableWin | Ego_d |
| 0x008E4BE0 | `?CCombatAction_RecoverFromDazed_scalar_deleting_destructor@@YIPAXPAVCCombatAction_RecoverFromDazed@@HI@Z` | `??_GCCombatAction_RecoverFromDazed@@UAEPAXI@Z` | 0x008E4E00 | creature_modes.obj | Ego_d | FableWin |
| 0x008E4C00 | `?CCreatureAction_TrollVulnerableInto_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TrollVulnerableInto@@HI@Z` | `??_GCCreatureAction_TrollVulnerableInto@@UAEPAXI@Z` | 0x008E4E30 | creature_modes.obj | Ego_d | FableWin |
| 0x008E4C20 | `?CCreatureAction_TrollVulnerableOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TrollVulnerableOutOf@@HI@Z` | `??_GCCreatureAction_TrollVulnerableOutOf@@UAEPAXI@Z` | 0x008E4E60 | creature_modes.obj | Ego_d | FableWin |
| 0x008E4C60 | `?CCreatureAction_IceTrollIcicleAssaultOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_IceTrollIcicleAssaultOutOf@@HI@Z` | `??_GCCreatureAction_IceTrollIcicleAssaultOutOf@@UAEPAXI@Z` | 0x008E4EC0 | creature_modes.obj | Ego_d | FableWin |
| 0x008E4CC0 | `?CCreatureAction_ScorpionSummon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionSummon@@HI@Z` | `??_GCCreatureAction_ScorpionSummon@@UAEPAXI@Z` | 0x008E4FD0 | creature_modes.obj | FableWin | Ego_d |
| 0x008E4CE0 | `?CCreatureAction_ScorpionRecover_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionRecover@@HI@Z` | `??_GCCreatureAction_ScorpionRecover@@UAEPAXI@Z` | 0x008E5000 | creature_modes.obj | FableWin | Ego_d |
| 0x008E6E70 | `?CCreatureAction_CastStrengthMultiStrike_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastStrengthMultiStrike@@HI@Z` | `??_GCCreatureAction_CastStrengthMultiStrike@@UAEPAXI@Z` | 0x008E6F10 | combat_action_hero_special_moves.obj | Ego_d | FableWin |
| 0x008E6E90 | `?CCreatureAction_CastStrengthMultiStrikeProper_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastStrengthMultiStrikeProper@@HI@Z` | `??_GCCreatureAction_CastStrengthMultiStrikeProper@@UAEPAXI@Z` | 0x008E6F50 | combat_action_hero_special_moves.obj | FableWin | Ego_d |
| 0x008EC790 | `?CCreatureAction_UndeadReturnToEarth_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UndeadReturnToEarth@@HI@Z` | `??_GCCreatureAction_UndeadReturnToEarth@@UAEPAXI@Z` | 0x008EC7B0 | combat_action_undead.obj | Ego_d | FableWin |
| 0x008EDBB0 | `?CCombatAction_FallStunned_scalar_deleting_destructor@@YIPAXPAVCCombatAction_FallStunned@@HI@Z` | `??_GCCombatAction_FallStunned@@UAEPAXI@Z` | 0x008EDC10 | combat_action_stunned.obj | Ego_d | FableWin |
| 0x008FE105 | `?CAIStateGroup_HoverMovementBase_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_HoverMovementBase@@HI@Z` | `??_GCAIStateGroup_HoverMovementBase@@MAEPAXI@Z` | 0x0090292E | ai_brain_tables.obj | FableWin | Ego_d |
| 0x008FEB4F | `?CAIStateGroup_MinionWander_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionWander@@UAEPAXI@Z` | 0x00901ED3 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x008FEC05 | `?CAIStateGroup_MinionWorkInInn_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionWorkInInn@@UAEPAXI@Z` | 0x008FEBE1 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x008FEE6D | `?CAIStateGroup_BanditGossip_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BanditGossip@@UAEPAXI@Z` | 0x008FEE49 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x008FEF2F | `?CAIStateGroup_MinionKidGroupTag_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionKidGroupTag@@UAEPAXI@Z` | 0x00901FFD | ai_brain_tables.obj | FableWin | Ego_d |
| 0x008FF486 | `?CAIStateGroup_MinionGuardReactToBodyFoundMessage_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionGuardReactToBodyFoundMessage@@UAEPAXI@Z` | 0x008FF462 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x008FF7F2 | `?CAIStateGroup_ButterflyWander_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ButterflyWander@@UAEPAXI@Z` | 0x00902318 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x008FF8B2 | `?CAIStateGroup_BirdFlyToFood_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BirdFlyToFood@@UAEPAXI@Z` | 0x008FF88E | ai_brain_tables.obj | FableWin | Ego_d |
| 0x008FFCD4 | `?CAIStateGroup_WorkAtSchool_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WorkAtSchool@@UAEPAXI@Z` | 0x00902466 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x008FFD02 | `?CAIStateGroup_TellStory_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_TellStory@@UAEPAXI@Z` | 0x0090248A | ai_brain_tables.obj | FableWin | Ego_d |
| 0x008FFE3C | `?CAIStateGroup_StayNearSchool_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_StayNearSchool@@UAEPAXI@Z` | 0x008FFE18 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x008FFEBC | `?CAIStateGroup_IdleAtHome_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_IdleAtHome@@UAEPAXI@Z` | 0x008FFE98 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x009000F2 | `?CAIStateGroup_WanderAroundShops_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_WanderAroundShops@@UAEPAXI@Z` | 0x009000BC | ai_brain_tables.obj | Ego_d | FableWin |
| 0x009001D6 | `?CAIStateGroup_GoToPub_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_GoToPub@@UAEPAXI@Z` | 0x00900173 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x00900313 | `?CAIStateGroup_HandyMan_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_HandyMan@@UAEPAXI@Z` | 0x009002EF | ai_brain_tables.obj | Ego_d | FableWin |
| 0x00900517 | `?CAIStateGroup_BalverineCornered_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BalverineCornered@@UAEPAXI@Z` | 0x009004E0 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x0090062B | `?CAIStateGroup_NymphAttack_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_NymphAttack@@UAEPAXI@Z` | 0x00900607 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x00900B25 | `?CAIStateGroup_MinionReactToNoise_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionReactToNoise@@UAEPAXI@Z` | 0x00900B01 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x0090101E | `?CAIStateGroup_CreatureGoUnderground_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureGoUnderground@@UAEPAXI@Z` | 0x00900FFA | ai_brain_tables.obj | Ego_d | FableWin |
| 0x0090120A | `?CAIStateGroup_BeetleToggleHover_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BeetleToggleHover@@UAEPAXI@Z` | 0x009011E6 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x00901A2D | `?CAIStateGroup_ServeFoodAtHome_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ServeFoodAtHome@@UAEPAXI@Z` | 0x00902CB8 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x00901A6D | `?CAIStateGroup_ServeFoodAtTavern_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ServeFoodAtTavern@@UAEPAXI@Z` | 0x00901A49 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x00901C77 | `?CAIStateGroup_SetupWares_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_SetupWares@@UAEPAXI@Z` | 0x00901C53 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x00901CF7 | `?CAIStateGroup_BanditPlot_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BanditPlot@@UAEPAXI@Z` | 0x00901CD3 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x00901E29 | `?CAIStateGroup_OnHeroPush_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_OnHeroPush@@UAEPAXI@Z` | 0x00901E05 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x00901E69 | `?CAIStateGroup_AvoidRegionExit_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_AvoidRegionExit@@UAEPAXI@Z` | 0x00901E45 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x009031FA | `?CAIStateGroup_CreatureFindCover_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureFindCover@@UAEPAXI@Z` | 0x009034B5 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x009032E0 | `?CAIStateGroup_JackOfBladesStage3_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_JackOfBladesStage3@@UAEPAXI@Z` | 0x009032BC | ai_brain_tables.obj | Ego_d | FableWin |
| 0x009033C8 | `?CAIStateGroup_CreatureAdvanceInCover_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureAdvanceInCover@@UAEPAXI@Z` | 0x009033A4 | ai_brain_tables.obj | FableWin | Ego_r |
| 0x00903408 | `?CAIStateGroup_CreatureTakeCover_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureTakeCover@@UAEPAXI@Z` | 0x009033E4 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x009538E0 | `?CCreatureAction_SnapDragon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SnapDragon@@HI@Z` | `??_GCCreatureAction_SnapDragon@@UAEPAXI@Z` | 0x00953AD0 | ai_state_group_dragon.obj | FableWin | Ego_d |
| 0x00953900 | `?CCreatureAction_SnapDragonFast_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SnapDragonFast@@HI@Z` | `??_GCCreatureAction_SnapDragonFast@@UAEPAXI@Z` | 0x00953B00 | ai_state_group_dragon.obj | FableWin | Ego_d |
| 0x00953920 | `?CCreatureAction_DragonRoar_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonRoar@@HI@Z` | `??_GCCreatureAction_DragonRoar@@UAEPAXI@Z` | 0x00953B30 | ai_state_group_dragon.obj | Ego_d | FableWin |
| 0x00953940 | `?CCreatureAction_DragonLand_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonLand@@HI@Z` | `??_GCCreatureAction_DragonLand@@UAEPAXI@Z` | 0x00953B60 | ai_state_group_dragon.obj | Ego_d | FableWin |
| 0x00956900 | `?CCombatAction_WillShieldInto_scalar_deleting_destructor@@YIPAXPAVCCombatAction_WillShieldInto@@HI@Z` | `??_GCCombatAction_WillShieldInto@@UAEPAXI@Z` | 0x00956990 | ai_state_group_maze.obj | Ego_d | FableWin |
| 0x00956920 | `?CCombatAction_WillEnflameInto_scalar_deleting_destructor@@YIPAXPAVCCombatAction_WillEnflameInto@@HI@Z` | `??_GCCombatAction_WillEnflameInto@@UAEPAXI@Z` | 0x009569E0 | ai_state_group_maze.obj | Ego_d | FableWin |
| 0x0095CC40 | `?CCreatureAction_WaspQueenPrimaryAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_WaspQueenPrimaryAttack@@HI@Z` | `??_GCCreatureAction_WaspQueenPrimaryAttack@@UAEPAXI@Z` | 0x0095CCA0 | ai_state_group_hover_hornet_queen.obj | FableWin | Ego_d |
| 0x0095CC80 | `?CCreatureAction_QueenHornetShootBabies_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_QueenHornetShootBabies@@HI@Z` | `??_GCCreatureAction_QueenHornetShootBabies@@UAEPAXI@Z` | 0x0095CD00 | ai_state_group_hover_hornet_queen.obj | FableWin | Ego_d |
| 0x009773C0 | `?CCreatureAction_JackFlash_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackFlash@@HI@Z` | `??_GCCreatureAction_JackFlash@@UAEPAXI@Z` | 0x00977500 | ai_state_group_jack_of_blades_stage1.obj | FableWin | Ego_d |
| 0x009773E0 | `?CCreatureAction_JackShotFloat_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackShotFloat@@HI@Z` | `??_GCCreatureAction_JackShotFloat@@UAEPAXI@Z` | 0x00977530 | ai_state_group_jack_of_blades_stage1.obj | FableWin | Ego_d |
| 0x00977400 | `?CCreatureAction_JackShotNear_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackShotNear@@HI@Z` | `??_GCCreatureAction_JackShotNear@@UAEPAXI@Z` | 0x00976FC0 | ai_state_group_jack_of_blades_stage1.obj | Ego_d | FableWin |
| 0x00977420 | `?CCreatureAction_JackShotFar_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackShotFar@@HI@Z` | `??_GCCreatureAction_JackShotFar@@UAEPAXI@Z` | 0x00977060 | ai_state_group_jack_of_blades_stage1.obj | Ego_d | FableWin |
| 0x0097C9C0 | `?CCreatureAction_ScorpionUnblockableLeftTurnAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionUnblockableLeftTurnAttack@@HI@Z` | `??_GCCreatureAction_ScorpionUnblockableLeftTurnAttack@@UAEPAXI@Z` | 0x0097CA20 | ai_state_group_scorpion.obj | FableWin | Ego_d |
| 0x0097C9E0 | `?CCreatureAction_ScorpionUnblockableRightTurnAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionUnblockableRightTurnAttack@@HI@Z` | `??_GCCreatureAction_ScorpionUnblockableRightTurnAttack@@UAEPAXI@Z` | 0x0097CA50 | ai_state_group_scorpion.obj | Ego_d | FableWin |
| 0x00982CD0 | `?CCreatureAction_BeetleTakeOff_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BeetleTakeOff@@HI@Z` | `??_GCCreatureAction_BeetleTakeOff@@UAEPAXI@Z` | 0x00982D10 | combat_action_beetle.obj | FableWin | Ego_d |
| 0x00982CF0 | `?CCreatureAction_BeetleLand_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BeetleLand@@HI@Z` | `??_GCCreatureAction_BeetleLand@@UAEPAXI@Z` | 0x00982D40 | combat_action_beetle.obj | FableWin | Ego_d |
| 0x00AA7160 | `?ScalarDeletingDestructor@C3DMeshFileXBoundingBoxChunk@@QAEPAXI@Z` | `??_GC3DMeshFileXBoundingBoxChunk@@UAEPAXI@Z` | 0x00AA5C80 | lib_3d_mesh_file_extras.obj | FableWin | Ego_d |
| 0x00B2FAF0 | `?CEnginePrimitiveOcclusionManager_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveOcclusionManager@@HI@Z` | `??_GCEnginePrimitiveOcclusionManager@@UAEPAXI@Z` | 0x00B2F760 | engine_primitive_occlusion.obj | Ego_d | Ego_r,FableWin |
| 0x00B91460 | `?CEnginePrimitiveManagerOcclusionBase_scalar_deleting_destructor@@YIPAXPAUCEnginePrimitiveManagerOcclusionBase@@HI@Z` | `??_GCEnginePrimitiveManagerOcclusionBase@@UAEPAXI@Z` | 0x00B90270 | engine_primitive_manager_occlusion_base.obj | FableWin | Ego_d |
| 0x00BACDE0 | `?ScalarDeletingDestructor@CEnginePrimitiveManager@@QAEPAXI@Z` | `??_GCEnginePrimitiveManager@@UAEPAXI@Z` | 0x00BACDB0 | engine_primitive_manager.obj | FableWin | Ego_d |

Evidence per address is N1_E1A's: retail RTTI slot (`rebuild/manifest/rtti-vtables.tsv`), both PDBs' object membership (`proc_name` only),
the parent's `??_G` equal to the HEAD leaf under a map whose every pair binds the same retail target, pk_all EQ at the address, and the parent's
vtgate2 reading OK at the E1 slot. The body is scalar, so the leaf is `??_G` (GOTCHAS NF424); the `??_E` / `??_G` publics split across the PDB
sets as the table shows (both spellings noted, the N1_DIS 0x00996ED0 precedent). Each thin row: comments, the full `// Leaf:`, the parent's
`// Flags:` line when it has catalog flags, one `#include` of the parent source. Files move to `<Class>_ScalarDeletingDestructor_<addr>`; tests
keep their text (self-contained, no row include). Oracle names and manifest labels take `scalar deleting destructor'`.

## Gates (`logs/land_check.log`; tip `06ac9dfcc1`)
| gate | result |
|---|---|
| 0e / 1e header policy | 152 staged sources / tests, 0 gained warnings, 0 notes (HDR_GATE.txt) |
| 2 | 154 catalog edits, 76 oracle edits, relabel 76 |
| 3 tables | {'add': 76, 'delete': 7, 'rewitness': 3} misses 0; multi-target before 44 after 44 new [] |
| 3c | self_symbols symbols at 2+ addresses: HEAD 1027, now 1027; widened or new 0 |
| 3d | 82 symbols lose their last address; 61 landed candidate objects; uncleared 0 (the gate stops otherwise) |
| 3b | residual binders: 0 |
| 4 regrade | regrade 76 / 76 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 pk_all | pk_all EQ 165 NOADDR 215 NEQ 0 (gained, NEQ_AMBIG included, of them debt copies changed: 0; owners' NEQ copies their HEAD objects also have, unchanged: 0; PK_DEBT copies object-identical to the landed emitter's: 0); no-home pick-any copies gained: 0 stopping, 212 listed (unbooked, unreached; NOHOME_gained.txt) |
| 6 vtgate2 | 76 objects with a vftable, 64 OK, 12 as recorded in VT_ACCEPT.tsv (VT_ACCEPT 12: the parent's own verdict, the thin row's slot OK) |
| 6b | 76 row objects, 93 self hits compiled, 0 clashes, 34 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next  |
| 7d LEAFEQ | 76 / 76 PASS (69 rows with no map pair, 7 with one, 0 with two) |
| 7b owner link | 76 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0 |
| 8 tracker | moves 76 expected 76; addresses that gain a spelling outside EXPECTED_MOVES: 0 |
| 8b | ? |

**N1_TOOLS3 lines:** step 5 NEQ 0 gained, no-home stopping 0; 3d uncleared 0; 6b clashes 0. **LNK2005:** 0 (LNK1169 none). **Multi-target** and
**step 3c** as in the table (unchanged).

## Tables
`reloc_bindings.tsv`: 76 adds (`??_G<Class>` at each address, witness the parent) and 7 deletes of stand-in names whose only
binder was the old row (targets: 0x00902F71 x3, 0x0128A1DC x1, 0x00AA75C0 x1, 0x00B38590 x1, 0x0099A300 x1). Three rewitnesses go to the callee row itself, whose own self is the line (0x0090010E, 0x008FDCCA, 0x00900533 `??1CAIStateGroup_*@@UAE@XZ`). No rename map, no bookings, no descriptive
names, no labels, no shared header staged.

## Rows at or above 0x00840000 (76, all E1 rows: N1's range)
0x008BFFC0 0x008BFFE0 0x008C0000 0x008C0080 0x008C00A0 0x008C00C0 0x008C0100 0x008C9D70 0x008CA980 0x008CC3F0 0x008CC430 0x008CC4A0 0x008CD2C0 0x008CD2E0 0x008CED00 0x008CFB20 0x008E4BE0 0x008E4C00 0x008E4C20 0x008E4C60 0x008E4CC0 0x008E4CE0 0x008E6E70 0x008E6E90 0x008EC790 0x008EDBB0 0x008FE105 0x008FEB4F 0x008FEC05 0x008FEE6D 0x008FEF2F 0x008FF486 0x008FF7F2 0x008FF8B2 0x008FFCD4 0x008FFD02 0x008FFE3C 0x008FFEBC 0x009000F2 0x009001D6 0x00900313 0x00900517 0x0090062B 0x00900B25 0x0090101E 0x0090120A 0x00901A2D 0x00901A6D 0x00901C77 0x00901CF7 0x00901E29 0x00901E69 0x009031FA 0x009032E0 0x009033C8 0x00903408 0x009538E0 0x00953900 0x00953920 0x00953940 0x00956900 0x00956920 0x0095CC40 0x0095CC80 0x009773C0 0x009773E0 0x00977400 0x00977420 0x0097C9C0 0x0097C9E0 0x00982CD0 0x00982CF0 0x00AA7160 0x00B2FAF0 0x00B91460 0x00BACDE0

## T3 lines (T3_ADD.tsv, 0; every row address grepped in T3_PORT_QUEUE.tsv: none named)


## Landing block
- Queue subject: `land: 76 more RTTI deleting destructors become Option S thin rows of the units that emit them with retail's bytes (PLAN3 kit N1_E1C, E1 bulk 2)`
- Body: `E1 bulk 2: 76 rtti_identified stand-in deleting-destructor rows are rewritten in place as thin rows of the landed unit both PDBs name for the destructor, whose ??_G<Class> equals retail (LEAFEQ 76/76, regrade 76/76; 0x008FE105 takes the protected ??_G...@@MAEPAXI@Z). Tracker 76 moves (rtti_identified -> agree_pdb); LNK2005 0; multi-target 44 -> 44; step 3c 1,027 -> 1,027; no T3 line. Independent of N1_E1B.`
