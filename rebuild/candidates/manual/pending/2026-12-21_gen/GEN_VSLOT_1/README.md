# GEN_VSLOT_1: 48 virtuals in retail class tables take their PDB names

48 rows, 48 tracker moves: 18 standin -> agree_pdb, 30 generated_linkonly -> agree_pdb. GEN_VSLOT_1 and GEN_VSLOT_2 merged (one landing gate).
Built at 1a94d2e63c. The build path writes its own ?A0x hash; the tables carry the hash of the exe's RTTI (GOTCHAS 501).

**Problem.** 18 rows were the gap-scan stand-in `?Get@T@@QAE_NXZ`. 30 rows had landed with generated link-only names, but they sit in class tables
whose methods the PDBs name (`slot_name_check.py`). Their 30 descriptive_names.tsv lines go (DESCRIPTIVE.tsv `delete`).

**Group 1: 18 anonymous-namespace CCreatureAction virtuals.** The address is in the class's primary RTTI vftable; the PDB-named landed rows hold that slot in
the related action classes (57 IsUsingAnimationMovement, 74 IsToFaceTargetAtStart, 19 IsKnockdownStrike, 29 IsBlockable). FableWin.pdb lists the method for
the class, and the class's vftable in FableWin.exe holds it at the same slot.

| address | retail place | name |
|---|---|---|
| 0x00925390 | slot 57 of 0x01290594 | `?IsUsingAnimationMovement@CCreatureAction_KrakenRiseUp@?A0x29922355@@UBE_NXZ` |
| 0x009253A0 | slot 74 of 0x01290594 | `?IsToFaceTargetAtStart@CCreatureAction_KrakenRiseUp@?A0x29922355@@UBE_NXZ` |
| 0x00925420 | slot 57 of 0x012906F4 | `?IsUsingAnimationMovement@CCreatureAction_KrakenReturnToWater@?A0x29922355@@UBE_NXZ` |
| 0x009254A0 | slot 57 of 0x01290854 | `?IsUsingAnimationMovement@CCreatureAction_KrakenLowPoseInto@?A0x29922355@@UBE_NXZ` |
| 0x00925540 | slot 57 of 0x012909C4 | `?IsUsingAnimationMovement@CCreatureAction_KrakenLowChargeLoop@?A0x29922355@@UBE_NXZ` |
| 0x009255C0 | slot 57 of 0x01290B0C | `?IsUsingAnimationMovement@CCreatureAction_KrakenLowAttackInto@?A0x29922355@@UBE_NXZ` |
| 0x00925660 | slot 57 of 0x01290C64 | `?IsUsingAnimationMovement@CCreatureAction_KrakenLowAttackLoop@?A0x29922355@@UBE_NXZ` |
| 0x009256E0 | slot 57 of 0x01290DBC | `?IsUsingAnimationMovement@CCreatureAction_KrakenLowAttackOutOf@?A0x29922355@@UBE_NXZ` |
| 0x00925760 | slot 57 of 0x01290F1C | `?IsUsingAnimationMovement@CCreatureAction_KrakenHighAttackInto@?A0x29922355@@UBE_NXZ` |
| 0x00925800 | slot 57 of 0x0129107C | `?IsUsingAnimationMovement@CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UBE_NXZ` |
| 0x00925880 | slot 57 of 0x012911DC | `?IsUsingAnimationMovement@CCreatureAction_KrakenHighAttackOutOf@?A0x29922355@@UBE_NXZ` |
| 0x00925900 | slot 57 of 0x0129133C | `?IsUsingAnimationMovement@CCreatureAction_KrakenRoarInto@?A0x29922355@@UBE_NXZ` |
| 0x00925990 | slot 57 of 0x01291494 | `?IsUsingAnimationMovement@CCreatureAction_KrakenRoarLoop@?A0x29922355@@UBE_NXZ` |
| 0x00925A10 | slot 57 of 0x012915EC | `?IsUsingAnimationMovement@CCreatureAction_KrakenRoarOutOf@?A0x29922355@@UBE_NXZ` |
| 0x00970310 | slot 74 of 0x012971EC | `?IsToFaceTargetAtStart@CCreatureAction_SummonerCharge@?A0xe09fd86b@@UBE_NXZ` |
| 0x009703B0 | slot 19 of 0x0129733C | `?IsKnockdownStrike@CCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@UBE_NXZ` |
| 0x009703C0 | slot 29 of 0x0129733C | `?IsBlockable@CCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@UBE_NXZ` |
| 0x00970410 | slot 74 of 0x0129733C | `?IsToFaceTargetAtStart@CCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@UBE_NXZ` |

**Group 2: 30 rows with generated names.** The class comes from the entity registration string and the Alloc that stores the table, or from the def class size
constant, and exists in Ego_r.pdb / FableWin.pdb. The slot comes from landed rows of sibling tables (entity scripts: 2 Init, 3 GetParentScript,
5 OnPredicateFail; def classes: 20 GetSizeofClass). Each spelling is in a PDB set. Per-row evidence is in the row comment. Nothing binds these addresses.

| address | retail place | name |
|---|---|---|
| 0x0085A680 | compare value 7 = CAMERA_POINT_TYPE_SCRIPTED_SPLINE; the non-const twin is 0x0072A430 | `??$GetPointType@VCTCCameraPointScriptedSpline@@@CTCCameraPointDefinitionBase@@QBE_NPAPBVCTCCameraPointScriptedSpline@@@Z` |
| 0x00CDCC00 | slot 0 of 0x012C2EC4 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EGameflowPosition@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x00D2D800 | slot 3 of 0x012CC48C | `?GetParentScript@CPermanentBarrier@CQ_EndGameFocalSitesScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00D34EF0 | slot 20 of 0x012CCC50 | `?GetSizeofClass@CFireHeartPatternDef@@UAEKXZ` |
| 0x00D721E0 | slot 3 of 0x012D292C | `?GetParentScript@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00D73270 | slot 3 of 0x012D29B8 | `?GetParentScript@CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00D9E9C0 | slot 3 of 0x012D6D0C | `?GetParentScript@CBriarRose@CQ_MinionCampScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E1E920 | slot 3 of 0x012E1538 | `?GetParentScript@CM_BanditTrigger@CQR_EscortTraderScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E54D00 | slot 20 of 0x012E5FF0 | `?GetSizeofClass@CConversation@@UAEKXZ` |
| 0x00E5DE40 | slot 3 of 0x012E701C | `?GetParentScript@CBodyGuard@CV_BodyGuardScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E5F290 | slot 3 of 0x012E70C8 | `?GetParentScript@CHenchmanComment@CV_BodyGuardScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E5F690 | slot 3 of 0x012E70E4 | `?GetParentScript@CHenchmanRegionEntranceComment@CV_BodyGuardScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E5F8D0 | slot 3 of 0x012E7100 | `?GetParentScript@CHenchmanRegionExitComment@CV_BodyGuardScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E64DE0 | slot 3 of 0x012E7648 | `?GetParentScript@CChickenSign@CV_ChickenKickingScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E7F020 | slot 3 of 0x012EA620 | `?GetParentScript@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E83980 | slot 3 of 0x012EB0F8 | `?GetParentScript@CFisticuffsMember@CV_FisticuffsClubScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E95650 | slot 3 of 0x012ECCA0 | `?GetParentScript@CM_QuestControl@CV_HauntedHouseScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E95660 | slot 2 of 0x012ECCA0 | `?Init@CM_QuestControl@CV_HauntedHouseScript@NScript@@EAEXXZ` |
| 0x00E95730 | slot 3 of 0x012ECCBC | `?GetParentScript@CM_UndeadHere@CV_HauntedHouseScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E95C90 | slot 3 of 0x012ECD20 | `?GetParentScript@CM_HeroInsideHouse@CV_HauntedHouseScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00E95CA0 | slot 2 of 0x012ECD20 | `?Init@CM_HeroInsideHouse@CV_HauntedHouseScript@NScript@@EAEXXZ` |
| 0x00E95D70 | slot 3 of 0x012ECD3C | `?GetParentScript@CHHUndead@CV_HauntedHouseScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00ED7DA0 | slot 3 of 0x012F3494 | `?GetParentScript@CTB_Bard@CV_TalentlessBardScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00EE0030 | slot 5 of 0x012F425C | `?OnPredicateFail@CTH_Thunder@CV_TravellingHeroesScript@NScript@@EAEXXZ` |
| 0x00EE0C00 | slot 3 of 0x012F439C | `?GetParentScript@CTH_Trigger_Bowerstone@CV_TravellingHeroesScript@NScript@@UBEPAVCScriptBase@@XZ` |
| 0x00F25B30 | slot 20 of 0x012FB288 | `?GetSizeofClass@CArenaRoundDef@@UAEKXZ` |
| 0x00F25E10 | slot 20 of 0x012FB358 | `?GetSizeofClass@CArenaCreatureDef@@UAEKXZ` |
| 0x00F26DE0 | slot 20 of 0x012FB430 | `?GetSizeofClass@CHeroSoulsRoundDef@@UAEKXZ` |
| 0x00F26F30 | slot 20 of 0x012FB498 | `?GetSizeofClass@CHeroSoulsWaveDef@@UAEKXZ` |
| 0x00F29D90 | slot 20 of 0x012FB6E0 | `?GetSizeofClass@CCutsceneDef@@UAEKXZ` |

**Shared headers (guarded opt-ins; nothing changes without the macro).**
- `CCreatureAction_KrakenRoar.h` FABLE_RETAIL_KRAKEN_ATTACK_ACTIONS and `CAIStateGroup_SummonerCharge.h` FABLE_RETAIL_SUMMONERCHARGE_ACTIONS: the other
  anonymous-namespace action classes of the two files, members as in the PDB sets.
- `NScript_CQR_EscortTraderScript.h` FABLE_RETAIL_ESCORT_BANDIT_TRIGGER, `NScript_CV_ChickenKickingScript.h` FABLE_RETAIL_CV_CHICKENKICKINGSCRIPT_CHICKENSIGN: two
  entity classes that the headers only forward-declared.
- `CV_TravellingHeroesScript.h` FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER_PREDICATEFAIL: one virtual.
- `CTCCameraPointGeneralCase.h`, `CTCCameraPointScriptedSpline.h` FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE: the GetPointType member template.

**Proof.** objeq_rename passes on the whole object of every row, and the rows that include a changed header keep their objects (respell_batch --headers).

**Catalog names.** ORACLE_EDITS.tsv sets the auto-re-candidates name of 35 rows to the PDB name. 15 were `sub_...` and one was `_unattributed`: with those names
the tracker would file the rows as catalog_standin, not agree_pdb. 18 were `vfunc_NN` of the right class, and 0x0085A680 named the wrong template argument.

**Tests.** Unchanged.

## Landing
- Queue subject: `land: 48 virtuals in retail class tables take their PDB names from slot and class evidence, 48 rows, 48 tracker moves to agree_pdb (GEN kit GEN_VSLOT_1)`
- Body: `18 Kraken and SummonerCharge action virtuals leave the gap-scan stand-in Get@T. 30 rows that had generated link-only names (18 GetParentScript, 7 GetSizeofClass, 2 Init, OnPredicateFail, TransferOut, GetPointType) take the PDB method of their table slot, and their 30 descriptive_names lines go. Seven shared headers gain guarded opt-ins. objeq_rename 48 / 48.`
