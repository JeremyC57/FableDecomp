// Links the row's object: the end of CAIBrain::StateGroupInfo, the function its initializer registers. Before main the table of 203 state groups is made in order: the name each class's GetName gives and that class's Alloc,
// and an empty name without an Alloc behind them. Every temporary name is destroyed; at the program's end the names of the table are destroyed in turned order. GetName, Alloc and the members of CCharString are bound here; the result
// is told by a function that is registered before the initializer runs and thus called after the table's end.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Name { const char* Text; }; struct Info { Name Text; const void* Make; };
extern "C" Info Table[203]; static int g_live = 0, g_asked = 0, g_gone = 0; static bool g_in_main = false; enum { GROUPS = 202 };
extern "C" Name* __fastcall N0(Name* to) { CHECK(g_asked++ == 0); to->Text = "CAIStateGroup_MinionWander"; ++g_live; return to; } extern "C" char A0 = 0;
extern "C" Name* __fastcall N1(Name* to) { CHECK(g_asked++ == 1); to->Text = "CAIStateGroup_MinionSleep"; ++g_live; return to; } extern "C" char A1 = 0;
extern "C" Name* __fastcall N2(Name* to) { CHECK(g_asked++ == 2); to->Text = "CAIStateGroup_GoToBed"; ++g_live; return to; } extern "C" char A2 = 0;
extern "C" Name* __fastcall N3(Name* to) { CHECK(g_asked++ == 3); to->Text = "CAIStateGroup_MinionWorkInInn"; ++g_live; return to; } extern "C" char A3 = 0;
extern "C" Name* __fastcall N4(Name* to) { CHECK(g_asked++ == 4); to->Text = "CAIStateGroup_MinionFindPersonalSpace"; ++g_live; return to; } extern "C" char A4 = 0;
extern "C" Name* __fastcall N5(Name* to) { CHECK(g_asked++ == 5); to->Text = "CAIStateGroup_MinionReactToPlayerInteraction"; ++g_live; return to; } extern "C" char A5 = 0;
extern "C" Name* __fastcall N6(Name* to) { CHECK(g_asked++ == 6); to->Text = "CAIStateGroup_MinionGuardHeardYellForHelp"; ++g_live; return to; } extern "C" char A6 = 0;
extern "C" Name* __fastcall N7(Name* to) { CHECK(g_asked++ == 7); to->Text = "CAIStateGroup_MinionGuardReactToPlayerWithWeapon"; ++g_live; return to; } extern "C" char A7 = 0;
extern "C" Name* __fastcall N8(Name* to) { CHECK(g_asked++ == 8); to->Text = "CAIStateGroup_MinionGuardReactToBodyFoundMessage"; ++g_live; return to; } extern "C" char A8 = 0;
extern "C" Name* __fastcall N9(Name* to) { CHECK(g_asked++ == 9); to->Text = "CAIStateGroup_BanditSitRoundCampfire"; ++g_live; return to; } extern "C" char A9 = 0;
extern "C" Name* __fastcall N10(Name* to) { CHECK(g_asked++ == 10); to->Text = "CAIStateGroup_MinionReactToCriminal"; ++g_live; return to; } extern "C" char A10 = 0;
extern "C" Name* __fastcall N11(Name* to) { CHECK(g_asked++ == 11); to->Text = "CAIStateGroup_MinionGuardReactToCriminal"; ++g_live; return to; } extern "C" char A11 = 0;
extern "C" Name* __fastcall N12(Name* to) { CHECK(g_asked++ == 12); to->Text = "CAIStateGroup_MinionGuardReactToBribe"; ++g_live; return to; } extern "C" char A12 = 0;
extern "C" Name* __fastcall N13(Name* to) { CHECK(g_asked++ == 13); to->Text = "CAIStateGroup_PerformAction"; ++g_live; return to; } extern "C" char A13 = 0;
extern "C" Name* __fastcall N14(Name* to) { CHECK(g_asked++ == 14); to->Text = "CAIStateGroup_MinionFaceHero"; ++g_live; return to; } extern "C" char A14 = 0;
extern "C" Name* __fastcall N15(Name* to) { CHECK(g_asked++ == 15); to->Text = "CAIStateGroup_MinionPutOutFires"; ++g_live; return to; } extern "C" char A15 = 0;
extern "C" Name* __fastcall N16(Name* to) { CHECK(g_asked++ == 16); to->Text = "CAIStateGroup_MinionWatchFires"; ++g_live; return to; } extern "C" char A16 = 0;
extern "C" Name* __fastcall N17(Name* to) { CHECK(g_asked++ == 17); to->Text = "CAIStateGroup_MinionReactToAlert"; ++g_live; return to; } extern "C" char A17 = 0;
extern "C" Name* __fastcall N18(Name* to) { CHECK(g_asked++ == 18); to->Text = "CAIStateGroup_MinionReactToEnemy"; ++g_live; return to; } extern "C" char A18 = 0;
extern "C" Name* __fastcall N19(Name* to) { CHECK(g_asked++ == 19); to->Text = "CAIStateGroup_MinionReactToCorpse"; ++g_live; return to; } extern "C" char A19 = 0;
extern "C" Name* __fastcall N20(Name* to) { CHECK(g_asked++ == 20); to->Text = "CAIStateGroup_MinionReactToUnconsciousPerson"; ++g_live; return to; } extern "C" char A20 = 0;
extern "C" Name* __fastcall N21(Name* to) { CHECK(g_asked++ == 21); to->Text = "CAIStateGroup_MinionHasInformation"; ++g_live; return to; } extern "C" char A21 = 0;
extern "C" Name* __fastcall N22(Name* to) { CHECK(g_asked++ == 22); to->Text = "CAIStateGroup_MinionSitOnSeat"; ++g_live; return to; } extern "C" char A22 = 0;
extern "C" Name* __fastcall N23(Name* to) { CHECK(g_asked++ == 23); to->Text = "CAIStateGroup_MinionSitAtWork"; ++g_live; return to; } extern "C" char A23 = 0;
extern "C" Name* __fastcall N24(Name* to) { CHECK(g_asked++ == 24); to->Text = "CAIStateGroup_MinionSitAtHome"; ++g_live; return to; } extern "C" char A24 = 0;
extern "C" Name* __fastcall N25(Name* to) { CHECK(g_asked++ == 25); to->Text = "CAIStateGroup_MinionSitAtInn"; ++g_live; return to; } extern "C" char A25 = 0;
extern "C" Name* __fastcall N26(Name* to) { CHECK(g_asked++ == 26); to->Text = "CAIStateGroup_MinionSitAtSchool"; ++g_live; return to; } extern "C" char A26 = 0;
extern "C" Name* __fastcall N27(Name* to) { CHECK(g_asked++ == 27); to->Text = "CAIStateGroup_MinionSitOutside"; ++g_live; return to; } extern "C" char A27 = 0;
extern "C" Name* __fastcall N28(Name* to) { CHECK(g_asked++ == 28); to->Text = "CAIStateGroup_MinionListenToStory"; ++g_live; return to; } extern "C" char A28 = 0;
extern "C" Name* __fastcall N29(Name* to) { CHECK(g_asked++ == 29); to->Text = "CAIStateGroup_SitRoundCampfire"; ++g_live; return to; } extern "C" char A29 = 0;
extern "C" Name* __fastcall N30(Name* to) { CHECK(g_asked++ == 30); to->Text = "CAIStateGroup_MinionCuriosity"; ++g_live; return to; } extern "C" char A30 = 0;
extern "C" Name* __fastcall N31(Name* to) { CHECK(g_asked++ == 31); to->Text = "CAIStateGroup_MinionGossip"; ++g_live; return to; } extern "C" char A31 = 0;
extern "C" Name* __fastcall N32(Name* to) { CHECK(g_asked++ == 32); to->Text = "CAIStateGroup_BanditGossip"; ++g_live; return to; } extern "C" char A32 = 0;
extern "C" Name* __fastcall N33(Name* to) { CHECK(g_asked++ == 33); to->Text = "CAIStateGroup_MinionMotherProtectFamily"; ++g_live; return to; } extern "C" char A33 = 0;
extern "C" Name* __fastcall N34(Name* to) { CHECK(g_asked++ == 34); to->Text = "CAIStateGroup_MinionKidAnnoy"; ++g_live; return to; } extern "C" char A34 = 0;
extern "C" Name* __fastcall N35(Name* to) { CHECK(g_asked++ == 35); to->Text = "CAIStateGroup_MinionKidGroupTag"; ++g_live; return to; } extern "C" char A35 = 0;
extern "C" Name* __fastcall N36(Name* to) { CHECK(g_asked++ == 36); to->Text = "CAIStateGroup_MinionKidCalledToMother"; ++g_live; return to; } extern "C" char A36 = 0;
extern "C" Name* __fastcall N37(Name* to) { CHECK(g_asked++ == 37); to->Text = "CAIStateGroup_CreatureFindCover"; ++g_live; return to; } extern "C" char A37 = 0;
extern "C" Name* __fastcall N38(Name* to) { CHECK(g_asked++ == 38); to->Text = "CAIStateGroup_ChickenPanic"; ++g_live; return to; } extern "C" char A38 = 0;
extern "C" Name* __fastcall N39(Name* to) { CHECK(g_asked++ == 39); to->Text = "CAIStateGroup_ChickenBeg"; ++g_live; return to; } extern "C" char A39 = 0;
extern "C" Name* __fastcall N40(Name* to) { CHECK(g_asked++ == 40); to->Text = "CAIStateGroup_FireflyWander"; ++g_live; return to; } extern "C" char A40 = 0;
extern "C" Name* __fastcall N41(Name* to) { CHECK(g_asked++ == 41); to->Text = "CAIStateGroup_ButterflyWander"; ++g_live; return to; } extern "C" char A41 = 0;
extern "C" Name* __fastcall N42(Name* to) { CHECK(g_asked++ == 42); to->Text = "CAIStateGroup_SmallBirdWander"; ++g_live; return to; } extern "C" char A42 = 0;
extern "C" Name* __fastcall N43(Name* to) { CHECK(g_asked++ == 43); to->Text = "CAIStateGroup_BirdFlyToFood"; ++g_live; return to; } extern "C" char A43 = 0;
extern "C" Name* __fastcall N44(Name* to) { CHECK(g_asked++ == 44); to->Text = "CAIStateGroup_BirdGroundWander"; ++g_live; return to; } extern "C" char A44 = 0;
extern "C" Name* __fastcall N45(Name* to) { CHECK(g_asked++ == 45); to->Text = "CAIStateGroup_BirdStartled"; ++g_live; return to; } extern "C" char A45 = 0;
extern "C" Name* __fastcall N46(Name* to) { CHECK(g_asked++ == 46); to->Text = "CAIStateGroup_Guard"; ++g_live; return to; } extern "C" char A46 = 0;
extern "C" Name* __fastcall N47(Name* to) { CHECK(g_asked++ == 47); to->Text = "CAIStateGroup_Wander"; ++g_live; return to; } extern "C" char A47 = 0;
extern "C" Name* __fastcall N48(Name* to) { CHECK(g_asked++ == 48); to->Text = "CAIStateGroup_ChickenWander"; ++g_live; return to; } extern "C" char A48 = 0;
extern "C" Name* __fastcall N49(Name* to) { CHECK(g_asked++ == 49); to->Text = "CAIStateGroup_WanderAroundInitialPos"; ++g_live; return to; } extern "C" char A49 = 0;
extern "C" Name* __fastcall N50(Name* to) { CHECK(g_asked++ == 50); to->Text = "CAIStateGroup_MeleeCombatNearby"; ++g_live; return to; } extern "C" char A50 = 0;
extern "C" Name* __fastcall N51(Name* to) { CHECK(g_asked++ == 51); to->Text = "CAIStateGroup_MeleeCombatNearby2"; ++g_live; return to; } extern "C" char A51 = 0;
extern "C" Name* __fastcall N52(Name* to) { CHECK(g_asked++ == 52); to->Text = "CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose"; ++g_live; return to; } extern "C" char A52 = 0;
extern "C" Name* __fastcall N53(Name* to) { CHECK(g_asked++ == 53); to->Text = "CAIStateGroup_NonVillageGuardPatrol"; ++g_live; return to; } extern "C" char A53 = 0;
extern "C" Name* __fastcall N54(Name* to) { CHECK(g_asked++ == 54); to->Text = "CAIStateGroup_SeekEnemy"; ++g_live; return to; } extern "C" char A54 = 0;
extern "C" Name* __fastcall N55(Name* to) { CHECK(g_asked++ == 55); to->Text = "CAIStateGroup_SeekScriptTarget"; ++g_live; return to; } extern "C" char A55 = 0;
extern "C" Name* __fastcall N56(Name* to) { CHECK(g_asked++ == 56); to->Text = "CAIStateGroup_StealthSeekEnemy"; ++g_live; return to; } extern "C" char A56 = 0;
extern "C" Name* __fastcall N57(Name* to) { CHECK(g_asked++ == 57); to->Text = "CAIStateGroup_RangedCombatUsePreferredFirePoint"; ++g_live; return to; } extern "C" char A57 = 0;
extern "C" Name* __fastcall N58(Name* to) { CHECK(g_asked++ == 58); to->Text = "CAIStateGroup_CreatureRangedCombatUseWillShield"; ++g_live; return to; } extern "C" char A58 = 0;
extern "C" Name* __fastcall N59(Name* to) { CHECK(g_asked++ == 59); to->Text = "CAIStateGroup_VillageTaskTorch"; ++g_live; return to; } extern "C" char A59 = 0;
extern "C" Name* __fastcall N60(Name* to) { CHECK(g_asked++ == 60); to->Text = "CAIStateGroup_VillageTaskPatrol"; ++g_live; return to; } extern "C" char A60 = 0;
extern "C" Name* __fastcall N61(Name* to) { CHECK(g_asked++ == 61); to->Text = "CAIStateGroup_VillageTaskSecuritySweep"; ++g_live; return to; } extern "C" char A61 = 0;
extern "C" Name* __fastcall N62(Name* to) { CHECK(g_asked++ == 62); to->Text = "CAIStateGroup_VillageTaskPickCrops"; ++g_live; return to; } extern "C" char A62 = 0;
extern "C" Name* __fastcall N63(Name* to) { CHECK(g_asked++ == 63); to->Text = "CAIStateGroup_VillageTaskHorn"; ++g_live; return to; } extern "C" char A63 = 0;
extern "C" Name* __fastcall N64(Name* to) { CHECK(g_asked++ == 64); to->Text = "CAIStateGroup_KidWanderNearKids"; ++g_live; return to; } extern "C" char A64 = 0;
extern "C" Name* __fastcall N65(Name* to) { CHECK(g_asked++ == 65); to->Text = "CAIStateGroup_KidWatchHopscotch"; ++g_live; return to; } extern "C" char A65 = 0;
extern "C" Name* __fastcall N66(Name* to) { CHECK(g_asked++ == 66); to->Text = "CAIStateGroup_KidPlayHopscotch"; ++g_live; return to; } extern "C" char A66 = 0;
extern "C" Name* __fastcall N67(Name* to) { CHECK(g_asked++ == 67); to->Text = "CAIStateGroup_KidHurtSelfRunToMother"; ++g_live; return to; } extern "C" char A67 = 0;
extern "C" Name* __fastcall N68(Name* to) { CHECK(g_asked++ == 68); to->Text = "CAIStateGroup_KidReactToBlockage"; ++g_live; return to; } extern "C" char A68 = 0;
extern "C" Name* __fastcall N69(Name* to) { CHECK(g_asked++ == 69); to->Text = "CAIStateGroup_IdleAtHome"; ++g_live; return to; } extern "C" char A69 = 0;
extern "C" Name* __fastcall N70(Name* to) { CHECK(g_asked++ == 70); to->Text = "CAIStateGroup_WorkAtSchool"; ++g_live; return to; } extern "C" char A70 = 0;
extern "C" Name* __fastcall N71(Name* to) { CHECK(g_asked++ == 71); to->Text = "CAIStateGroup_TellStory"; ++g_live; return to; } extern "C" char A71 = 0;
extern "C" Name* __fastcall N72(Name* to) { CHECK(g_asked++ == 72); to->Text = "CAIStateGroup_WorkInWarehouse"; ++g_live; return to; } extern "C" char A72 = 0;
extern "C" Name* __fastcall N73(Name* to) { CHECK(g_asked++ == 73); to->Text = "CAIStateGroup_WorkSawingWood"; ++g_live; return to; } extern "C" char A73 = 0;
extern "C" Name* __fastcall N74(Name* to) { CHECK(g_asked++ == 74); to->Text = "CAIStateGroup_WorkHammerAnvil"; ++g_live; return to; } extern "C" char A74 = 0;
extern "C" Name* __fastcall N75(Name* to) { CHECK(g_asked++ == 75); to->Text = "CAIStateGroup_ThrowLogsOnFire"; ++g_live; return to; } extern "C" char A75 = 0;
extern "C" Name* __fastcall N76(Name* to) { CHECK(g_asked++ == 76); to->Text = "CAIStateGroup_StayNearSchool"; ++g_live; return to; } extern "C" char A76 = 0;
extern "C" Name* __fastcall N77(Name* to) { CHECK(g_asked++ == 77); to->Text = "CAIStateGroup_CleanHouse"; ++g_live; return to; } extern "C" char A77 = 0;
extern "C" Name* __fastcall N78(Name* to) { CHECK(g_asked++ == 78); to->Text = "CAIStateGroup_CleanWork"; ++g_live; return to; } extern "C" char A78 = 0;
extern "C" Name* __fastcall N79(Name* to) { CHECK(g_asked++ == 79); to->Text = "CAIStateGroup_SitForMeal"; ++g_live; return to; } extern "C" char A79 = 0;
extern "C" Name* __fastcall N80(Name* to) { CHECK(g_asked++ == 80); to->Text = "CAIStateGroup_PrepareMeal"; ++g_live; return to; } extern "C" char A80 = 0;
extern "C" Name* __fastcall N81(Name* to) { CHECK(g_asked++ == 81); to->Text = "CAIStateGroup_GazeAtHome"; ++g_live; return to; } extern "C" char A81 = 0;
extern "C" Name* __fastcall N82(Name* to) { CHECK(g_asked++ == 82); to->Text = "CAIStateGroup_GazeAtWork"; ++g_live; return to; } extern "C" char A82 = 0;
extern "C" Name* __fastcall N83(Name* to) { CHECK(g_asked++ == 83); to->Text = "CAIStateGroup_GazeOutside"; ++g_live; return to; } extern "C" char A83 = 0;
extern "C" Name* __fastcall N84(Name* to) { CHECK(g_asked++ == 84); to->Text = "CAIStateGroup_WanderAroundShops"; ++g_live; return to; } extern "C" char A84 = 0;
extern "C" Name* __fastcall N85(Name* to) { CHECK(g_asked++ == 85); to->Text = "CAIStateGroup_StayNearFoodHall"; ++g_live; return to; } extern "C" char A85 = 0;
extern "C" Name* __fastcall N86(Name* to) { CHECK(g_asked++ == 86); to->Text = "CAIStateGroup_GoToPub"; ++g_live; return to; } extern "C" char A86 = 0;
extern "C" Name* __fastcall N87(Name* to) { CHECK(g_asked++ == 87); to->Text = "CAIStateGroup_SitInPub"; ++g_live; return to; } extern "C" char A87 = 0;
extern "C" Name* __fastcall N88(Name* to) { CHECK(g_asked++ == 88); to->Text = "CAIStateGroup_LightHomeCandle"; ++g_live; return to; } extern "C" char A88 = 0;
extern "C" Name* __fastcall N89(Name* to) { CHECK(g_asked++ == 89); to->Text = "CAIStateGroup_LightWorkCandle"; ++g_live; return to; } extern "C" char A89 = 0;
extern "C" Name* __fastcall N90(Name* to) { CHECK(g_asked++ == 90); to->Text = "CAIStateGroup_SeekPerceivedThing"; ++g_live; return to; } extern "C" char A90 = 0;
extern "C" Name* __fastcall N91(Name* to) { CHECK(g_asked++ == 91); to->Text = "CAIStateGroup_FollowPlayer"; ++g_live; return to; } extern "C" char A91 = 0;
extern "C" Name* __fastcall N92(Name* to) { CHECK(g_asked++ == 92); to->Text = "CAIStateGroup_MinionHawkingFromStall"; ++g_live; return to; } extern "C" char A92 = 0;
extern "C" Name* __fastcall N93(Name* to) { CHECK(g_asked++ == 93); to->Text = "CAIStateGroup_BuyFromSeller"; ++g_live; return to; } extern "C" char A93 = 0;
extern "C" Name* __fastcall N94(Name* to) { CHECK(g_asked++ == 94); to->Text = "CAIStateGroup_SellToBuyer"; ++g_live; return to; } extern "C" char A94 = 0;
extern "C" Name* __fastcall N95(Name* to) { CHECK(g_asked++ == 95); to->Text = "CAIStateGroup_HandyMan"; ++g_live; return to; } extern "C" char A95 = 0;
extern "C" Name* __fastcall N96(Name* to) { CHECK(g_asked++ == 96); to->Text = "CAIStateGroup_LookAtInterestingThings"; ++g_live; return to; } extern "C" char A96 = 0;
extern "C" Name* __fastcall N97(Name* to) { CHECK(g_asked++ == 97); to->Text = "CAIStateGroup_GameMaster"; ++g_live; return to; } extern "C" char A97 = 0;
extern "C" Name* __fastcall N98(Name* to) { CHECK(g_asked++ == 98); to->Text = "CAIStateGroup_StandStill"; ++g_live; return to; } extern "C" char A98 = 0;
extern "C" Name* __fastcall N99(Name* to) { CHECK(g_asked++ == 99); to->Text = "CAIStateGroup_BalverineWander"; ++g_live; return to; } extern "C" char A99 = 0;
extern "C" Name* __fastcall N100(Name* to) { CHECK(g_asked++ == 100); to->Text = "CAIStateGroup_BalverineCornered"; ++g_live; return to; } extern "C" char A100 = 0;
extern "C" Name* __fastcall N101(Name* to) { CHECK(g_asked++ == 101); to->Text = "CAIStateGroup_BalverineJumpAtFleeingEnemy"; ++g_live; return to; } extern "C" char A101 = 0;
extern "C" Name* __fastcall N102(Name* to) { CHECK(g_asked++ == 102); to->Text = "CAIStateGroup_NymphFloatAround"; ++g_live; return to; } extern "C" char A102 = 0;
extern "C" Name* __fastcall N103(Name* to) { CHECK(g_asked++ == 103); to->Text = "CAIStateGroup_NymphAttack"; ++g_live; return to; } extern "C" char A103 = 0;
extern "C" Name* __fastcall N104(Name* to) { CHECK(g_asked++ == 104); to->Text = "CAIStateGroup_HoverWander"; ++g_live; return to; } extern "C" char A104 = 0;
extern "C" Name* __fastcall N105(Name* to) { CHECK(g_asked++ == 105); to->Text = "CAIStateGroup_HoverWanderAroundThing"; ++g_live; return to; } extern "C" char A105 = 0;
extern "C" Name* __fastcall N106(Name* to) { CHECK(g_asked++ == 106); to->Text = "CAIStateGroup_HoverAttack"; ++g_live; return to; } extern "C" char A106 = 0;
extern "C" Name* __fastcall N107(Name* to) { CHECK(g_asked++ == 107); to->Text = "CAIStateGroup_HoverAttackUnlessTargetIsFleeing"; ++g_live; return to; } extern "C" char A107 = 0;
extern "C" Name* __fastcall N108(Name* to) { CHECK(g_asked++ == 108); to->Text = "CAIStateGroup_HoverKeepInArea"; ++g_live; return to; } extern "C" char A108 = 0;
extern "C" Name* __fastcall N109(Name* to) { CHECK(g_asked++ == 109); to->Text = "CAIStateGroup_HoverAttackArea"; ++g_live; return to; } extern "C" char A109 = 0;
extern "C" Name* __fastcall N110(Name* to) { CHECK(g_asked++ == 110); to->Text = "CAIStateGroup_HoverHornetQueenTakeDamage"; ++g_live; return to; } extern "C" char A110 = 0;
extern "C" Name* __fastcall N111(Name* to) { CHECK(g_asked++ == 111); to->Text = "CAIStateGroup_HoverHornetQueen"; ++g_live; return to; } extern "C" char A111 = 0;
extern "C" Name* __fastcall N112(Name* to) { CHECK(g_asked++ == 112); to->Text = "CAIStateGroup_HoverAllAroundTest"; ++g_live; return to; } extern "C" char A112 = 0;
extern "C" Name* __fastcall N113(Name* to) { CHECK(g_asked++ == 113); to->Text = "CAIStateGroup_EarthTroll"; ++g_live; return to; } extern "C" char A113 = 0;
extern "C" Name* __fastcall N114(Name* to) { CHECK(g_asked++ == 114); to->Text = "CAIStateGroup_RockTroll"; ++g_live; return to; } extern "C" char A114 = 0;
extern "C" Name* __fastcall N115(Name* to) { CHECK(g_asked++ == 115); to->Text = "CAIStateGroup_IceTrollIcicleAttack"; ++g_live; return to; } extern "C" char A115 = 0;
extern "C" Name* __fastcall N116(Name* to) { CHECK(g_asked++ == 116); to->Text = "CAIStateGroup_IceTrollPoundGroundAttack"; ++g_live; return to; } extern "C" char A116 = 0;
extern "C" Name* __fastcall N117(Name* to) { CHECK(g_asked++ == 117); to->Text = "CAIStateGroup_IceTrollIcicleAssault"; ++g_live; return to; } extern "C" char A117 = 0;
extern "C" Name* __fastcall N118(Name* to) { CHECK(g_asked++ == 118); to->Text = "CAIStateGroup_ScorpionKing"; ++g_live; return to; } extern "C" char A118 = 0;
extern "C" Name* __fastcall N119(Name* to) { CHECK(g_asked++ == 119); to->Text = "CAIStateGroup_JackOfBladesStage1"; ++g_live; return to; } extern "C" char A119 = 0;
extern "C" Name* __fastcall N120(Name* to) { CHECK(g_asked++ == 120); to->Text = "CAIStateGroup_JackOfBladesStage2"; ++g_live; return to; } extern "C" char A120 = 0;
extern "C" Name* __fastcall N121(Name* to) { CHECK(g_asked++ == 121); to->Text = "CAIStateGroup_JackOfBladesStage3"; ++g_live; return to; } extern "C" char A121 = 0;
extern "C" Name* __fastcall N122(Name* to) { CHECK(g_asked++ == 122); to->Text = "CAIStateGroup_MazeTeleport"; ++g_live; return to; } extern "C" char A122 = 0;
extern "C" Name* __fastcall N123(Name* to) { CHECK(g_asked++ == 123); to->Text = "CAIStateGroup_MazeRangedCombat"; ++g_live; return to; } extern "C" char A123 = 0;
extern "C" Name* __fastcall N124(Name* to) { CHECK(g_asked++ == 124); to->Text = "CAIStateGroup_MazeDefensiveMeleeCombat"; ++g_live; return to; } extern "C" char A124 = 0;
extern "C" Name* __fastcall N125(Name* to) { CHECK(g_asked++ == 125); to->Text = "CAIStateGroup_MazeShieldedChase"; ++g_live; return to; } extern "C" char A125 = 0;
extern "C" Name* __fastcall N126(Name* to) { CHECK(g_asked++ == 126); to->Text = "CAIStateGroup_MazeTutorialBattle"; ++g_live; return to; } extern "C" char A126 = 0;
extern "C" Name* __fastcall N127(Name* to) { CHECK(g_asked++ == 127); to->Text = "CAIStateGroup_MazeTutorialBattleTeleport"; ++g_live; return to; } extern "C" char A127 = 0;
extern "C" Name* __fastcall N128(Name* to) { CHECK(g_asked++ == 128); to->Text = "CAIStateGroup_MazeTutorialBattleRespondToLightning"; ++g_live; return to; } extern "C" char A128 = 0;
extern "C" Name* __fastcall N129(Name* to) { CHECK(g_asked++ == 129); to->Text = "CAIStateGroup_MazeTutorialBattleUseShield"; ++g_live; return to; } extern "C" char A129 = 0;
extern "C" Name* __fastcall N130(Name* to) { CHECK(g_asked++ == 130); to->Text = "CAIStateGroup_Guildmaster"; ++g_live; return to; } extern "C" char A130 = 0;
extern "C" Name* __fastcall N131(Name* to) { CHECK(g_asked++ == 131); to->Text = "CAIStateGroup_BriarRose"; ++g_live; return to; } extern "C" char A131 = 0;
extern "C" Name* __fastcall N132(Name* to) { CHECK(g_asked++ == 132); to->Text = "CAIStateGroup_BriarRoseWillUse"; ++g_live; return to; } extern "C" char A132 = 0;
extern "C" Name* __fastcall N133(Name* to) { CHECK(g_asked++ == 133); to->Text = "CAIStateGroup_VersusRockTroll"; ++g_live; return to; } extern "C" char A133 = 0;
extern "C" Name* __fastcall N134(Name* to) { CHECK(g_asked++ == 134); to->Text = "CAIStateGroup_VersusScorpionKing"; ++g_live; return to; } extern "C" char A134 = 0;
extern "C" Name* __fastcall N135(Name* to) { CHECK(g_asked++ == 135); to->Text = "CAIStateGroup_CreatureRangedCombat2"; ++g_live; return to; } extern "C" char A135 = 0;
extern "C" Name* __fastcall N136(Name* to) { CHECK(g_asked++ == 136); to->Text = "CAIStateGroup_CreatureTakeCover"; ++g_live; return to; } extern "C" char A136 = 0;
extern "C" Name* __fastcall N137(Name* to) { CHECK(g_asked++ == 137); to->Text = "CAIStateGroup_CreatureAdvanceInCover"; ++g_live; return to; } extern "C" char A137 = 0;
extern "C" Name* __fastcall N138(Name* to) { CHECK(g_asked++ == 138); to->Text = "CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets"; ++g_live; return to; } extern "C" char A138 = 0;
extern "C" Name* __fastcall N139(Name* to) { CHECK(g_asked++ == 139); to->Text = "CAIStateGroup_TestTestTest"; ++g_live; return to; } extern "C" char A139 = 0;
extern "C" Name* __fastcall N140(Name* to) { CHECK(g_asked++ == 140); to->Text = "CAIStateGroup_CreatureGoUnderground"; ++g_live; return to; } extern "C" char A140 = 0;
extern "C" Name* __fastcall N141(Name* to) { CHECK(g_asked++ == 141); to->Text = "CAIStateGroup_CreatureIdleUnderground"; ++g_live; return to; } extern "C" char A141 = 0;
extern "C" Name* __fastcall N142(Name* to) { CHECK(g_asked++ == 142); to->Text = "CAIStateGroup_CreatureSeekEnemyUnderground"; ++g_live; return to; } extern "C" char A142 = 0;
extern "C" Name* __fastcall N143(Name* to) { CHECK(g_asked++ == 143); to->Text = "CAIStateGroup_BeetleToggleHover"; ++g_live; return to; } extern "C" char A143 = 0;
extern "C" Name* __fastcall N144(Name* to) { CHECK(g_asked++ == 144); to->Text = "CAIStateGroup_MinionBehaviourGreetCreature"; ++g_live; return to; } extern "C" char A144 = 0;
extern "C" Name* __fastcall N145(Name* to) { CHECK(g_asked++ == 145); to->Text = "CAIStateGroup_MinionBehaviourSad"; ++g_live; return to; } extern "C" char A145 = 0;
extern "C" Name* __fastcall N146(Name* to) { CHECK(g_asked++ == 146); to->Text = "CAIStateGroup_MinionBehaviourPodiumEmoteNeutral"; ++g_live; return to; } extern "C" char A146 = 0;
extern "C" Name* __fastcall N147(Name* to) { CHECK(g_asked++ == 147); to->Text = "CAIStateGroup_MinionMotherConsoleChild"; ++g_live; return to; } extern "C" char A147 = 0;
extern "C" Name* __fastcall N148(Name* to) { CHECK(g_asked++ == 148); to->Text = "CAIStateGroup_MinionReactToBurglary"; ++g_live; return to; } extern "C" char A148 = 0;
extern "C" Name* __fastcall N149(Name* to) { CHECK(g_asked++ == 149); to->Text = "CAIStateGroup_MinionReactToTrespassing"; ++g_live; return to; } extern "C" char A149 = 0;
extern "C" Name* __fastcall N150(Name* to) { CHECK(g_asked++ == 150); to->Text = "CAIStateGroup_MinionReactToNoise"; ++g_live; return to; } extern "C" char A150 = 0;
extern "C" Name* __fastcall N151(Name* to) { CHECK(g_asked++ == 151); to->Text = "CAIStateGroup_MinionReactToApology"; ++g_live; return to; } extern "C" char A151 = 0;
extern "C" Name* __fastcall N152(Name* to) { CHECK(g_asked++ == 152); to->Text = "CAIStateGroup_MinionReactToCrime"; ++g_live; return to; } extern "C" char A152 = 0;
extern "C" Name* __fastcall N153(Name* to) { CHECK(g_asked++ == 153); to->Text = "CAIStateGroup_MinionReactToCrimeFromSleep"; ++g_live; return to; } extern "C" char A153 = 0;
extern "C" Name* __fastcall N154(Name* to) { CHECK(g_asked++ == 154); to->Text = "CAIStateGroup_MinionLeaveRegion"; ++g_live; return to; } extern "C" char A154 = 0;
extern "C" Name* __fastcall N155(Name* to) { CHECK(g_asked++ == 155); to->Text = "CAIStateGroup_ReactToDeadLeader"; ++g_live; return to; } extern "C" char A155 = 0;
extern "C" Name* __fastcall N156(Name* to) { CHECK(g_asked++ == 156); to->Text = "CAIStateGroup_BoastingCrowdMember"; ++g_live; return to; } extern "C" char A156 = 0;
extern "C" Name* __fastcall N157(Name* to) { CHECK(g_asked++ == 157); to->Text = "CAIStateGroup_OpinionReactionRoot"; ++g_live; return to; } extern "C" char A157 = 0;
extern "C" Name* __fastcall N158(Name* to) { CHECK(g_asked++ == 158); to->Text = "CAIStateGroup_DeedReactionRoot"; ++g_live; return to; } extern "C" char A158 = 0;
extern "C" Name* __fastcall N159(Name* to) { CHECK(g_asked++ == 159); to->Text = "CAIStateGroup_DeedReactionRootFromSleep"; ++g_live; return to; } extern "C" char A159 = 0;
extern "C" Name* __fastcall N160(Name* to) { CHECK(g_asked++ == 160); to->Text = "CAIStateGroup_BanditKingCharge"; ++g_live; return to; } extern "C" char A160 = 0;
extern "C" Name* __fastcall N161(Name* to) { CHECK(g_asked++ == 161); to->Text = "CAIStateGroup_BanditKingLunge"; ++g_live; return to; } extern "C" char A161 = 0;
extern "C" Name* __fastcall N162(Name* to) { CHECK(g_asked++ == 162); to->Text = "CAIStateGroup_BanditKingThrowWeapons"; ++g_live; return to; } extern "C" char A162 = 0;
extern "C" Name* __fastcall N163(Name* to) { CHECK(g_asked++ == 163); to->Text = "CAIStateGroup_JackDragon"; ++g_live; return to; } extern "C" char A163 = 0;
extern "C" Name* __fastcall N164(Name* to) { CHECK(g_asked++ == 164); to->Text = "CAIStateGroup_MinionFollowThing"; ++g_live; return to; } extern "C" char A164 = 0;
extern "C" Name* __fastcall N165(Name* to) { CHECK(g_asked++ == 165); to->Text = "CAIStateGroup_MinionWalkToMarker"; ++g_live; return to; } extern "C" char A165 = 0;
extern "C" Name* __fastcall N166(Name* to) { CHECK(g_asked++ == 166); to->Text = "CAIStateGroup_TavernServer"; ++g_live; return to; } extern "C" char A166 = 0;
extern "C" Name* __fastcall N167(Name* to) { CHECK(g_asked++ == 167); to->Text = "CAIStateGroup_TavernKeeper"; ++g_live; return to; } extern "C" char A167 = 0;
extern "C" Name* __fastcall N168(Name* to) { CHECK(g_asked++ == 168); to->Text = "CAIStateGroup_StealStealableItem"; ++g_live; return to; } extern "C" char A168 = 0;
extern "C" Name* __fastcall N169(Name* to) { CHECK(g_asked++ == 169); to->Text = "CAIStateGroup_RecoverStealableItem"; ++g_live; return to; } extern "C" char A169 = 0;
extern "C" Name* __fastcall N170(Name* to) { CHECK(g_asked++ == 170); to->Text = "CAIStateGroup_CarryCrateAndFollow"; ++g_live; return to; } extern "C" char A170 = 0;
extern "C" Name* __fastcall N171(Name* to) { CHECK(g_asked++ == 171); to->Text = "CAIStateGroup_SleepOnFloor"; ++g_live; return to; } extern "C" char A171 = 0;
extern "C" Name* __fastcall N172(Name* to) { CHECK(g_asked++ == 172); to->Text = "CAIStateGroup_WhisperRetreat"; ++g_live; return to; } extern "C" char A172 = 0;
extern "C" Name* __fastcall N173(Name* to) { CHECK(g_asked++ == 173); to->Text = "CAIStateGroup_WhisperPotionCombat"; ++g_live; return to; } extern "C" char A173 = 0;
extern "C" Name* __fastcall N174(Name* to) { CHECK(g_asked++ == 174); to->Text = "CAIStateGroup_Thunder"; ++g_live; return to; } extern "C" char A174 = 0;
extern "C" Name* __fastcall N175(Name* to) { CHECK(g_asked++ == 175); to->Text = "CAIStateGroup_Freeze"; ++g_live; return to; } extern "C" char A175 = 0;
extern "C" Name* __fastcall N176(Name* to) { CHECK(g_asked++ == 176); to->Text = "CAIStateGroup_Drunk"; ++g_live; return to; } extern "C" char A176 = 0;
extern "C" Name* __fastcall N177(Name* to) { CHECK(g_asked++ == 177); to->Text = "CAIStateGroup_ServeFoodAtHome"; ++g_live; return to; } extern "C" char A177 = 0;
extern "C" Name* __fastcall N178(Name* to) { CHECK(g_asked++ == 178); to->Text = "CAIStateGroup_ServeFoodAtTavern"; ++g_live; return to; } extern "C" char A178 = 0;
extern "C" Name* __fastcall N179(Name* to) { CHECK(g_asked++ == 179); to->Text = "CAIStateGroup_EatAtHome"; ++g_live; return to; } extern "C" char A179 = 0;
extern "C" Name* __fastcall N180(Name* to) { CHECK(g_asked++ == 180); to->Text = "CAIStateGroup_EatAtTavern"; ++g_live; return to; } extern "C" char A180 = 0;
extern "C" Name* __fastcall N181(Name* to) { CHECK(g_asked++ == 181); to->Text = "CAIStateGroup_ScreamerPursueTarget"; ++g_live; return to; } extern "C" char A181 = 0;
extern "C" Name* __fastcall N182(Name* to) { CHECK(g_asked++ == 182); to->Text = "CAIStateGroup_KrakenAttack"; ++g_live; return to; } extern "C" char A182 = 0;
extern "C" Name* __fastcall N183(Name* to) { CHECK(g_asked++ == 183); to->Text = "CAIStateGroup_KrakenTentacleIdle"; ++g_live; return to; } extern "C" char A183 = 0;
extern "C" Name* __fastcall N184(Name* to) { CHECK(g_asked++ == 184); to->Text = "CAIStateGroup_KrakenTentacleRise"; ++g_live; return to; } extern "C" char A184 = 0;
extern "C" Name* __fastcall N185(Name* to) { CHECK(g_asked++ == 185); to->Text = "CAIStateGroup_KrakenTentacleAttack"; ++g_live; return to; } extern "C" char A185 = 0;
extern "C" Name* __fastcall N186(Name* to) { CHECK(g_asked++ == 186); to->Text = "CAIStateGroup_WifeGiveYouGift"; ++g_live; return to; } extern "C" char A186 = 0;
extern "C" Name* __fastcall N187(Name* to) { CHECK(g_asked++ == 187); to->Text = "CAIStateGroup_OpenAndCloseShop"; ++g_live; return to; } extern "C" char A187 = 0;
extern "C" Name* __fastcall N188(Name* to) { CHECK(g_asked++ == 188); to->Text = "CAIStateGroup_ShopkeeperWatchPlayer"; ++g_live; return to; } extern "C" char A188 = 0;
extern "C" Name* __fastcall N189(Name* to) { CHECK(g_asked++ == 189); to->Text = "CAIStateGroup_SetupWares"; ++g_live; return to; } extern "C" char A189 = 0;
extern "C" Name* __fastcall N190(Name* to) { CHECK(g_asked++ == 190); to->Text = "CAIStateGroup_BanditPlayDice"; ++g_live; return to; } extern "C" char A190 = 0;
extern "C" Name* __fastcall N191(Name* to) { CHECK(g_asked++ == 191); to->Text = "CAIStateGroup_BanditPlot"; ++g_live; return to; } extern "C" char A191 = 0;
extern "C" Name* __fastcall N192(Name* to) { CHECK(g_asked++ == 192); to->Text = "CAIStateGroup_MinionGuardGreetPlayer"; ++g_live; return to; } extern "C" char A192 = 0;
extern "C" Name* __fastcall N193(Name* to) { CHECK(g_asked++ == 193); to->Text = "CAIStateGroup_MinionGuardFollowPlayer"; ++g_live; return to; } extern "C" char A193 = 0;
extern "C" Name* __fastcall N194(Name* to) { CHECK(g_asked++ == 194); to->Text = "CAIStateGroup_MinionGuardBribed"; ++g_live; return to; } extern "C" char A194 = 0;
extern "C" Name* __fastcall N195(Name* to) { CHECK(g_asked++ == 195); to->Text = "CAIStateGroup_ApprenticeHero"; ++g_live; return to; } extern "C" char A195 = 0;
extern "C" Name* __fastcall N196(Name* to) { CHECK(g_asked++ == 196); to->Text = "CAIStateGroup_SkillPractice"; ++g_live; return to; } extern "C" char A196 = 0;
extern "C" Name* __fastcall N197(Name* to) { CHECK(g_asked++ == 197); to->Text = "CAIStateGroup_OnHeroPush"; ++g_live; return to; } extern "C" char A197 = 0;
extern "C" Name* __fastcall N198(Name* to) { CHECK(g_asked++ == 198); to->Text = "CAIStateGroup_AvoidRegionExit"; ++g_live; return to; } extern "C" char A198 = 0;
extern "C" Name* __fastcall N199(Name* to) { CHECK(g_asked++ == 199); to->Text = "CAIStateGroup_SummonerLightningAttack"; ++g_live; return to; } extern "C" char A199 = 0;
extern "C" Name* __fastcall N200(Name* to) { CHECK(g_asked++ == 200); to->Text = "CAIStateGroup_SummonerSummon"; ++g_live; return to; } extern "C" char A200 = 0;
extern "C" Name* __fastcall N201(Name* to) { CHECK(g_asked++ == 201); to->Text = "CAIStateGroup_SummonerCharge"; ++g_live; return to; } extern "C" char A201 = 0;
static const struct { const char* Text; const void* Make; } g_want[GROUPS] = {
    { "CAIStateGroup_MinionWander", &A0 },
    { "CAIStateGroup_MinionSleep", &A1 },
    { "CAIStateGroup_GoToBed", &A2 },
    { "CAIStateGroup_MinionWorkInInn", &A3 },
    { "CAIStateGroup_MinionFindPersonalSpace", &A4 },
    { "CAIStateGroup_MinionReactToPlayerInteraction", &A5 },
    { "CAIStateGroup_MinionGuardHeardYellForHelp", &A6 },
    { "CAIStateGroup_MinionGuardReactToPlayerWithWeapon", &A7 },
    { "CAIStateGroup_MinionGuardReactToBodyFoundMessage", &A8 },
    { "CAIStateGroup_BanditSitRoundCampfire", &A9 },
    { "CAIStateGroup_MinionReactToCriminal", &A10 },
    { "CAIStateGroup_MinionGuardReactToCriminal", &A11 },
    { "CAIStateGroup_MinionGuardReactToBribe", &A12 },
    { "CAIStateGroup_PerformAction", &A13 },
    { "CAIStateGroup_MinionFaceHero", &A14 },
    { "CAIStateGroup_MinionPutOutFires", &A15 },
    { "CAIStateGroup_MinionWatchFires", &A16 },
    { "CAIStateGroup_MinionReactToAlert", &A17 },
    { "CAIStateGroup_MinionReactToEnemy", &A18 },
    { "CAIStateGroup_MinionReactToCorpse", &A19 },
    { "CAIStateGroup_MinionReactToUnconsciousPerson", &A20 },
    { "CAIStateGroup_MinionHasInformation", &A21 },
    { "CAIStateGroup_MinionSitOnSeat", &A22 },
    { "CAIStateGroup_MinionSitAtWork", &A23 },
    { "CAIStateGroup_MinionSitAtHome", &A24 },
    { "CAIStateGroup_MinionSitAtInn", &A25 },
    { "CAIStateGroup_MinionSitAtSchool", &A26 },
    { "CAIStateGroup_MinionSitOutside", &A27 },
    { "CAIStateGroup_MinionListenToStory", &A28 },
    { "CAIStateGroup_SitRoundCampfire", &A29 },
    { "CAIStateGroup_MinionCuriosity", &A30 },
    { "CAIStateGroup_MinionGossip", &A31 },
    { "CAIStateGroup_BanditGossip", &A32 },
    { "CAIStateGroup_MinionMotherProtectFamily", &A33 },
    { "CAIStateGroup_MinionKidAnnoy", &A34 },
    { "CAIStateGroup_MinionKidGroupTag", &A35 },
    { "CAIStateGroup_MinionKidCalledToMother", &A36 },
    { "CAIStateGroup_CreatureFindCover", &A37 },
    { "CAIStateGroup_ChickenPanic", &A38 },
    { "CAIStateGroup_ChickenBeg", &A39 },
    { "CAIStateGroup_FireflyWander", &A40 },
    { "CAIStateGroup_ButterflyWander", &A41 },
    { "CAIStateGroup_SmallBirdWander", &A42 },
    { "CAIStateGroup_BirdFlyToFood", &A43 },
    { "CAIStateGroup_BirdGroundWander", &A44 },
    { "CAIStateGroup_BirdStartled", &A45 },
    { "CAIStateGroup_Guard", &A46 },
    { "CAIStateGroup_Wander", &A47 },
    { "CAIStateGroup_ChickenWander", &A48 },
    { "CAIStateGroup_WanderAroundInitialPos", &A49 },
    { "CAIStateGroup_MeleeCombatNearby", &A50 },
    { "CAIStateGroup_MeleeCombatNearby2", &A51 },
    { "CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose", &A52 },
    { "CAIStateGroup_NonVillageGuardPatrol", &A53 },
    { "CAIStateGroup_SeekEnemy", &A54 },
    { "CAIStateGroup_SeekScriptTarget", &A55 },
    { "CAIStateGroup_StealthSeekEnemy", &A56 },
    { "CAIStateGroup_RangedCombatUsePreferredFirePoint", &A57 },
    { "CAIStateGroup_CreatureRangedCombatUseWillShield", &A58 },
    { "CAIStateGroup_VillageTaskTorch", &A59 },
    { "CAIStateGroup_VillageTaskPatrol", &A60 },
    { "CAIStateGroup_VillageTaskSecuritySweep", &A61 },
    { "CAIStateGroup_VillageTaskPickCrops", &A62 },
    { "CAIStateGroup_VillageTaskHorn", &A63 },
    { "CAIStateGroup_KidWanderNearKids", &A64 },
    { "CAIStateGroup_KidWatchHopscotch", &A65 },
    { "CAIStateGroup_KidPlayHopscotch", &A66 },
    { "CAIStateGroup_KidHurtSelfRunToMother", &A67 },
    { "CAIStateGroup_KidReactToBlockage", &A68 },
    { "CAIStateGroup_IdleAtHome", &A69 },
    { "CAIStateGroup_WorkAtSchool", &A70 },
    { "CAIStateGroup_TellStory", &A71 },
    { "CAIStateGroup_WorkInWarehouse", &A72 },
    { "CAIStateGroup_WorkSawingWood", &A73 },
    { "CAIStateGroup_WorkHammerAnvil", &A74 },
    { "CAIStateGroup_ThrowLogsOnFire", &A75 },
    { "CAIStateGroup_StayNearSchool", &A76 },
    { "CAIStateGroup_CleanHouse", &A77 },
    { "CAIStateGroup_CleanWork", &A78 },
    { "CAIStateGroup_SitForMeal", &A79 },
    { "CAIStateGroup_PrepareMeal", &A80 },
    { "CAIStateGroup_GazeAtHome", &A81 },
    { "CAIStateGroup_GazeAtWork", &A82 },
    { "CAIStateGroup_GazeOutside", &A83 },
    { "CAIStateGroup_WanderAroundShops", &A84 },
    { "CAIStateGroup_StayNearFoodHall", &A85 },
    { "CAIStateGroup_GoToPub", &A86 },
    { "CAIStateGroup_SitInPub", &A87 },
    { "CAIStateGroup_LightHomeCandle", &A88 },
    { "CAIStateGroup_LightWorkCandle", &A89 },
    { "CAIStateGroup_SeekPerceivedThing", &A90 },
    { "CAIStateGroup_FollowPlayer", &A91 },
    { "CAIStateGroup_MinionHawkingFromStall", &A92 },
    { "CAIStateGroup_BuyFromSeller", &A93 },
    { "CAIStateGroup_SellToBuyer", &A94 },
    { "CAIStateGroup_HandyMan", &A95 },
    { "CAIStateGroup_LookAtInterestingThings", &A96 },
    { "CAIStateGroup_GameMaster", &A97 },
    { "CAIStateGroup_StandStill", &A98 },
    { "CAIStateGroup_BalverineWander", &A99 },
    { "CAIStateGroup_BalverineCornered", &A100 },
    { "CAIStateGroup_BalverineJumpAtFleeingEnemy", &A101 },
    { "CAIStateGroup_NymphFloatAround", &A102 },
    { "CAIStateGroup_NymphAttack", &A103 },
    { "CAIStateGroup_HoverWander", &A104 },
    { "CAIStateGroup_HoverWanderAroundThing", &A105 },
    { "CAIStateGroup_HoverAttack", &A106 },
    { "CAIStateGroup_HoverAttackUnlessTargetIsFleeing", &A107 },
    { "CAIStateGroup_HoverKeepInArea", &A108 },
    { "CAIStateGroup_HoverAttackArea", &A109 },
    { "CAIStateGroup_HoverHornetQueenTakeDamage", &A110 },
    { "CAIStateGroup_HoverHornetQueen", &A111 },
    { "CAIStateGroup_HoverAllAroundTest", &A112 },
    { "CAIStateGroup_EarthTroll", &A113 },
    { "CAIStateGroup_RockTroll", &A114 },
    { "CAIStateGroup_IceTrollIcicleAttack", &A115 },
    { "CAIStateGroup_IceTrollPoundGroundAttack", &A116 },
    { "CAIStateGroup_IceTrollIcicleAssault", &A117 },
    { "CAIStateGroup_ScorpionKing", &A118 },
    { "CAIStateGroup_JackOfBladesStage1", &A119 },
    { "CAIStateGroup_JackOfBladesStage2", &A120 },
    { "CAIStateGroup_JackOfBladesStage3", &A121 },
    { "CAIStateGroup_MazeTeleport", &A122 },
    { "CAIStateGroup_MazeRangedCombat", &A123 },
    { "CAIStateGroup_MazeDefensiveMeleeCombat", &A124 },
    { "CAIStateGroup_MazeShieldedChase", &A125 },
    { "CAIStateGroup_MazeTutorialBattle", &A126 },
    { "CAIStateGroup_MazeTutorialBattleTeleport", &A127 },
    { "CAIStateGroup_MazeTutorialBattleRespondToLightning", &A128 },
    { "CAIStateGroup_MazeTutorialBattleUseShield", &A129 },
    { "CAIStateGroup_Guildmaster", &A130 },
    { "CAIStateGroup_BriarRose", &A131 },
    { "CAIStateGroup_BriarRoseWillUse", &A132 },
    { "CAIStateGroup_VersusRockTroll", &A133 },
    { "CAIStateGroup_VersusScorpionKing", &A134 },
    { "CAIStateGroup_CreatureRangedCombat2", &A135 },
    { "CAIStateGroup_CreatureTakeCover", &A136 },
    { "CAIStateGroup_CreatureAdvanceInCover", &A137 },
    { "CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets", &A138 },
    { "CAIStateGroup_TestTestTest", &A139 },
    { "CAIStateGroup_CreatureGoUnderground", &A140 },
    { "CAIStateGroup_CreatureIdleUnderground", &A141 },
    { "CAIStateGroup_CreatureSeekEnemyUnderground", &A142 },
    { "CAIStateGroup_BeetleToggleHover", &A143 },
    { "CAIStateGroup_MinionBehaviourGreetCreature", &A144 },
    { "CAIStateGroup_MinionBehaviourSad", &A145 },
    { "CAIStateGroup_MinionBehaviourPodiumEmoteNeutral", &A146 },
    { "CAIStateGroup_MinionMotherConsoleChild", &A147 },
    { "CAIStateGroup_MinionReactToBurglary", &A148 },
    { "CAIStateGroup_MinionReactToTrespassing", &A149 },
    { "CAIStateGroup_MinionReactToNoise", &A150 },
    { "CAIStateGroup_MinionReactToApology", &A151 },
    { "CAIStateGroup_MinionReactToCrime", &A152 },
    { "CAIStateGroup_MinionReactToCrimeFromSleep", &A153 },
    { "CAIStateGroup_MinionLeaveRegion", &A154 },
    { "CAIStateGroup_ReactToDeadLeader", &A155 },
    { "CAIStateGroup_BoastingCrowdMember", &A156 },
    { "CAIStateGroup_OpinionReactionRoot", &A157 },
    { "CAIStateGroup_DeedReactionRoot", &A158 },
    { "CAIStateGroup_DeedReactionRootFromSleep", &A159 },
    { "CAIStateGroup_BanditKingCharge", &A160 },
    { "CAIStateGroup_BanditKingLunge", &A161 },
    { "CAIStateGroup_BanditKingThrowWeapons", &A162 },
    { "CAIStateGroup_JackDragon", &A163 },
    { "CAIStateGroup_MinionFollowThing", &A164 },
    { "CAIStateGroup_MinionWalkToMarker", &A165 },
    { "CAIStateGroup_TavernServer", &A166 },
    { "CAIStateGroup_TavernKeeper", &A167 },
    { "CAIStateGroup_StealStealableItem", &A168 },
    { "CAIStateGroup_RecoverStealableItem", &A169 },
    { "CAIStateGroup_CarryCrateAndFollow", &A170 },
    { "CAIStateGroup_SleepOnFloor", &A171 },
    { "CAIStateGroup_WhisperRetreat", &A172 },
    { "CAIStateGroup_WhisperPotionCombat", &A173 },
    { "CAIStateGroup_Thunder", &A174 },
    { "CAIStateGroup_Freeze", &A175 },
    { "CAIStateGroup_Drunk", &A176 },
    { "CAIStateGroup_ServeFoodAtHome", &A177 },
    { "CAIStateGroup_ServeFoodAtTavern", &A178 },
    { "CAIStateGroup_EatAtHome", &A179 },
    { "CAIStateGroup_EatAtTavern", &A180 },
    { "CAIStateGroup_ScreamerPursueTarget", &A181 },
    { "CAIStateGroup_KrakenAttack", &A182 },
    { "CAIStateGroup_KrakenTentacleIdle", &A183 },
    { "CAIStateGroup_KrakenTentacleRise", &A184 },
    { "CAIStateGroup_KrakenTentacleAttack", &A185 },
    { "CAIStateGroup_WifeGiveYouGift", &A186 },
    { "CAIStateGroup_OpenAndCloseShop", &A187 },
    { "CAIStateGroup_ShopkeeperWatchPlayer", &A188 },
    { "CAIStateGroup_SetupWares", &A189 },
    { "CAIStateGroup_BanditPlayDice", &A190 },
    { "CAIStateGroup_BanditPlot", &A191 },
    { "CAIStateGroup_MinionGuardGreetPlayer", &A192 },
    { "CAIStateGroup_MinionGuardFollowPlayer", &A193 },
    { "CAIStateGroup_MinionGuardBribed", &A194 },
    { "CAIStateGroup_ApprenticeHero", &A195 },
    { "CAIStateGroup_SkillPractice", &A196 },
    { "CAIStateGroup_OnHeroPush", &A197 },
    { "CAIStateGroup_AvoidRegionExit", &A198 },
    { "CAIStateGroup_SummonerLightningAttack", &A199 },
    { "CAIStateGroup_SummonerSummon", &A200 },
    { "CAIStateGroup_SummonerCharge", &A201 },
};
extern "C" Info* __fastcall InfoMake(Info* self, int, Name name, const void* make) { self->Text = name; self->Make = make; return self; }                       // the argument's string goes on in the entry
extern "C" Name* __fastcall NameMake(Name* self, int, const char* text, long length) { CHECK(text[0] == 0 && length == -1 && g_asked == GROUPS); self->Text = text; ++g_live; return self; }
extern "C" Name* __fastcall NameCopy(Name* self, int, const Name* other) { CHECK((char*)self >= (char*)Table && (char*)self < (char*)(Table + 203) && ((char*)self - (char*)Table) % 8 == 0); self->Text = other->Text; ++g_live; return self; }
extern "C" void __fastcall NameGone(Name* self, int) { if (g_in_main) { CHECK(g_gone < 203 && self == &Table[202 - g_gone].Text); ++g_gone; } else CHECK(!((char*)self >= (char*)Table && (char*)self < (char*)(Table + 203))); CHECK(self->Text != 0); self->Text = 0; --g_live; }
#pragma comment(linker, "/alternatename:_Table=?StateGroupInfo@CAIBrain@@0QBVCAIStateGroupInfo@@B")
#pragma comment(linker, "/alternatename:??0CAIStateGroupInfo@@QAE@VCCharString@@P6IPAVCAIStateGroupBase@@XZ@Z=@InfoMake@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NameMake@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@NameCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@NameGone@8")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionWander@@SI?AVCCharString@@XZ=@N0@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionWander@@SIPAVCAIStateGroupBase@@XZ=_A0")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionSleep@@SI?AVCCharString@@XZ=@N1@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionSleep@@SIPAVCAIStateGroupBase@@XZ=_A1")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_GoToBed@@SI?AVCCharString@@XZ=@N2@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_GoToBed@@SIPAVCAIStateGroupBase@@XZ=_A2")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionWorkInInn@@SI?AVCCharString@@XZ=@N3@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionWorkInInn@@SIPAVCAIStateGroupBase@@XZ=_A3")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionFindPersonalSpace@@SI?AVCCharString@@XZ=@N4@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionFindPersonalSpace@@SIPAVCAIStateGroupBase@@XZ=_A4")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToPlayerInteraction@@SI?AVCCharString@@XZ=@N5@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToPlayerInteraction@@SIPAVCAIStateGroupBase@@XZ=_A5")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardHeardYellForHelp@@SI?AVCCharString@@XZ=@N6@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardHeardYellForHelp@@SIPAVCAIStateGroupBase@@XZ=_A6")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@SI?AVCCharString@@XZ=@N7@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@SIPAVCAIStateGroupBase@@XZ=_A7")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardReactToBodyFoundMessage@@SI?AVCCharString@@XZ=@N8@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardReactToBodyFoundMessage@@SIPAVCAIStateGroupBase@@XZ=_A8")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BanditSitRoundCampfire@@SI?AVCCharString@@XZ=@N9@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BanditSitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ=_A9")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToCriminal@@SI?AVCCharString@@XZ=@N10@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToCriminal@@SIPAVCAIStateGroupBase@@XZ=_A10")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardReactToCriminal@@SI?AVCCharString@@XZ=@N11@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardReactToCriminal@@SIPAVCAIStateGroupBase@@XZ=_A11")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardReactToBribe@@SI?AVCCharString@@XZ=@N12@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardReactToBribe@@SIPAVCAIStateGroupBase@@XZ=_A12")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_PerformAction@@SI?AVCCharString@@XZ=@N13@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_PerformAction@@SIPAVCAIStateGroupBase@@XZ=_A13")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionFaceHero@@SI?AVCCharString@@XZ=@N14@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionFaceHero@@SIPAVCAIStateGroupBase@@XZ=_A14")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionPutOutFires@@SI?AVCCharString@@XZ=@N15@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionPutOutFires@@SIPAVCAIStateGroupBase@@XZ=_A15")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionWatchFires@@SI?AVCCharString@@XZ=@N16@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionWatchFires@@SIPAVCAIStateGroupBase@@XZ=_A16")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToAlert@@SI?AVCCharString@@XZ=@N17@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToAlert@@SIPAVCAIStateGroupBase@@XZ=_A17")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToEnemy@@SI?AVCCharString@@XZ=@N18@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToEnemy@@SIPAVCAIStateGroupBase@@XZ=_A18")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToCorpse@@SI?AVCCharString@@XZ=@N19@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToCorpse@@SIPAVCAIStateGroupBase@@XZ=_A19")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToUnconsciousPerson@@SI?AVCCharString@@XZ=@N20@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToUnconsciousPerson@@SIPAVCAIStateGroupBase@@XZ=_A20")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionHasInformation@@SI?AVCCharString@@XZ=@N21@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionHasInformation@@SIPAVCAIStateGroupBase@@XZ=_A21")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionSitOnSeat@@SI?AVCCharString@@XZ=@N22@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionSitOnSeat@@SIPAVCAIStateGroupBase@@XZ=_A22")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionSitAtWork@@SI?AVCCharString@@XZ=@N23@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionSitAtWork@@SIPAVCAIStateGroupBase@@XZ=_A23")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionSitAtHome@@SI?AVCCharString@@XZ=@N24@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionSitAtHome@@SIPAVCAIStateGroupBase@@XZ=_A24")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionSitAtInn@@SI?AVCCharString@@XZ=@N25@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionSitAtInn@@SIPAVCAIStateGroupBase@@XZ=_A25")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionSitAtSchool@@SI?AVCCharString@@XZ=@N26@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionSitAtSchool@@SIPAVCAIStateGroupBase@@XZ=_A26")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionSitOutside@@SI?AVCCharString@@XZ=@N27@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionSitOutside@@SIPAVCAIStateGroupBase@@XZ=_A27")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionListenToStory@@SI?AVCCharString@@XZ=@N28@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionListenToStory@@SIPAVCAIStateGroupBase@@XZ=_A28")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SitRoundCampfire@@SI?AVCCharString@@XZ=@N29@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ=_A29")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionCuriosity@@SI?AVCCharString@@XZ=@N30@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionCuriosity@@SIPAVCAIStateGroupBase@@XZ=_A30")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGossip@@SI?AVCCharString@@XZ=@N31@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGossip@@SIPAVCAIStateGroupBase@@XZ=_A31")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BanditGossip@@SI?AVCCharString@@XZ=@N32@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BanditGossip@@SIPAVCAIStateGroupBase@@XZ=_A32")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionMotherProtectFamily@@SI?AVCCharString@@XZ=@N33@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionMotherProtectFamily@@SIPAVCAIStateGroupBase@@XZ=_A33")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionKidAnnoy@@SI?AVCCharString@@XZ=@N34@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionKidAnnoy@@SIPAVCAIStateGroupBase@@XZ=_A34")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionKidGroupTag@@SI?AVCCharString@@XZ=@N35@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionKidGroupTag@@SIPAVCAIStateGroupBase@@XZ=_A35")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionKidCalledToMother@@SI?AVCCharString@@XZ=@N36@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionKidCalledToMother@@SIPAVCAIStateGroupBase@@XZ=_A36")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureFindCover@@SI?AVCCharString@@XZ=@N37@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureFindCover@@SIPAVCAIStateGroupBase@@XZ=_A37")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ChickenPanic@@SI?AVCCharString@@XZ=@N38@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ChickenPanic@@SIPAVCAIStateGroupBase@@XZ=_A38")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ChickenBeg@@SI?AVCCharString@@XZ=@N39@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ChickenBeg@@SIPAVCAIStateGroupBase@@XZ=_A39")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_FireflyWander@@SI?AVCCharString@@XZ=@N40@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_FireflyWander@@SIPAVCAIStateGroupBase@@XZ=_A40")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ButterflyWander@@SI?AVCCharString@@XZ=@N41@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ButterflyWander@@SIPAVCAIStateGroupBase@@XZ=_A41")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SmallBirdWander@@SI?AVCCharString@@XZ=@N42@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SmallBirdWander@@SIPAVCAIStateGroupBase@@XZ=_A42")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BirdFlyToFood@@SI?AVCCharString@@XZ=@N43@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BirdFlyToFood@@SIPAVCAIStateGroupBase@@XZ=_A43")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BirdGroundWander@@SI?AVCCharString@@XZ=@N44@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BirdGroundWander@@SIPAVCAIStateGroupBase@@XZ=_A44")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BirdStartled@@SI?AVCCharString@@XZ=@N45@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BirdStartled@@SIPAVCAIStateGroupBase@@XZ=_A45")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_Guard@@SI?AVCCharString@@XZ=@N46@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_Guard@@SIPAVCAIStateGroupBase@@XZ=_A46")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_Wander@@SI?AVCCharString@@XZ=@N47@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_Wander@@SIPAVCAIStateGroupBase@@XZ=_A47")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ChickenWander@@SI?AVCCharString@@XZ=@N48@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ChickenWander@@SIPAVCAIStateGroupBase@@XZ=_A48")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WanderAroundInitialPos@@SI?AVCCharString@@XZ=@N49@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WanderAroundInitialPos@@SIPAVCAIStateGroupBase@@XZ=_A49")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MeleeCombatNearby@@SI?AVCCharString@@XZ=@N50@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MeleeCombatNearby@@SIPAVCAIStateGroupBase@@XZ=_A50")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MeleeCombatNearby2@@SI?AVCCharString@@XZ=@N51@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MeleeCombatNearby2@@SIPAVCAIStateGroupBase@@XZ=_A51")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@SI?AVCCharString@@XZ=@N52@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@SIPAVCAIStateGroupBase@@XZ=_A52")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_NonVillageGuardPatrol@@SI?AVCCharString@@XZ=@N53@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_NonVillageGuardPatrol@@SIPAVCAIStateGroupBase@@XZ=_A53")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SeekEnemy@@SI?AVCCharString@@XZ=@N54@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SeekEnemy@@SIPAVCAIStateGroupBase@@XZ=_A54")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SeekScriptTarget@@SI?AVCCharString@@XZ=@N55@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SeekScriptTarget@@SIPAVCAIStateGroupBase@@XZ=_A55")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_StealthSeekEnemy@@SI?AVCCharString@@XZ=@N56@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_StealthSeekEnemy@@SIPAVCAIStateGroupBase@@XZ=_A56")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_RangedCombatUsePreferredFirePoint@@SI?AVCCharString@@XZ=@N57@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_RangedCombatUsePreferredFirePoint@@SIPAVCAIStateGroupBase@@XZ=_A57")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureRangedCombatUseWillShield@@SI?AVCCharString@@XZ=@N58@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureRangedCombatUseWillShield@@SIPAVCAIStateGroupBase@@XZ=_A58")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_VillageTaskTorch@@SI?AVCCharString@@XZ=@N59@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_VillageTaskTorch@@SIPAVCAIStateGroupBase@@XZ=_A59")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_VillageTaskPatrol@@SI?AVCCharString@@XZ=@N60@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_VillageTaskPatrol@@SIPAVCAIStateGroupBase@@XZ=_A60")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_VillageTaskSecuritySweep@@SI?AVCCharString@@XZ=@N61@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_VillageTaskSecuritySweep@@SIPAVCAIStateGroupBase@@XZ=_A61")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_VillageTaskPickCrops@@SI?AVCCharString@@XZ=@N62@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_VillageTaskPickCrops@@SIPAVCAIStateGroupBase@@XZ=_A62")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_VillageTaskHorn@@SI?AVCCharString@@XZ=@N63@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_VillageTaskHorn@@SIPAVCAIStateGroupBase@@XZ=_A63")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KidWanderNearKids@@SI?AVCCharString@@XZ=@N64@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KidWanderNearKids@@SIPAVCAIStateGroupBase@@XZ=_A64")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KidWatchHopscotch@@SI?AVCCharString@@XZ=@N65@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KidWatchHopscotch@@SIPAVCAIStateGroupBase@@XZ=_A65")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KidPlayHopscotch@@SI?AVCCharString@@XZ=@N66@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KidPlayHopscotch@@SIPAVCAIStateGroupBase@@XZ=_A66")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KidHurtSelfRunToMother@@SI?AVCCharString@@XZ=@N67@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KidHurtSelfRunToMother@@SIPAVCAIStateGroupBase@@XZ=_A67")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KidReactToBlockage@@SI?AVCCharString@@XZ=@N68@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KidReactToBlockage@@SIPAVCAIStateGroupBase@@XZ=_A68")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_IdleAtHome@@SI?AVCCharString@@XZ=@N69@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_IdleAtHome@@SIPAVCAIStateGroupBase@@XZ=_A69")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WorkAtSchool@@SI?AVCCharString@@XZ=@N70@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WorkAtSchool@@SIPAVCAIStateGroupBase@@XZ=_A70")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_TellStory@@SI?AVCCharString@@XZ=@N71@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_TellStory@@SIPAVCAIStateGroupBase@@XZ=_A71")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WorkInWarehouse@@SI?AVCCharString@@XZ=@N72@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WorkInWarehouse@@SIPAVCAIStateGroupBase@@XZ=_A72")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WorkSawingWood@@SI?AVCCharString@@XZ=@N73@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WorkSawingWood@@SIPAVCAIStateGroupBase@@XZ=_A73")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WorkHammerAnvil@@SI?AVCCharString@@XZ=@N74@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WorkHammerAnvil@@SIPAVCAIStateGroupBase@@XZ=_A74")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ThrowLogsOnFire@@SI?AVCCharString@@XZ=@N75@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ThrowLogsOnFire@@SIPAVCAIStateGroupBase@@XZ=_A75")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_StayNearSchool@@SI?AVCCharString@@XZ=@N76@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_StayNearSchool@@SIPAVCAIStateGroupBase@@XZ=_A76")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CleanHouse@@SI?AVCCharString@@XZ=@N77@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CleanHouse@@SIPAVCAIStateGroupBase@@XZ=_A77")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CleanWork@@SI?AVCCharString@@XZ=@N78@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CleanWork@@SIPAVCAIStateGroupBase@@XZ=_A78")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SitForMeal@@SI?AVCCharString@@XZ=@N79@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SitForMeal@@SIPAVCAIStateGroupBase@@XZ=_A79")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_PrepareMeal@@SI?AVCCharString@@XZ=@N80@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_PrepareMeal@@SIPAVCAIStateGroupBase@@XZ=_A80")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_GazeAtHome@@SI?AVCCharString@@XZ=@N81@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_GazeAtHome@@SIPAVCAIStateGroupBase@@XZ=_A81")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_GazeAtWork@@SI?AVCCharString@@XZ=@N82@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_GazeAtWork@@SIPAVCAIStateGroupBase@@XZ=_A82")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_GazeOutside@@SI?AVCCharString@@XZ=@N83@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_GazeOutside@@SIPAVCAIStateGroupBase@@XZ=_A83")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WanderAroundShops@@SI?AVCCharString@@XZ=@N84@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WanderAroundShops@@SIPAVCAIStateGroupBase@@XZ=_A84")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_StayNearFoodHall@@SI?AVCCharString@@XZ=@N85@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_StayNearFoodHall@@SIPAVCAIStateGroupBase@@XZ=_A85")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_GoToPub@@SI?AVCCharString@@XZ=@N86@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_GoToPub@@SIPAVCAIStateGroupBase@@XZ=_A86")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SitInPub@@SI?AVCCharString@@XZ=@N87@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SitInPub@@SIPAVCAIStateGroupBase@@XZ=_A87")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_LightHomeCandle@@SI?AVCCharString@@XZ=@N88@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_LightHomeCandle@@SIPAVCAIStateGroupBase@@XZ=_A88")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_LightWorkCandle@@SI?AVCCharString@@XZ=@N89@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_LightWorkCandle@@SIPAVCAIStateGroupBase@@XZ=_A89")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SeekPerceivedThing@@SI?AVCCharString@@XZ=@N90@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SeekPerceivedThing@@SIPAVCAIStateGroupBase@@XZ=_A90")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_FollowPlayer@@SI?AVCCharString@@XZ=@N91@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_FollowPlayer@@SIPAVCAIStateGroupBase@@XZ=_A91")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionHawkingFromStall@@SI?AVCCharString@@XZ=@N92@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionHawkingFromStall@@SIPAVCAIStateGroupBase@@XZ=_A92")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BuyFromSeller@@SI?AVCCharString@@XZ=@N93@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BuyFromSeller@@SIPAVCAIStateGroupBase@@XZ=_A93")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SellToBuyer@@SI?AVCCharString@@XZ=@N94@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SellToBuyer@@SIPAVCAIStateGroupBase@@XZ=_A94")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HandyMan@@SI?AVCCharString@@XZ=@N95@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HandyMan@@SIPAVCAIStateGroupBase@@XZ=_A95")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_LookAtInterestingThings@@SI?AVCCharString@@XZ=@N96@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_LookAtInterestingThings@@SIPAVCAIStateGroupBase@@XZ=_A96")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_GameMaster@@SI?AVCCharString@@XZ=@N97@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_GameMaster@@SIPAVCAIStateGroupBase@@XZ=_A97")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_StandStill@@SI?AVCCharString@@XZ=@N98@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_StandStill@@SIPAVCAIStateGroupBase@@XZ=_A98")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BalverineWander@@SI?AVCCharString@@XZ=@N99@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BalverineWander@@SIPAVCAIStateGroupBase@@XZ=_A99")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BalverineCornered@@SI?AVCCharString@@XZ=@N100@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BalverineCornered@@SIPAVCAIStateGroupBase@@XZ=_A100")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BalverineJumpAtFleeingEnemy@@SI?AVCCharString@@XZ=@N101@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BalverineJumpAtFleeingEnemy@@SIPAVCAIStateGroupBase@@XZ=_A101")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_NymphFloatAround@@SI?AVCCharString@@XZ=@N102@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_NymphFloatAround@@SIPAVCAIStateGroupBase@@XZ=_A102")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_NymphAttack@@SI?AVCCharString@@XZ=@N103@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_NymphAttack@@SIPAVCAIStateGroupBase@@XZ=_A103")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverWander@@SI?AVCCharString@@XZ=@N104@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverWander@@SIPAVCAIStateGroupBase@@XZ=_A104")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverWanderAroundThing@@SI?AVCCharString@@XZ=@N105@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverWanderAroundThing@@SIPAVCAIStateGroupBase@@XZ=_A105")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverAttack@@SI?AVCCharString@@XZ=@N106@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverAttack@@SIPAVCAIStateGroupBase@@XZ=_A106")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@SI?AVCCharString@@XZ=@N107@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@SIPAVCAIStateGroupBase@@XZ=_A107")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverKeepInArea@@SI?AVCCharString@@XZ=@N108@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverKeepInArea@@SIPAVCAIStateGroupBase@@XZ=_A108")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverAttackArea@@SI?AVCCharString@@XZ=@N109@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverAttackArea@@SIPAVCAIStateGroupBase@@XZ=_A109")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverHornetQueenTakeDamage@@SI?AVCCharString@@XZ=@N110@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverHornetQueenTakeDamage@@SIPAVCAIStateGroupBase@@XZ=_A110")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverHornetQueen@@SI?AVCCharString@@XZ=@N111@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverHornetQueen@@SIPAVCAIStateGroupBase@@XZ=_A111")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_HoverAllAroundTest@@SI?AVCCharString@@XZ=@N112@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_HoverAllAroundTest@@SIPAVCAIStateGroupBase@@XZ=_A112")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_EarthTroll@@SI?AVCCharString@@XZ=@N113@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_EarthTroll@@SIPAVCAIStateGroupBase@@XZ=_A113")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_RockTroll@@SI?AVCCharString@@XZ=@N114@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_RockTroll@@SIPAVCAIStateGroupBase@@XZ=_A114")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_IceTrollIcicleAttack@@SI?AVCCharString@@XZ=@N115@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_IceTrollIcicleAttack@@SIPAVCAIStateGroupBase@@XZ=_A115")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_IceTrollPoundGroundAttack@@SI?AVCCharString@@XZ=@N116@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_IceTrollPoundGroundAttack@@SIPAVCAIStateGroupBase@@XZ=_A116")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_IceTrollIcicleAssault@@SI?AVCCharString@@XZ=@N117@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_IceTrollIcicleAssault@@SIPAVCAIStateGroupBase@@XZ=_A117")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ScorpionKing@@SI?AVCCharString@@XZ=@N118@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ScorpionKing@@SIPAVCAIStateGroupBase@@XZ=_A118")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_JackOfBladesStage1@@SI?AVCCharString@@XZ=@N119@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_JackOfBladesStage1@@SIPAVCAIStateGroupBase@@XZ=_A119")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_JackOfBladesStage2@@SI?AVCCharString@@XZ=@N120@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_JackOfBladesStage2@@SIPAVCAIStateGroupBase@@XZ=_A120")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_JackOfBladesStage3@@SI?AVCCharString@@XZ=@N121@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_JackOfBladesStage3@@SIPAVCAIStateGroupBase@@XZ=_A121")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeTeleport@@SI?AVCCharString@@XZ=@N122@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeTeleport@@SIPAVCAIStateGroupBase@@XZ=_A122")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeRangedCombat@@SI?AVCCharString@@XZ=@N123@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeRangedCombat@@SIPAVCAIStateGroupBase@@XZ=_A123")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeDefensiveMeleeCombat@@SI?AVCCharString@@XZ=@N124@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeDefensiveMeleeCombat@@SIPAVCAIStateGroupBase@@XZ=_A124")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeShieldedChase@@SI?AVCCharString@@XZ=@N125@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeShieldedChase@@SIPAVCAIStateGroupBase@@XZ=_A125")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeTutorialBattle@@SI?AVCCharString@@XZ=@N126@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeTutorialBattle@@SIPAVCAIStateGroupBase@@XZ=_A126")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeTutorialBattleTeleport@@SI?AVCCharString@@XZ=@N127@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeTutorialBattleTeleport@@SIPAVCAIStateGroupBase@@XZ=_A127")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeTutorialBattleRespondToLightning@@SI?AVCCharString@@XZ=@N128@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeTutorialBattleRespondToLightning@@SIPAVCAIStateGroupBase@@XZ=_A128")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MazeTutorialBattleUseShield@@SI?AVCCharString@@XZ=@N129@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MazeTutorialBattleUseShield@@SIPAVCAIStateGroupBase@@XZ=_A129")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_Guildmaster@@SI?AVCCharString@@XZ=@N130@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_Guildmaster@@SIPAVCAIStateGroupBase@@XZ=_A130")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BriarRose@@SI?AVCCharString@@XZ=@N131@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BriarRose@@SIPAVCAIStateGroupBase@@XZ=_A131")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BriarRoseWillUse@@SI?AVCCharString@@XZ=@N132@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BriarRoseWillUse@@SIPAVCAIStateGroupBase@@XZ=_A132")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_VersusRockTroll@@SI?AVCCharString@@XZ=@N133@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_VersusRockTroll@@SIPAVCAIStateGroupBase@@XZ=_A133")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_VersusScorpionKing@@SI?AVCCharString@@XZ=@N134@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_VersusScorpionKing@@SIPAVCAIStateGroupBase@@XZ=_A134")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureRangedCombat2@@SI?AVCCharString@@XZ=@N135@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureRangedCombat2@@SIPAVCAIStateGroupBase@@XZ=_A135")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureTakeCover@@SI?AVCCharString@@XZ=@N136@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureTakeCover@@SIPAVCAIStateGroupBase@@XZ=_A136")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureAdvanceInCover@@SI?AVCCharString@@XZ=@N137@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureAdvanceInCover@@SIPAVCAIStateGroupBase@@XZ=_A137")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets@@SI?AVCCharString@@XZ=@N138@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets@@SIPAVCAIStateGroupBase@@XZ=_A138")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_TestTestTest@@SI?AVCCharString@@XZ=@N139@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_TestTestTest@@SIPAVCAIStateGroupBase@@XZ=_A139")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureGoUnderground@@SI?AVCCharString@@XZ=@N140@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureGoUnderground@@SIPAVCAIStateGroupBase@@XZ=_A140")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureIdleUnderground@@SI?AVCCharString@@XZ=@N141@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureIdleUnderground@@SIPAVCAIStateGroupBase@@XZ=_A141")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CreatureSeekEnemyUnderground@@SI?AVCCharString@@XZ=@N142@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CreatureSeekEnemyUnderground@@SIPAVCAIStateGroupBase@@XZ=_A142")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BeetleToggleHover@@SI?AVCCharString@@XZ=@N143@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BeetleToggleHover@@SIPAVCAIStateGroupBase@@XZ=_A143")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionBehaviourGreetCreature@@SI?AVCCharString@@XZ=@N144@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionBehaviourGreetCreature@@SIPAVCAIStateGroupBase@@XZ=_A144")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionBehaviourSad@@SI?AVCCharString@@XZ=@N145@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionBehaviourSad@@SIPAVCAIStateGroupBase@@XZ=_A145")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@SI?AVCCharString@@XZ=@N146@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@SIPAVCAIStateGroupBase@@XZ=_A146")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionMotherConsoleChild@@SI?AVCCharString@@XZ=@N147@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionMotherConsoleChild@@SIPAVCAIStateGroupBase@@XZ=_A147")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToBurglary@@SI?AVCCharString@@XZ=@N148@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToBurglary@@SIPAVCAIStateGroupBase@@XZ=_A148")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToTrespassing@@SI?AVCCharString@@XZ=@N149@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToTrespassing@@SIPAVCAIStateGroupBase@@XZ=_A149")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToNoise@@SI?AVCCharString@@XZ=@N150@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToNoise@@SIPAVCAIStateGroupBase@@XZ=_A150")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToApology@@SI?AVCCharString@@XZ=@N151@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToApology@@SIPAVCAIStateGroupBase@@XZ=_A151")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToCrime@@SI?AVCCharString@@XZ=@N152@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToCrime@@SIPAVCAIStateGroupBase@@XZ=_A152")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionReactToCrimeFromSleep@@SI?AVCCharString@@XZ=@N153@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionReactToCrimeFromSleep@@SIPAVCAIStateGroupBase@@XZ=_A153")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionLeaveRegion@@SI?AVCCharString@@XZ=@N154@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionLeaveRegion@@SIPAVCAIStateGroupBase@@XZ=_A154")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ReactToDeadLeader@@SI?AVCCharString@@XZ=@N155@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ReactToDeadLeader@@SIPAVCAIStateGroupBase@@XZ=_A155")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BoastingCrowdMember@@SI?AVCCharString@@XZ=@N156@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BoastingCrowdMember@@SIPAVCAIStateGroupBase@@XZ=_A156")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_OpinionReactionRoot@@SI?AVCCharString@@XZ=@N157@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_OpinionReactionRoot@@SIPAVCAIStateGroupBase@@XZ=_A157")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_DeedReactionRoot@@SI?AVCCharString@@XZ=@N158@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_DeedReactionRoot@@SIPAVCAIStateGroupBase@@XZ=_A158")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_DeedReactionRootFromSleep@@SI?AVCCharString@@XZ=@N159@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_DeedReactionRootFromSleep@@SIPAVCAIStateGroupBase@@XZ=_A159")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BanditKingCharge@@SI?AVCCharString@@XZ=@N160@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BanditKingCharge@@SIPAVCAIStateGroupBase@@XZ=_A160")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BanditKingLunge@@SI?AVCCharString@@XZ=@N161@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BanditKingLunge@@SIPAVCAIStateGroupBase@@XZ=_A161")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BanditKingThrowWeapons@@SI?AVCCharString@@XZ=@N162@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BanditKingThrowWeapons@@SIPAVCAIStateGroupBase@@XZ=_A162")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_JackDragon@@SI?AVCCharString@@XZ=@N163@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_JackDragon@@SIPAVCAIStateGroupBase@@XZ=_A163")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionFollowThing@@SI?AVCCharString@@XZ=@N164@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionFollowThing@@SIPAVCAIStateGroupBase@@XZ=_A164")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionWalkToMarker@@SI?AVCCharString@@XZ=@N165@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionWalkToMarker@@SIPAVCAIStateGroupBase@@XZ=_A165")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_TavernServer@@SI?AVCCharString@@XZ=@N166@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_TavernServer@@SIPAVCAIStateGroupBase@@XZ=_A166")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_TavernKeeper@@SI?AVCCharString@@XZ=@N167@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_TavernKeeper@@SIPAVCAIStateGroupBase@@XZ=_A167")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_StealStealableItem@@SI?AVCCharString@@XZ=@N168@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_StealStealableItem@@SIPAVCAIStateGroupBase@@XZ=_A168")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_RecoverStealableItem@@SI?AVCCharString@@XZ=@N169@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_RecoverStealableItem@@SIPAVCAIStateGroupBase@@XZ=_A169")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_CarryCrateAndFollow@@SI?AVCCharString@@XZ=@N170@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_CarryCrateAndFollow@@SIPAVCAIStateGroupBase@@XZ=_A170")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SleepOnFloor@@SI?AVCCharString@@XZ=@N171@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SleepOnFloor@@SIPAVCAIStateGroupBase@@XZ=_A171")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WhisperRetreat@@SI?AVCCharString@@XZ=@N172@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WhisperRetreat@@SIPAVCAIStateGroupBase@@XZ=_A172")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WhisperPotionCombat@@SI?AVCCharString@@XZ=@N173@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WhisperPotionCombat@@SIPAVCAIStateGroupBase@@XZ=_A173")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_Thunder@@SI?AVCCharString@@XZ=@N174@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_Thunder@@SIPAVCAIStateGroupBase@@XZ=_A174")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_Freeze@@SI?AVCCharString@@XZ=@N175@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_Freeze@@SIPAVCAIStateGroupBase@@XZ=_A175")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_Drunk@@SI?AVCCharString@@XZ=@N176@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_Drunk@@SIPAVCAIStateGroupBase@@XZ=_A176")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ServeFoodAtHome@@SI?AVCCharString@@XZ=@N177@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ServeFoodAtHome@@SIPAVCAIStateGroupBase@@XZ=_A177")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ServeFoodAtTavern@@SI?AVCCharString@@XZ=@N178@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ServeFoodAtTavern@@SIPAVCAIStateGroupBase@@XZ=_A178")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_EatAtHome@@SI?AVCCharString@@XZ=@N179@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_EatAtHome@@SIPAVCAIStateGroupBase@@XZ=_A179")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_EatAtTavern@@SI?AVCCharString@@XZ=@N180@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_EatAtTavern@@SIPAVCAIStateGroupBase@@XZ=_A180")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ScreamerPursueTarget@@SI?AVCCharString@@XZ=@N181@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ScreamerPursueTarget@@SIPAVCAIStateGroupBase@@XZ=_A181")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KrakenAttack@@SI?AVCCharString@@XZ=@N182@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KrakenAttack@@SIPAVCAIStateGroupBase@@XZ=_A182")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KrakenTentacleIdle@@SI?AVCCharString@@XZ=@N183@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KrakenTentacleIdle@@SIPAVCAIStateGroupBase@@XZ=_A183")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KrakenTentacleRise@@SI?AVCCharString@@XZ=@N184@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KrakenTentacleRise@@SIPAVCAIStateGroupBase@@XZ=_A184")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_KrakenTentacleAttack@@SI?AVCCharString@@XZ=@N185@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_KrakenTentacleAttack@@SIPAVCAIStateGroupBase@@XZ=_A185")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_WifeGiveYouGift@@SI?AVCCharString@@XZ=@N186@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_WifeGiveYouGift@@SIPAVCAIStateGroupBase@@XZ=_A186")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_OpenAndCloseShop@@SI?AVCCharString@@XZ=@N187@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_OpenAndCloseShop@@SIPAVCAIStateGroupBase@@XZ=_A187")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ShopkeeperWatchPlayer@@SI?AVCCharString@@XZ=@N188@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ShopkeeperWatchPlayer@@SIPAVCAIStateGroupBase@@XZ=_A188")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SetupWares@@SI?AVCCharString@@XZ=@N189@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SetupWares@@SIPAVCAIStateGroupBase@@XZ=_A189")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BanditPlayDice@@SI?AVCCharString@@XZ=@N190@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BanditPlayDice@@SIPAVCAIStateGroupBase@@XZ=_A190")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_BanditPlot@@SI?AVCCharString@@XZ=@N191@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_BanditPlot@@SIPAVCAIStateGroupBase@@XZ=_A191")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardGreetPlayer@@SI?AVCCharString@@XZ=@N192@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardGreetPlayer@@SIPAVCAIStateGroupBase@@XZ=_A192")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardFollowPlayer@@SI?AVCCharString@@XZ=@N193@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardFollowPlayer@@SIPAVCAIStateGroupBase@@XZ=_A193")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_MinionGuardBribed@@SI?AVCCharString@@XZ=@N194@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_MinionGuardBribed@@SIPAVCAIStateGroupBase@@XZ=_A194")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_ApprenticeHero@@SI?AVCCharString@@XZ=@N195@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_ApprenticeHero@@SIPAVCAIStateGroupBase@@XZ=_A195")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SkillPractice@@SI?AVCCharString@@XZ=@N196@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SkillPractice@@SIPAVCAIStateGroupBase@@XZ=_A196")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_OnHeroPush@@SI?AVCCharString@@XZ=@N197@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_OnHeroPush@@SIPAVCAIStateGroupBase@@XZ=_A197")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_AvoidRegionExit@@SI?AVCCharString@@XZ=@N198@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_AvoidRegionExit@@SIPAVCAIStateGroupBase@@XZ=_A198")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SummonerLightningAttack@@SI?AVCCharString@@XZ=@N199@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SummonerLightningAttack@@SIPAVCAIStateGroupBase@@XZ=_A199")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SummonerSummon@@SI?AVCCharString@@XZ=@N200@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SummonerSummon@@SIPAVCAIStateGroupBase@@XZ=_A200")
#pragma comment(linker, "/alternatename:?GetName@CAIStateGroup_SummonerCharge@@SI?AVCCharString@@XZ=@N201@4")
#pragma comment(linker, "/alternatename:?Alloc@CAIStateGroup_SummonerCharge@@SIPAVCAIStateGroupBase@@XZ=_A201")
extern "C" void __cdecl _exit(int);
static void __cdecl Report() { CHECK(g_gone == 203 && g_live == 0); std::printf(g_bad ? "FAIL\n" : "0122a20a_TEST PASS\n"); std::fflush(stdout); _exit(g_bad ? 1 : 0); }
static void __cdecl Early() { std::atexit(Report); }
#pragma data_seg(".CRT$XCB")
static void (__cdecl* g_early)() = Early;                                              // before the .CRT$XCU of the row's object
#pragma data_seg()
int main()
{
    int i; CHECK(g_early == Early && g_asked == GROUPS && g_live == 203 && g_gone == 0); for (i = 0; i < GROUPS; ++i) CHECK(std::strcmp(Table[i].Text.Text, g_want[i].Text) == 0 && Table[i].Make == g_want[i].Make); CHECK(Table[202].Text.Text[0] == 0 && Table[202].Make == 0); g_in_main = true; return 2;
}
