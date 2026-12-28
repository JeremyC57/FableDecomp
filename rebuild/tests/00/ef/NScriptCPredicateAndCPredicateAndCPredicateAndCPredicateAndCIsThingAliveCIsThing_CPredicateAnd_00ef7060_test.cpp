// Behaviour test of 0x00EF7060, the implicit copy constructor of the five-term NScript::CPredicate_And, linked with the row's own object: a filled predicate is copied; every thing
// shares the object of its own source and counts once more, one thing holds nothing; every level and every term gets the table of its class. Through the table of each level: slot 0 asks the
// terms from left to right and stops at the first one that is not alive, slot 1 makes a copy of its own (or none without memory), slot 2 ends what stands there, with and without the free. An object that its source still holds stays; one that nobody holds any more goes, and its block is freed.
// TERMS terms: TERMS - 1 tables of the nested predicates (the whole one first, the pair last), then the terms from left to right.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Copy@12=??0?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseEnd@8")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@CopyThing@12")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=@Test1@8")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=@Clone1@8")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_Unexpected")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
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
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCEntityScriptBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCTraderToEscort@CQR_EscortTraderScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CAttackingBandit@CQR_EscortTraderScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCAttackingBandit@CQR_EscortTraderScript@NScript@@UAEPAXI@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CBanditWalker@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCBanditWalker@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CCinemaMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCCinemaMan@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetSuccessType@CQR_EscortTraderScript@NScript@@QAE?AW4EscortTraderSuccessType@12@ABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InFinalRegion@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?TravellingWrongPath@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ExpressionEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ForceEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??4CScriptThing@@QAEAAV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsOver@@YI_NABVCScriptThing@@0M@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ResetTraderRandomSpeechTime@CQR_EscortTraderScript@NScript@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRandomSpeech@CTraderToEscort@CQR_EscortTraderScript@NScript@@AAE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTraderRandomSpeechEnabled@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FadeOutAndKillEntity@@YIXABVCScriptThing@@M_N1@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ForceDisableFollow@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ExpressionEnableFollow@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetString@CDefString@@QBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CQR_EscortTraderScript@NScript@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Main@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RegisterMain@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCQR_EscortTraderScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
enum { TERMS = 5, EMPTY = 1 };                                                                  // the second thing holds nothing
typedef const void* const* Table;
struct Block { unsigned long Count; void (__fastcall *Delete)(void*); void* Data; };             // CCPPointerInfo
struct Thing { Table Slots; void* Data; Block* Info; };                                          // CScriptThing, 12 bytes
struct Term { Table Slots; Thing Subject; };                                                     // NScript::CIsThingAlive, 16 bytes
struct Predicate { Table Level[TERMS - 1]; Term Terms[TERMS]; };
static char g_log[512];
static void Log(const char* what, int number) { char t[32]; std::sprintf(t, "%s%d ", what, number); if (std::strlen(g_log) + std::strlen(t) < sizeof g_log) std::strcat(g_log, t); else Unexpected(); }
static Predicate g_from, g_to[3]; static Predicate* const g_copy = g_to + 1;
static char g_object[TERMS]; static Block g_block[TERMS];
extern "C" void __fastcall BaseEnd(Thing* t, int) { for (int i = 0; i < TERMS; ++i) if (t == &g_copy->Terms[i].Subject) { Log("end", i + 1); return; } Unexpected(); }
static void __fastcall Gone(void* data) { for (int i = 0; i < TERMS; ++i) if (data == g_object + i) { Log("gone", i + 1); return; } Unexpected(); }
static void* g_freed;
static Predicate g_heap[3]; static unsigned long g_wanted; static bool g_memory;                 // slot 1 makes its copy in g_heap[1]
void* operator new(size_t size) { if (size != g_wanted) Unexpected(); Log("new", 0); return g_memory ? &g_heap[1] : 0; }
static const void* const g_things[1] = { 0 };                                                    // the table of the copied things
extern "C" Thing* __fastcall CopyThing(Thing* t, int, const Thing* from)
{
    t->Slots = g_things; t->Data = from->Data; t->Info = from->Info; if (t->Info) ++t->Info->Count; return t;
}
static int g_alive;                                                                              // one bit for each term of the copy
void operator delete(void* p)
{
    for (int i = 0; i < TERMS; ++i) if (p == g_block + i) { Log("block", i + 1); return; }
    if (g_freed || !p) Unexpected(); g_freed = p; Log("free", 0);
}
extern "C" bool __fastcall Test1(const void* p, int)
{
    for (int i = 0; i < TERMS; ++i) if (p == &g_copy->Terms[i]) { Log("ask", i + 1); return (g_alive >> i & 1) != 0; }
    Unexpected(); return false;
}
extern "C" void* __fastcall Clone1(const void*, int) { Log("clone", 1); return 0; }
extern "C" Predicate* __fastcall Copy(Predicate* self, int, const Predicate* other);
typedef bool (__fastcall *Test)(const void*, int);
typedef void* (__fastcall *Clone)(const void*, int);
typedef void* (__fastcall *Destroy)(void*, int, unsigned int);
#define CHECK(x) if (!(x)) { std::printf("00ef7060_TEST FAIL line %d [%s]\n", __LINE__, g_log); return 1; }
static bool Said(const char* expected) { bool same = !std::strcmp(g_log, expected); if (same) g_log[0] = 0; return same; }
static void Hold(unsigned long count) { for (int i = 0; i < TERMS; ++i) { g_block[i].Count = count; g_block[i].Delete = &Gone; g_block[i].Data = g_object + i; } }
static bool Held(int first, int end, unsigned long inside, unsigned long outside)                // the blocks of the terms [first, end) and the others
{
    for (int i = 0; i < TERMS; ++i) if (g_block[i].Count != (i >= first && i < end && i != EMPTY ? inside : outside)) return false;
    return true;
}
static void Fill()
{
    static const char tables[TERMS * 2] = { 0 }; int i;                                          // the source's table words are no tables: a copy that takes them over is seen
    std::memset(g_to, 0xA5, sizeof g_to);
    for (i = 0; i < TERMS - 1; ++i) g_from.Level[i] = reinterpret_cast<Table>(tables + i);
    for (i = 0; i < TERMS; ++i) { g_from.Terms[i].Slots = g_from.Terms[i].Subject.Slots = reinterpret_cast<Table>(tables + TERMS + i); }
    for (i = 0; i < TERMS; ++i) { Thing& t = g_from.Terms[i].Subject; t.Data = i == EMPTY ? 0 : g_object + i; t.Info = i == EMPTY ? 0 : g_block + i; }
    Hold(1);
    g_freed = 0; g_log[0] = 0;
}
static bool Untouched(const void* p) { for (size_t i = 0; i < sizeof(Predicate); ++i) if (static_cast<const unsigned char*>(p)[i] != 0xA5) return false; return true; }
static const char* Ends(int first, int end, bool last, bool freed)                               // the terms end from right to left; the last holder lets the object go
{
    static char t[256]; t[0] = 0;
    for (int i = end - 1; i >= first; --i) std::sprintf(t + std::strlen(t), last && i != EMPTY ? "gone%d block%d end%d " : "end%d ", i + 1, i + 1, i + 1);
    if (freed) std::strcat(t, "free0 "); return t;
}
int main()
{
    int i, w; char expected[32]; Predicate before;
    CHECK(sizeof(Predicate) == 4 * (TERMS - 1) + 16 * TERMS);
    Fill(); before = g_from;
    CHECK(Copy(g_copy, 0, &g_from) == g_copy);
    CHECK(Said("") && Held(0, TERMS, 2, 1) && !std::memcmp(&before, &g_from, sizeof before) && Untouched(g_to) && Untouched(g_to + 2));
    for (i = 0; i < TERMS; ++i)
    {
        const Thing& to = g_copy->Terms[i].Subject; const Thing& from = g_from.Terms[i].Subject;
        CHECK(to.Data == from.Data && to.Info == from.Info && to.Slots != from.Slots && to.Slots == g_copy->Terms[0].Subject.Slots);
        CHECK(to.Slots != g_copy->Terms[i].Slots && reinterpret_cast<size_t>(to.Slots) != 0xA5A5A5A5);
    }
    const Predicate made = *g_copy;                                                              // the tables, before anything is ended
    for (i = 0; i < TERMS - 1; ++i) CHECK(made.Level[i] != g_from.Level[i]); for (i = 0; i < TERMS; ++i) CHECK(made.Terms[i].Slots != g_from.Terms[i].Slots);
    for (i = 0; i < TERMS - 1; ++i)                                                              // the level at 4 * i holds TERMS - i terms
    {
        const int terms = TERMS - i; const size_t size = 4 * (terms - 1) + 16 * terms; const char* const part = reinterpret_cast<const char*>(&g_copy->Level[i]);
        // the levels stand at the front, the terms behind all of them: level i starts at word i and ends behind its last term
        for (g_alive = 0; g_alive < 1 << terms; ++g_alive)
        {
            char asked[64] = ""; for (w = 0; w < terms; ++w) { std::sprintf(asked + std::strlen(asked), "ask%d ", w + 1); if (!(g_alive >> w & 1)) break; }
            CHECK(reinterpret_cast<Test>(made.Level[i][0])(part, 0) == (w == terms) && Said(asked));
        }
        for (int memory = 0; memory < 2; ++memory)
        {
            std::memset(g_heap, 0xA5, sizeof g_heap); Hold(2); g_wanted = size; g_memory = memory != 0;
            CHECK(reinterpret_cast<Clone>(made.Level[i][1])(part, 0) == (memory ? &g_heap[1] : 0) && Said("new0 ") && Held(0, terms, 2 + memory, 2));
            CHECK(memory ? !std::memcmp(&g_heap[1], part, size) : Untouched(&g_heap[1]));
            for (w = static_cast<int>(size); w < static_cast<int>(sizeof(Predicate)); ++w) CHECK(reinterpret_cast<unsigned char*>(&g_heap[1])[w] == 0xA5);
            CHECK(Untouched(g_heap) && Untouched(g_heap + 2) && !std::memcmp(g_copy, &made, sizeof made));
        }
    }
    for (i = 0; i < TERMS; ++i)
    {
        CHECK(made.Terms[i].Slots == made.Terms[0].Slots);
        g_alive = 1 << i; std::sprintf(expected, "ask%d clone1 ", i + 1);
        CHECK(reinterpret_cast<Test>(made.Terms[i].Slots[0])(&g_copy->Terms[i], 0)); reinterpret_cast<Clone>(made.Terms[i].Slots[1])(&g_copy->Terms[i], 0); CHECK(Said(expected));
    }
    for (unsigned int run = 0; run < 4; ++run)                                                  // with and without the free, held once more or not
    {
        const unsigned int flags = run & 1; const unsigned long count = run < 2 ? 2 : 1; const bool last = count == 1;
        for (i = 0; i < TERMS - 1; ++i)
        {
            *g_copy = made; Hold(count); g_freed = 0; void* part = &g_copy->Level[i];
            CHECK(reinterpret_cast<Destroy>(made.Level[i][2])(part, 0, flags) == part && Said(Ends(0, TERMS - i, last, flags != 0)) && Held(0, TERMS - i, count - 1, count) && g_freed == (flags ? part : 0));
            for (w = 0; w < TERMS - 1; ++w) CHECK(w < i ? g_copy->Level[w] == made.Level[w] : g_copy->Level[w] == g_copy->Level[TERMS - 2]);   // the ended levels are left with the base's table
            const Table base = g_copy->Level[TERMS - 2]; for (w = 0; w < TERMS - 1; ++w) CHECK(base != made.Level[w]);
            CHECK(base != made.Terms[0].Slots); g_freed = 0;
            CHECK(reinterpret_cast<Destroy>(base[2])(part, 0, flags) == part && Said(flags ? "free0 " : "") && g_freed == (flags ? part : 0));
        }
        for (i = 0; i < TERMS; ++i)
        {
            *g_copy = made; Hold(count); g_freed = 0; Term* term = &g_copy->Terms[i];
            CHECK(reinterpret_cast<Destroy>(made.Terms[i].Slots[2])(term, 0, flags) == term && Said(Ends(i, i + 1, last, flags != 0)) && Held(i, i + 1, count - 1, count) && g_freed == (flags ? static_cast<void*>(term) : 0));
        }
    }
    CHECK(Untouched(g_to) && Untouched(g_to + 2));
    std::printf("00ef7060_TEST PASS\n");
    return 0;
}
