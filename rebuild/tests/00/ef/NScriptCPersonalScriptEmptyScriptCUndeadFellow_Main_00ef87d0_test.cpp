// Behaviour test of 0x00EF87D0 CUndeadFellow::Main, linked with the row's own object: the predicate over Me and the two markers (its tables, what each part holds, and that all of it has ended before the first frame), the spawned ChangeAlpha, the wait for
// the scripting control, the walk, and the end of every local, in order.
// Every outside function and every virtual slot the row uses is a stand-in that notes what it was given; everything else ends the test. The copy and the end of a script
// thing are the ones in the row's object, so the reference counts below are real.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Row@8=?Main@CUndeadFellow@CPersonalScript_EmptyScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:_g_aliveTable=??_7CIsThingAlive@NScript@@6B@")
#pragma comment(linker, "/alternatename:_g_spawnTable=??_7?$CSpawnedFunc1@VCPersonalScript_EmptyScript@NScript@@VCScriptThing@@@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@ClassEnd@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@TextJoin@12")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z=@SpawnMake@16")
#pragma comment(linker, "/alternatename:?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z=@Spawn@16")
#pragma comment(linker, "/alternatename:?ChangeAlpha@CPersonalScript_EmptyScript@NScript@@QAEXVCScriptThing@@@Z=@ChangeAlpha@8")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseEnd@8")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@IsValid@8")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@Release@8")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=@Move@36")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInterrupted@CSpawnedFuncBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Restart@CSuspendableProcessMicrothread@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RunSuspendableProcess@CSuspendableProcessMicrothread@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CSuspendableProcessMicrothread@@MAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:_g_twoTable=??_7?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@6B@")
#pragma comment(linker, "/alternatename:_g_threeTable=??_7?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@6B@")
// The other scripts of the file (escort trader, bandit walker, cinema man, look at me) are in the row's object too; nothing of them may run.
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??4CScriptThing@@QAEAAV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCAttackingBandit@CQR_EscortTraderScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCBanditWalker@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCCinemaMan@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCEntityScriptBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCLookAtMe1@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCQR_EscortTraderScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCTraderToEscort@CQR_EscortTraderScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCUndeadFellow@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ExpressionEnableFollow@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ExpressionEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FadeOutAndKillEntity@@YIXABVCScriptThing@@M_N1@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ForceDisableFollow@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ForceEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentScript@CLookAtMe1@CPersonalScript_EmptyScript@NScript@@UBEPAVCScriptBase@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentScript@CUndeadFellow@CPersonalScript_EmptyScript@NScript@@UBEPAVCScriptBase@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRandomSpeech@CTraderToEscort@CQR_EscortTraderScript@NScript@@AAE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetString@CDefString@@QBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetSuccessType@CQR_EscortTraderScript@NScript@@QAE?AW4EscortTraderSuccessType@12@ABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTraderRandomSpeechEnabled@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InFinalRegion@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CAttackingBandit@CQR_EscortTraderScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CBanditWalker@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CCinemaMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CLookAtMe1@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CUndeadFellow@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsOver@@YI_NABVCScriptThing@@0M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Main@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CQR_EscortTraderScript@NScript@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RegisterMain@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ResetTraderRandomSpeechTime@CQR_EscortTraderScript@NScript@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?TravellingWrongPath@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Thing { void* Table; const char* Data; Block* Info; };                                    // engine/CScriptThing.h, 12 bytes; Data: here the name
struct Alive { void* Table; Thing Who; };                                                        // engine/CIsThingAlive.h, 16 bytes
struct Two { void* Table; Alive First, Second; };                                                // engine/CPredicate_And.h
struct Three { void* Table; Two First; Alive Second; };
struct Handle { void* Table; void* Pointer; const char* Data; Block* Info; };                    // the scripted handle, 16 bytes
struct Text { const char* Chars; };
struct Spawned { void* Table; char Base[0x30]; void* Func; void* Owner; Thing Argument; };       // engine/CSpawnedFunc1.h, 0x48 bytes
static char g_log[4096];
static void Log(const char* format, const char* a = "", const char* b = "", const char* c = "") { char t[256]; std::sprintf(t, format, a, b, c); if (std::strlen(g_log) + std::strlen(t) < sizeof g_log) std::strcat(g_log, t); }
static const char* Bool(int b) { return (b & 0xFF) ? "1" : "0"; }
static const char* Name(const Thing* t) { return t->Data ? t->Data : "none"; }
static void* g_freed[8]; static int g_frees;
void operator delete(void* p) { if (g_frees < 8) g_freed[g_frees++] = p; else Unexpected(); }
static void __fastcall Die(void* data) { Log("die %s;", static_cast<const char*>(data)); }
static Block g_me, g_four, g_five, g_hold;
static Block* Fresh(Block* b, const char* name) { b->Count = 1; b->Delete = &Die; b->Data = const_cast<char*>(name); return b; }
static void* g_thingTable[79];
extern "C" void __fastcall ClassEnd(void*, int) { }
// texts
static int g_texts; static char g_joined[64];
extern "C" Text* __fastcall TextMake(Text* t, int, const char* s, long n) { if (n != -1) Unexpected(); t->Chars = s; ++g_texts; return t; }
extern "C" void __fastcall TextEnd(Text* t, int) { if (!t->Chars) Unexpected(); t->Chars = 0; --g_texts; }
extern "C" Text* __fastcall TextJoin(Text* to, const Text* a, const Text* b) { std::strcpy(g_joined, a->Chars); std::strcat(g_joined, b->Chars); to->Chars = g_joined; ++g_texts; return to; }
// the predicates are the ones in the row's object: three tests, an And of two, an And of three
extern "C" void* g_aliveTable[]; extern "C" void* g_twoTable[]; extern "C" void* g_threeTable[];
// the entity script and its game
static union { unsigned char Raw[0x1C]; void* Align; } g_self;
static void* g_gameTable[80]; static void** g_game = g_gameTable; static char g_parent[0x4C];
static int g_checks, g_termAt, g_fails, g_valid, g_noMemory, g_noFour;
extern "C" bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); return ++g_checks >= g_termAt; }
extern "C" void __fastcall SetPredicate(void* self, int, const Three* p)
{
    if (self != g_self.Raw || p->Table != g_threeTable || p->First.Table != g_twoTable) Unexpected();
    if (p->First.First.Table != g_aliveTable || p->First.Second.Table != g_aliveTable || p->Second.Table != g_aliveTable) Unexpected();
    if (g_me.Count != 4 || (!g_noFour && g_four.Count != 4) || g_five.Count != 3) Unexpected();      // the test, the And of two and the And of three hold Me and Marker4, the test and the And of three Marker5
    Log("predicate %s %s %s;", Name(&p->First.First.Who), Name(&p->First.Second.Who), Name(&p->Second.Who));
}
static void Game(const void* g) { if (g != &g_game) Unexpected(); }
static void __fastcall Trap(void*) { Unexpected(); }
static int g_frames; static void __fastcall Frame(void* g) { Game(g); if (++g_frames > 40) Unexpected(); if (g_frames == 1 && (g_me.Count != 1 || g_four.Count != !g_noFour || g_five.Count != 1)) Unexpected(); Log("frame;"); }   // 40: a walk that never ends
static Thing* __fastcall ByName(void* g, int, Thing* to, const Text* name)
{
    Game(g); Log("thing %s;", name->Chars); to->Table = g_thingTable; to->Data = 0; to->Info = 0;
    if (!std::strcmp(name->Chars, "Marker4")) { if (!g_noFour) { to->Data = "4"; to->Info = Fresh(&g_four, "4"); } }
    else if (!std::strcmp(name->Chars, "Marker5")) { to->Data = "5"; to->Info = Fresh(&g_five, "5"); }
    else Unexpected();
    return to;
}
// the spawned function
extern "C" void* g_spawnTable[]; extern "C" void __fastcall ChangeAlpha(void*, int) { Unexpected(); }
static Spawned g_spawned; static int g_made;
void* operator new(unsigned int size) { if (size != sizeof(Spawned)) Unexpected(); ++g_made; return g_noMemory ? 0 : &g_spawned; }
extern "C" void* __fastcall SpawnMake(void* s, int, const Text* name, unsigned long id) { if (s != &g_spawned || id) Unexpected(); Log("function %s;", name->Chars); return s; }
extern "C" void __fastcall Spawn(void* parent, int, Spawned* s, const Text* region)
{
    if (parent != g_parent) Unexpected();
    if (!s) { Log("spawn nothing '%s';", region->Chars); return; }
    if (s != &g_spawned || s->Table != g_spawnTable || s->Func != reinterpret_cast<void*>(&ChangeAlpha) || s->Owner != g_parent || s->Argument.Info != &g_me) Unexpected();
    Log("spawn %s '%s';", Name(&s->Argument), region->Chars);
}
// the scripted handle
static Handle* g_handle;
static void Same(const void* h) { if (!g_handle || h != g_handle) Unexpected(); }
extern "C" void* __fastcall BaseMake(Handle* h, int) { if (g_handle) Unexpected(); g_handle = h; h->Pointer = 0; h->Data = "not set"; h->Info = &g_hold; Log("+;"); return h; }
extern "C" void __fastcall BaseEnd(Handle* h, int) { Same(h); g_handle = 0; Log("-;"); }
extern "C" bool __fastcall IsValid(Handle* h, int) { Same(h); if (h->Data || h->Info) Unexpected(); Log("valid;"); return g_valid != 0; }
extern "C" void __fastcall Release(Handle* h, int) { Same(h); Log("release;"); }
static bool __fastcall Start(void* g, int, const Thing* t, Handle* h, int priority)
{
    Game(g); Same(h); if (priority != 4 || t != reinterpret_cast<Thing*>(g_self.Raw + 8)) Unexpected(); Log("start %s;", Name(t));
    if (g_fails-- > 0) return false;
    h->Data = "hold"; h->Info = Fresh(&g_hold, "hold"); return true;
}
extern "C" void __fastcall Move(Handle* h, int, const Thing* t, float distance, int type, int a, int b, int c, int d)
{
    Same(h); if (distance != 0.0f || type) Unexpected(); Log("move %s ", Name(t)); Log("%s%s", Bool(a), Bool(b)); Log("%s%s;", Bool(c), Bool(d));
}
extern "C" void __fastcall Row(void*, int);
static void Go(int termAt, int fails, int valid = 0, int noMemory = 0, int noFour = 0)
{
    g_log[0] = 0; g_frees = g_texts = g_checks = g_made = g_frames = 0; g_handle = 0; g_four.Count = g_five.Count = g_hold.Count = 0;
    g_termAt = termAt; g_fails = fails; g_valid = valid; g_noMemory = noMemory; g_noFour = noFour; std::memset(&g_spawned, 0xCC, sizeof g_spawned);
    *reinterpret_cast<void***>(g_self.Raw + 4) = reinterpret_cast<void**>(&g_game); *reinterpret_cast<void**>(g_self.Raw + 0x14) = g_parent;
    Thing* me = reinterpret_cast<Thing*>(g_self.Raw + 8); me->Table = g_thingTable; me->Data = "Me"; me->Info = Fresh(&g_me, "Me");
    Row(g_self.Raw, 0);
}
static bool Whole(long me, void* a = 0, void* b = 0, void* c = 0)   // every text and handle ended; Me is held by the script and the spawned function; each block that died is freed once, in this order
{
    int n = (a != 0) + (b != 0) + (c != 0);
    return !g_texts && !g_handle && g_me.Count == me && g_frees == n && (n < 1 || g_freed[0] == a) && (n < 2 || g_freed[1] == b) && (n < 3 || g_freed[2] == c);
}
#define CHECK(x) if (!(x)) { std::printf("00ef87d0_TEST FAIL line %d [%s]\n", __LINE__, g_log); return 1; }
int main()
{
    int i; for (i = 0; i < 80; ++i) g_gameTable[i] = &Trap; for (i = 0; i < 79; ++i) g_thingTable[i] = &Trap;
    g_gameTable[7] = &Frame; g_gameTable[8] = &Start; g_gameTable[72] = &ByName;
#define PREDICATE(F) "predicate Me " F " 5;"
#define BEGIN "thing Marker4;thing Marker5;" PREDICATE("4") "frame;"
#define SPAWN "function ParentClass.ChangeAlpha;spawn Me '';"
#define WALK "move 4 1101;move 5 1101;frame;"
#define ENDS "die 5;die 4;"
    Go(1, 0); CHECK(!std::strcmp(g_log, BEGIN ENDS) && Whole(1, &g_five, &g_four) && !g_made);                                      // ended at once: nothing is spawned
    Go(2, 0); CHECK(!std::strcmp(g_log, BEGIN SPAWN "+;valid;start Me;die hold;-;" ENDS) && Whole(2, &g_hold, &g_five, &g_four) && g_made == 1);
    Go(4, 0); CHECK(!std::strcmp(g_log, BEGIN SPAWN "+;valid;start Me;" WALK "die hold;-;" ENDS) && Whole(2, &g_hold, &g_five, &g_four));
    Go(5, 0); CHECK(!std::strcmp(g_log, BEGIN SPAWN "+;valid;start Me;" WALK WALK "die hold;-;" ENDS) && Whole(2, &g_hold, &g_five, &g_four));
    Go(2, 9); CHECK(!std::strcmp(g_log, BEGIN SPAWN "+;valid;start Me;frame;-;" ENDS) && Whole(2, &g_five, &g_four));                 // ended while it waits for the control
    Go(6, 2); CHECK(!std::strcmp(g_log, BEGIN SPAWN "+;valid;start Me;frame;start Me;frame;start Me;" WALK "die hold;-;" ENDS) && Whole(2, &g_hold, &g_five, &g_four));
    Go(2, 0, 1); CHECK(!std::strcmp(g_log, BEGIN SPAWN "+;valid;release;start Me;die hold;-;" ENDS) && Whole(2, &g_hold, &g_five, &g_four));
    Go(2, 0, 0, 1); CHECK(!std::strcmp(g_log, BEGIN "spawn nothing '';+;valid;start Me;die hold;-;" ENDS) && Whole(1, &g_hold, &g_five, &g_four));   // no memory: no texts, no copy of Me
    Go(4, 0, 0, 0, 1); CHECK(!std::strcmp(g_log, "thing Marker4;thing Marker5;" PREDICATE("none") "frame;" SPAWN "+;valid;start Me;move none 1101;move 5 1101;frame;die hold;-;die 5;") && Whole(2, &g_hold, &g_five));   // no Marker4
    std::printf("00ef87d0_TEST PASS\n");
    return 0;
}
