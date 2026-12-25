#ifndef FABLE_ENGINE_CPLAYERGUIDEF_H
#define FABLE_ENGINE_CPLAYERGUIDEF_H
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CLASS
// Retail opt-in (bwf1 row 0x0046CE2D, the implicit CPlayerGuiDef::operator=): the whole class with its retail base and member types.
//   RTTI .?AVCPlayerGuiDef@@ : CParentDefClassBase (0x39 bytes packed; needs FABLE_RETAIL_DEF_CLASS_BASE), vtable 0x012352DC, slot 19 Copy
//   0x0046CE28; members natural-packed from +0x3C (every container / CCharString offset checked against the retail operator= calls).
//   Containers need FABLE_RETAIL_STLP_VECTOR_ASSIGN (or _VECTOR_C) so their operator= is a call, as in retail.
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/EGameAction.h"
#include "engine/CQuickAccessItemButtonGuiDef.h"
#include "engine/CAbilityButtonGuiDef.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CPersistContext;
class CPlayerGuiDef : public CParentDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                 // slot 18
    virtual void Copy(const CDefClassBase*);                 // slot 19 0x0046CE28
    virtual unsigned long GetSizeofClass();                  // slot 20
    long InventoryNoMovementSound;  // +0x03c
    float SecondsToFadeWholeGui;  // +0x040
    float AlphaValueToFadeWholeGui;  // +0x044
    CRGBColour AmbientColour;  // +0x048
    CRGBColour DiffuseColour;  // +0x04c
    CRGBColour BacklightColour;  // +0x050
    C3DVector DiffuseVector;  // +0x054
    C2DVector GuildSealPos;  // +0x060
    long GuildSealFlashCycles;  // +0x068
    float GuildSealFlashCycleSeconds;  // +0x06c
    float GuildSealReminderTimeSeconds;  // +0x070
    C2DVector HealthBarPos;  // +0x074
    long HealthBarLeftGraphic;  // +0x07c
    C2DVector HealthBarMiddleOffset;  // +0x080
    float HealthBarMiddleLength;  // +0x088
    long HealthBarMiddleGraphic;  // +0x08c
    long HealthBarRightGraphic;  // +0x090
    C2DVector HealthBarHealthOffset;  // +0x094
    long HealthBarHealthGraphic;  // +0x09c
    long HealthBarHealthEvilGraphic;  // +0x0a0
    long HealthBarHealthGoodGraphic;  // +0x0a4
    C2DVector HealthBarHealthEffectOffset;  // +0x0a8
    C2DVector HealthBarHealthIncreaseEffectOffset;  // +0x0b0
    long HealthBarHealthDefaultEffect;  // +0x0b8
    long HealthBarHealthIncreaseEffect;  // +0x0bc
    long HealthBarHealthLevelUpEffect;  // +0x0c0
    long HealthBarHealthAdrenalineEffect;  // +0x0c4
    long HealthBarHealthBerserkEffect;  // +0x0c8
    long HealthBarHealthLowHealthEffect;  // +0x0cc
    float HealthBarHealthLowPercentage;  // +0x0d0
    C2DVector HealthBarHealthInnerOffset;  // +0x0d4
    long HealthBarHealthInnerGraphic;  // +0x0dc
    long HealthBarHealthEndGraphic;  // +0x0e0
    C2DVector HealthBarResurrectionOffset;  // +0x0e4
    CRGBColour HealthBarResurrectionColour;  // +0x0ec
    C2DVector HealthBarStaminaBackOffset;  // +0x0f0
    C2DVector HealthBarStaminaOffset;  // +0x0f8
    long HealthBarStaminaGraphic;  // +0x100
    C2DVector HealthBarStaminaInnerOffset;  // +0x104
    long HealthBarStaminaInnerGraphic;  // +0x10c
    long HealthBarStaminaEndGraphic;  // +0x110
    C2DVector HealthBarStaminaEffectOffset;  // +0x114
    C2DVector HealthBarStaminaIncreaseEffectOffset;  // +0x11c
    float HealthBarStaminaIncreaseEffectWidth;  // +0x124
    float HealthBarStaminaIncreaseEffectSegmentWidth;  // +0x128
    long HealthBarStaminaDefaultEffect;  // +0x12c
    long HealthBarStaminaIncreaseEffect;  // +0x130
    long HealthBarStaminaIncreaseSegmentEffect;  // +0x134
    C2DVector StealthEyePos;  // +0x138
    long StealthEyeFriendGraphic;  // +0x140
    long StealthEyeNeutralGraphic;  // +0x144
    long StealthEyeEnemyGraphic;  // +0x148
    long StealthEyeQuestionMarkGraphic;  // +0x14c
    std::vector<long> StealthEyeGraphicFrames;  // +0x150
    C2DVector StealthEyeTextOffset;  // +0x15c
    float StealthEyeSecondsToOpen;  // +0x164
    float StealthEyeSecondsToThrob;  // +0x168
    float StealthEyeThrobScale;  // +0x16c
    long DPadRingsGraphic;  // +0x170
    C2DVector DPadRingsPos;  // +0x174
    long DPadRingsTopGraphic;  // +0x17c
    C2DVector DPadRingsTopOffset;  // +0x180
    long DPadRingsExtendGraphic;  // +0x188
    std::vector<long> DPadRingsChargeGraphics;  // +0x18c
    std::vector<C2DVector> DPadRingsChargeOffsets;  // +0x198
    std::vector<float> DPadRingsChargeAngles;  // +0x1a4
    long DPadRingsFavouriteGraphic;  // +0x1b0
    long DPadRingsTopFavouriteGraphic;  // +0x1b4
    long DPadRingsTopAggressiveGraphic;  // +0x1b8
    long DPadGuildSealLevelUpGraphic;  // +0x1bc
    C2DVector DPadGuildSealTooltipOffset;  // +0x1c0
    C2DVector DPadMiddleOffset;  // +0x1c8
    long DPadArrowUpGraphic;  // +0x1d0
    long DPadArrowUpDepGraphic;  // +0x1d4
    long DPadArrowRightGraphic;  // +0x1d8
    long DPadArrowRightDepGraphic;  // +0x1dc
    long DPadArrowDownGraphic;  // +0x1e0
    long DPadArrowDownDepGraphic;  // +0x1e4
    long DPadArrowLeftGraphic;  // +0x1e8
    long DPadArrowLeftDepGraphic;  // +0x1ec
    long DPadGuildSealRecallGraphic;  // +0x1f0
    long GuildSealLevelUpGraphic;  // +0x1f4
    long GuildSealQuestGraphic;  // +0x1f8
    long GuildSealRecallGraphic;  // +0x1fc
    C2DVector GuildSealLevelUpOffset;  // +0x200
    C2DVector GuildSealMainLevelUpOffset;  // +0x208
    long ABXYRingsGraphic;  // +0x210
    C2DVector ABXYRingsPos;  // +0x214
    long ABXYRingsAlpha;  // +0x21c
    long ABXYRingsTopGraphic;  // +0x220
    C2DVector ABXYRingsTopOffset;  // +0x224
    long ABXYMiddleGraphic;  // +0x22c
    C2DVector ABXYMiddleOffset;  // +0x230
    long ABXYMiddleUpGraphic;  // +0x238
    long ABXYMiddleRightGraphic;  // +0x23c
    long ABXYMiddleDownGraphic;  // +0x240
    long ABXYMiddleLeftGraphic;  // +0x244
    long ABXYRingsFavouriteGraphic;  // +0x248
    long ABXYRingsTopFavouriteGraphic;  // +0x24c
    long WhiteButtonGraphic;  // +0x250
    C2DVector WhiteButtonPos;  // +0x254
    C2DVector WhiteButtonIconOffset;  // +0x25c
    C2DVector WhiteButtonTooltipOffset;  // +0x264
    long BlackButtonGraphic;  // +0x26c
    C2DVector BlackButtonPos;  // +0x270
    C2DVector BlackButtonIconOffset;  // +0x278
    C2DVector BlackButtonTooltipOffset;  // +0x280
    long TextBoxTLGraphic;  // +0x288
    long TextBoxTMGraphic;  // +0x28c
    long TextBoxTRGraphic;  // +0x290
    long TextBoxMLGraphic;  // +0x294
    long TextBoxMRGraphic;  // +0x298
    long TextBoxBLGraphic;  // +0x29c
    long TextBoxBMGraphic;  // +0x2a0
    long TextBoxBRGraphic;  // +0x2a4
    long TextBoxBackGraphic;  // +0x2a8
    float TextBoxMaxWidth;  // +0x2ac
    float TextBoxMinWidth;  // +0x2b0
    float TextBoxMaxHeight;  // +0x2b4
    float TextBoxMinHeight;  // +0x2b8
    float TextBoxBorderWidth;  // +0x2bc
    float TextBoxBorderHeight;  // +0x2c0
    float TextBoxCutsceneSecondsBeforeSkip;  // +0x2c4
    float StatBoxMaxWidth;  // +0x2c8
    long StatBoxMiddleGraphic;  // +0x2cc
    C2DVector StatBoxLeftOffset;  // +0x2d0
    C2DVector StatBoxRightOffset;  // +0x2d8
    long StatBoxStartGraphic;  // +0x2e0
    long StatBoxEndGraphic;  // +0x2e4
    long StatBoxGoldGraphic;  // +0x2e8
    long StatBoxGoldGainEffect;  // +0x2ec
    long StatBoxGoldLossEffect;  // +0x2f0
    C2DVector ClockPos;  // +0x2f4
    long ClockFaceGraphic;  // +0x2fc
    long ClockHandGraphic;  // +0x300
    C2DVector ClockRingPos;  // +0x304
    long ClockRingGraphic;  // +0x30c
    C2DVector ModePos;  // +0x310
    C2DVector ModeOffset;  // +0x318
    C2DVector ModeInnerOffset;  // +0x320
    long ModeBorderGraphic;  // +0x328
    long ModeLockOffGraphic;  // +0x32c
    long ModeLockOnGraphic;  // +0x330
    long ModeSneakOffGraphic;  // +0x334
    long ModeSneakOnGraphic;  // +0x338
    long ModeSafetyOffGraphic;  // +0x33c
    long ModeSafetyOnGraphic;  // +0x340
    C2DVector ModeTextOffset;  // +0x344
    C2DVector CombatPos;  // +0x34c
    C2DVector CombatLockedOffset;  // +0x354
    std::vector<long> CombatLockedGraphics;  // +0x35c
    C2DVector CombatRingOffset;  // +0x368
    long CombatRingGraphic;  // +0x370
    C2DVector CombatCurrentOffset;  // +0x374
    C2DVector CombatCurrentTextOffset;  // +0x37c
    std::vector<C2DVector> CombatCountOffsets;  // +0x384
    long CombatCountEmptyGraphic;  // +0x390
    std::vector<long> CombatCountGraphics;  // +0x394
    std::vector<long> CombatRingGraphics;  // +0x3a0
    long CombatRingBlackGraphic;  // +0x3ac
    long CombatRingWhiteGraphic;  // +0x3b0
    long CombatCrossGraphic;  // +0x3b4
    C2DVector CombatCrossOffset;  // +0x3b8
    C2DVector CombatMiddleOffset;  // +0x3c0
    float CombatMiddleMinWidth;  // +0x3c8
    long CombatMiddleGraphic;  // +0x3cc
    long CombatEndGraphic;  // +0x3d0
    C2DVector ExperiencePos;  // +0x3d4
    long ExperienceGraphic;  // +0x3dc
    long ExperienceGeneralGraphic;  // +0x3e0
    long ExperienceSkillGraphic;  // +0x3e4
    long ExperienceStrengthGraphic;  // +0x3e8
    long ExperienceWillGraphic;  // +0x3ec
    C2DVector ExperienceTextOffset;  // +0x3f0
    CRGBColour ExperienceTextColour;  // +0x3f8
    C2DVector ExperienceMiddleOffset;  // +0x3fc
    float ExperienceMiddleMinWidth;  // +0x404
    long ExperienceMiddleGraphic;  // +0x408
    long ExperienceEndGraphic;  // +0x40c
    C2DVector CrimePos;  // +0x410
    C2DVector CrimeTextOffset;  // +0x418
    CRGBColour CrimeTextColour;  // +0x420
    CRGBColour CrimeTextAlertColour;  // +0x424
    long CrimeWarningGraphic;  // +0x428
    long CrimeCriminalGraphic;  // +0x42c
    long CrimeBarGraphic;  // +0x430
    C2DVector CrimeBarIconOffset;  // +0x434
    C2DVector CrimeBarBorderOffset;  // +0x43c
    std::vector<C2DVector> CrosshairOffsets;  // +0x444
    std::vector<long> CrosshairGraphics;  // +0x450
    std::vector<long> CrosshairGreenGraphics;  // +0x45c
    long MiniGameFishingLeftGraphic;  // +0x468
    long MiniGameFishingRightGraphic;  // +0x46c
    long MiniGameBettingGraphic;  // +0x470
    long MiniGameDiggingGraphic;  // +0x474
    long MiniGamePickpocketGraphic;  // +0x478
    long MiniGamePicklockGraphic;  // +0x47c
    long MiniGameStealGraphic;  // +0x480
    long MiniGameTrophyGotGraphic;  // +0x484
    long MiniGameTrophyLeftGraphic;  // +0x488
    long SmackEffect;  // +0x48c
    long SmackAlphaFadePerFrame;  // +0x490
    long SmackAlphaStartValue;  // +0x494
    long SmackAlphaEndValue;  // +0x498
    float SmackScaleFactorPerFrame;  // +0x49c
    float SmackTimeToRotateSeconds;  // +0x4a0
    C2DVector MoneyPos;  // +0x4a4
    C2DVector MoneyTextOffset;  // +0x4ac
    C2DVector MoneyTextRightOffset;  // +0x4b4
    float MoneyWidth;  // +0x4bc
    CRGBColour MoneyTextColour;  // +0x4c0
    CRGBColour MoneyIncreaseTextColour;  // +0x4c4
    CRGBColour MoneyDecreaseTextColour;  // +0x4c8
    C2DVector MoneyChangeStartOffset;  // +0x4cc
    C2DVector MoneyChangeEndOffset;  // +0x4d4
    float MoneyChangeTextSpeed;  // +0x4dc
    CCharString StatBarsFontName;  // +0x4e0
    float SecondsForStatsBarsToAppear;  // +0x4e4
    float SecondsBeforeStatsBackBarMoves;  // +0x4e8
    float SecondsToShowStatsBars;  // +0x4ec
    float SecondsForStatsBarsToDisappear;  // +0x4f0
    C2DVector StatUpdatePos;  // +0x4f4
    C2DVector StatUpdateMoralityGoodPos;  // +0x4fc
    C2DVector StatUpdateMoralityEvilPos;  // +0x504
    C2DVector StatUpdateRenownPos;  // +0x50c
    C2DVector StatUpdateTextOffset;  // +0x514
    CRGBColour StatUpdateTextColour;  // +0x51c
    float StatUpdateDisplayDuration;  // +0x520
    float StatUpdateWaitingDuration;  // +0x524
    C2DVector StatUpdateEffectOffset;  // +0x528
    long StatUpdateMoralityGoodGraphic;  // +0x530
    long StatUpdateMoralityEvilGraphic;  // +0x534
    long StatUpdateMoralityGoodEffect;  // +0x538
    long StatUpdateMoralityEvilEffect;  // +0x53c
    std::vector<CRGBColour> StatUpdateColours;  // +0x540
    std::vector<long> StatUpdateGraphics;  // +0x54c
    std::vector<long> StatUpdateEffects;  // +0x558
    C2DVector AutoPickupPos;  // +0x564
    C2DVector QuestInfoPos;  // +0x56c
    float QuestInfoBarOffsetX;  // +0x574
    long QuestInfoGraphicWidth;  // +0x578
    long QuestInfoGraphicHeight;  // +0x57c
    float QuestInfoGraphicMinHeight;  // +0x580
    float QuestInfoSecondsToScroll;  // +0x584
    float QuestInfoSecondsToAppear;  // +0x588
    CRGBColour QuestInfoTurncoatColour;  // +0x58c
    long QuestInfoTickGraphic;  // +0x590
    C2DVector OracleSymbolPos;  // +0x594
    C2DVector OracleSymbolOffset;  // +0x59c
    C2DVector TextBoxTextAreaTLPos;  // +0x5a4
    C2DVector TextBoxTextAreaBRPos;  // +0x5ac
    CRGBColour TextBoxTextColour;  // +0x5b4
    CRGBColour TextBoxTextGameInfoColour;  // +0x5b8
    CRGBColour TextBoxTextGameActionColour;  // +0x5bc
    C2DVector TextBoxButtonGraphicOffset;  // +0x5c0
    float TextBoxButtonOffsetY;  // +0x5c8
    float TextBoxButtonInBoxOffsetY;  // +0x5cc
    float TextBoxButtonGapWidth;  // +0x5d0
    CCharString TextBoxButtonTextFontName;  // +0x5d4
    long TextBoxConfirmGraphic;  // +0x5d8
    long TextBoxCancelGraphic;  // +0x5dc
    long TextBoxThirdGraphic;  // +0x5e0
    long TextBoxSkipCutsceneGraphic;  // +0x5e4
    CCharString TextBoxButtonASoundCriteria;  // +0x5e8
    CCharString TextBoxButtonBSoundCriteria;  // +0x5ec
    long TextBoxHugeButtonGraphic;  // +0x5f0
    long TextBoxHugeMouseButtonGraphic;  // +0x5f4
    long TextBoxHugeMouseButtonLeftGraphic;  // +0x5f8
    C2DVector TextBoxHugeButtonOffset;  // +0x5fc
    C2DVector TextBoxHugeButtonLeftOffset;  // +0x604
    C2DVector TextBoxFishingReelTextPos;  // +0x60c
    C2DVector TextBoxFishingReelGraphicOffset;  // +0x614
    C2DVector TextBoxBettingGraphicPos;  // +0x61c
    C2DVector TextBoxBettingUpOffset;  // +0x624
    C2DVector TextBoxBettingDownOffset;  // +0x62c
    C2DVector TextBoxBettingLeftOffset;  // +0x634
    C2DVector TextBoxBettingRightOffset;  // +0x63c
    CCharString ReceiveItemsSoundCriteria;  // +0x644
    long ControllerAGraphic;  // +0x648
    long ControllerBGraphic;  // +0x64c
    long ControllerXGraphic;  // +0x650
    long ControllerYGraphic;  // +0x654
    long ControllerDPadGraphic;  // +0x658
    long ControllerDPadDownGraphic;  // +0x65c
    long ControllerDPadLeftGraphic;  // +0x660
    long ControllerDPadRightGraphic;  // +0x664
    long ControllerDPadUpGraphic;  // +0x668
    long ControllerThumbLeftGraphic;  // +0x66c
    long ControllerThumbRightGraphic;  // +0x670
    long ControllerThumbClickLeftGraphic;  // +0x674
    long ControllerThumbClickRightGraphic;  // +0x678
    long ControllerBackGraphic;  // +0x67c
    long ControllerStartGraphic;  // +0x680
    long ControllerTriggerLeftGraphic;  // +0x684
    long ControllerTriggerRightGraphic;  // +0x688
    long ControllerTriggerBlackGraphic;  // +0x68c
    long ControllerTriggerWhiteGraphic;  // +0x690
    C2DVector ControllerGraphicOffset;  // +0x694
    C2DVector ControllerGraphicTextOffset;  // +0x69c
    C2DVector ControllerClickGraphicTextOffset;  // +0x6a4
    C2DVector ControllerTriggerGraphicTextOffset;  // +0x6ac
    C2DVector MenuConfirmPos;  // +0x6b4
    C2DVector MenuConfirmTextPos;  // +0x6bc
    long MenuConfirmGraphic;  // +0x6c4
    C2DVector MenuCancelPos;  // +0x6c8
    C2DVector MenuCancelTextPos;  // +0x6d0
    long MenuCancelGraphic;  // +0x6d8
    long QuickAccessDPadGraphic;  // +0x6dc
    long QuickAccessMenuGraphic;  // +0x6e0
    long QuickAccessLampEffect;  // +0x6e4
    long QuickAccessGuildSealEffect;  // +0x6e8
    long QuickAccessMainGuildSealEffect;  // +0x6ec
    C2DVector QuickAccessEffectOffset;  // +0x6f0
    C2DVector QuickAccessAbilityCrossOffset;  // +0x6f8
    long HotBarSingleGraphic;  // +0x700
    long HotBarMainGraphic;  // +0x704
    std::vector<long> HotBarEndGraphics;  // +0x708
    C2DVector HotBarOffset;  // +0x714
    C2DVector HotBarEndOffset;  // +0x71c
    long HotBarItemWidth;  // +0x724
    std::vector<CQuickAccessItemButtonGuiDef> QuickAccessItemButtons;  // +0x728
    std::vector<CQuickAccessItemButtonGuiDef> ContextSensitiveItemButtons;  // +0x734
    long TargetingCursorSectionEnemyEmptyGraphic;  // +0x740
    long CompassGraphic;  // +0x744
    C2DVector CompassPos;  // +0x748
    long CompassShadowGraphic;  // +0x750
    C2DVector CompassShadowOffset;  // +0x754
    long AbilityButtonTalkGraphic;  // +0x75c
    long AbilityButtonActivateGraphic;  // +0x760
    long AbilityButtonBlockGraphic;  // +0x764
    long AbilityButtonUnarmedGraphic;  // +0x768
    long AbilityButtonMeleeGraphic;  // +0x76c
    long AbilityButtonRangedGraphic;  // +0x770
    long AbilityButtonSheatheAxeGraphic;  // +0x774
    long AbilityButtonSheatheBowGraphic;  // +0x778
    long AbilityButtonSheatheMaceGraphic;  // +0x77c
    long AbilityButtonSheatheStickGraphic;  // +0x780
    long AbilityButtonSheatheSwordGraphic;  // +0x784
    C2DVector AbilityButtonFlourishEffectPos;  // +0x788
    long AbilityButtonFlourishGraphic;  // +0x790
    C2DVector AbilityButtonFlourishGraphicOffset;  // +0x794
    long ABXYButtonMiddleGraphic;  // +0x79c
    C2DVector ABXYAbilityLevelInitialOffset;  // +0x7a0
    C2DVector ABXYAbilityLevelOffset;  // +0x7a8
    long ABXYAbilityUnavailableGraphic;  // +0x7b0
    long ABXYAbilityUncastableGraphic;  // +0x7b4
    long ABXYAbilitySwitchGraphic;  // +0x7b8
    long ABXYAbilityShieldOffGraphic;  // +0x7bc
    long ABXYRunGraphic;  // +0x7c0
    long ABXYTargetingEnterGraphic;  // +0x7c4
    long ABXYTargetingCancelGraphic;  // +0x7c8
    float ABXYButtonFadeDurationSeconds;  // +0x7cc
    long TargetingBorderLeftGraphic;  // +0x7d0
    C2DVector TargetingBorderLeftPos;  // +0x7d4
    long TargetingBorderRightGraphic;  // +0x7dc
    C2DVector TargetingBorderRightPos;  // +0x7e0
    long InteractButtonBorderGraphic;  // +0x7e8
    C2DVector InteractButtonBorderOffset;  // +0x7ec
    C2DVector InteractButtonTooltipOffset;  // +0x7f4
    std::vector<CAbilityButtonGuiDef> AbilityButtons;  // +0x7fc
    std::vector<CAbilityButtonGuiDef> SpecialAbilityButtons;  // +0x808
    C2DVector DigitPos;  // +0x814
    C2DVector DigitHeroPos;  // +0x81c
    C2DVector DigitHeroOffset;  // +0x824
    std::vector<long> DigitGraphics;  // +0x82c
    C2DVector RegionDisplayPos;  // +0x838
    C2DVector InfoDisplayPos;  // +0x840
    long HeroSprintBarLeftGraphic;  // +0x848
    long HeroSprintBarLeftGlowGraphic;  // +0x84c
    long HeroSprintBarMiddleGraphic;  // +0x850
    long HeroSprintBarMiddleGlowGraphic;  // +0x854
    long HeroSprintBarRightGraphic;  // +0x858
    long HeroSprintBarRightGlowGraphic;  // +0x85c
    long HeroSprintBarInnerGraphic;  // +0x860
    C2DVector HeroSprintBarInnerGraphicOffset;  // +0x864
    std::vector<CRGBColour> HighlightStartColour;  // +0x86c
    std::vector<CRGBColour> HighlightEndColour;  // +0x878
    std::vector<float> HighlightStartWidthWorldSpace;  // +0x884
    std::vector<float> HighlightEndWidthWorldSpace;  // +0x890
    std::vector<float> HighlightStartWidthScreenSpace;  // +0x89c
    std::vector<float> HighlightEndWidthScreenSpace;  // +0x8a8
    std::vector<long> HighlightFadeSteps;  // +0x8b4
    float NumberOfSecondsForContainerItemToReachFullSize;  // +0x8c0
    C2DVector ContainerItemDisplayAreaTLPos;  // +0x8c4
    C2DVector ContainerItemDisplayAreaBRPos;  // +0x8cc
    float NumberOfSecondsForContainerItemToRotate;  // +0x8d4
    float NumberOfSecondsForContainerItemToStayAtFullSize;  // +0x8d8
    CRGBColour ContainerItemDisplayBackgroundColour;  // +0x8dc
    C2DVector ScreenMessageTextPos;  // +0x8e0
    CRGBColour ScreenMessageTextColour;  // +0x8e8
    C2DVector ScreenMessageTextDropShadowOffset;  // +0x8ec
    CRGBColour ScreenMessageTextDropShadowColour;  // +0x8f4
    CCharString ScreenMessageFont;  // +0x8f8
    C2DVector ScreenMessageNextMessageTextOffset;  // +0x8fc
    long MaximumNumberOfScreenMessages;  // +0x904
    float NumberOfSecondsScreenMessageStaysOnScreen;  // +0x908
    long NumberOfCharactersScreenMessageAddsPerFrame;  // +0x90c
    std::vector<CCharString> TutorialText;  // +0x910
    std::vector<CCharString> TutorialLogBookText;  // +0x91c
    std::vector<long> TutorialGuildSealGraphics;  // +0x928
    std::map<CCharString,long> ScriptSprites;  // +0x934
    std::map<CCharString,EGameAction> GameActionValues;  // +0x940
    std::map<CCharString,long> MiniMapGraphics;  // +0x94c
    std::vector<long> MiniMapMarkerGraphics;  // +0x958
    C2DVector MiniMapScreenOrigin;  // +0x964
    C2DVector MiniMapScreenSize;  // +0x96c
    long MiniMapScreenRadius;  // +0x974
    long MiniMapTextureWidth;  // +0x978
    long MiniMapMarkerTextureWidth;  // +0x97c
    float MiniMapWorldResolution;  // +0x980
    CRGBColour MiniMapPassableColour;  // +0x984
    CRGBColour MiniMapImpassableColour;  // +0x988
    CRGBColour MiniMapWaterColour;  // +0x98c
    CRGBColour MiniMapMaplessColour;  // +0x990
    CRGBColour MiniMapImpassableWaterColour;  // +0x994
    unsigned long MaxMinimapZoneColours;  // +0x998
    unsigned long MaxMinimapThemeColours;  // +0x99c
    std::vector<CRGBColour> MinimapZoneColours;  // +0x9a0
    std::vector<CRGBColour> MinimapThemeColours;  // +0x9ac
    C2DVector RegionChangeTLOffset;  // +0x9b8
    C2DVector RegionChangeTMOffset;  // +0x9c0
    C2DVector RegionChangeTROffset;  // +0x9c8
    C2DVector RegionChangeBLOffset;  // +0x9d0
    C2DVector RegionChangeBMOffset;  // +0x9d8
    C2DVector RegionChangeBROffset;  // +0x9e0
    long RegionChangeTLGraphic;  // +0x9e8
    long RegionChangeTMGraphic;  // +0x9ec
    long RegionChangeTRGraphic;  // +0x9f0
    long RegionChangeBLGraphic;  // +0x9f4
    long RegionChangeBMGraphic;  // +0x9f8
    long RegionChangeBRGraphic;  // +0x9fc
    C2DVector RegionChangeBorderLeftOffset;  // +0xa00
    C2DVector RegionChangeBorderRightOffset;  // +0xa08
    long RegionChangeBorderLeftGraphic;  // +0xa10
    long RegionChangeBorderRightGraphic;  // +0xa14
    long RegionChangeGuildSealBorderGraphic;  // +0xa18
    C2DVector RegionChangeGuildSealBorderOffset;  // +0xa1c
    std::vector<long> RegionChangeGuildSealGraphics;  // +0xa24
    long LoadProgressBarLeftGraphic;  // +0xa30
    long LoadProgressBarMidGraphic;  // +0xa34
    long LoadProgressBarRightGraphic;  // +0xa38
    long LoadProgressBarInnerGraphic;  // +0xa3c
    std::vector<long> LoadProgressBackdropGraphics;  // +0xa40
    C2DVector TavernGameBlockTLOffset;  // +0xa4c
    C2DVector TavernGameBlockTMOffset;  // +0xa54
    C2DVector TavernGameBlockTROffset;  // +0xa5c
    C2DVector TavernGameBlockBLOffset;  // +0xa64
    C2DVector TavernGameBlockBMOffset;  // +0xa6c
    C2DVector TavernGameBlockBROffset;  // +0xa74
    long TavernGameBlockTLGraphic;  // +0xa7c
    long TavernGameBlockTMGraphic;  // +0xa80
    long TavernGameBlockTRGraphic;  // +0xa84
    long TavernGameBlockBLGraphic;  // +0xa88
    long TavernGameBlockBMGraphic;  // +0xa8c
    long TavernGameBlockBRGraphic;  // +0xa90
    CCharString RegionGraphFileName;  // +0xa94
    float MouseCursorScaleX;  // +0xa98
    float MouseCursorScaleY;  // +0xa9c
    long MouseCursorGraphic;  // +0xaa0
    long MouseLMBGraphic;  // +0xaa4
    long MouseMMBGraphic;  // +0xaa8
    long MouseRMBGraphic;  // +0xaac
    long MouseOverlayGraphic;  // +0xab0
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CPlayerGuiDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CTOR_DECL
    // Opt-in (agent DEF, 2026-12-06, row 0x00462F93 CPlayerGuiDef::Alloc): declaration only, no layout change. ??0CPlayerGuiDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the
    // landed out-of-line default constructor 0x00459BB6; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
public:
    CPlayerGuiDef();
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_DTOR_DECL
    // Opt-in (row 0x00459BB6): the destructor ??1CPlayerGuiDef@@UAE@XZ 0x00459E46 (Ego_r.pdb 0x004757A2, FableWin.pdb 0x01926704) stays a call in the
    // deleting destructor, slot 0 of 0x012352DC, as in Fable.exe. Declaration only; slot 0 is the base's.
public:
    virtual ~CPlayerGuiDef();
#endif
};
FABLE_STATIC_ASSERT_AT(489, sizeof(CPlayerGuiDef) == 0xab4);
FABLE_STATIC_ASSERT_AT(490, offsetof(CPlayerGuiDef, InventoryNoMovementSound) == 0x03c);
FABLE_STATIC_ASSERT_AT(491, offsetof(CPlayerGuiDef, SecondsToFadeWholeGui) == 0x040);
FABLE_STATIC_ASSERT_AT(492, offsetof(CPlayerGuiDef, AlphaValueToFadeWholeGui) == 0x044);
FABLE_STATIC_ASSERT_AT(493, offsetof(CPlayerGuiDef, AmbientColour) == 0x048);
FABLE_STATIC_ASSERT_AT(494, offsetof(CPlayerGuiDef, DiffuseColour) == 0x04c);
FABLE_STATIC_ASSERT_AT(495, offsetof(CPlayerGuiDef, BacklightColour) == 0x050);
FABLE_STATIC_ASSERT_AT(496, offsetof(CPlayerGuiDef, DiffuseVector) == 0x054);
FABLE_STATIC_ASSERT_AT(497, offsetof(CPlayerGuiDef, GuildSealPos) == 0x060);
FABLE_STATIC_ASSERT_AT(498, offsetof(CPlayerGuiDef, GuildSealFlashCycles) == 0x068);
FABLE_STATIC_ASSERT_AT(499, offsetof(CPlayerGuiDef, GuildSealFlashCycleSeconds) == 0x06c);
FABLE_STATIC_ASSERT_AT(500, offsetof(CPlayerGuiDef, GuildSealReminderTimeSeconds) == 0x070);
FABLE_STATIC_ASSERT_AT(501, offsetof(CPlayerGuiDef, HealthBarPos) == 0x074);
FABLE_STATIC_ASSERT_AT(502, offsetof(CPlayerGuiDef, HealthBarLeftGraphic) == 0x07c);
FABLE_STATIC_ASSERT_AT(503, offsetof(CPlayerGuiDef, HealthBarMiddleOffset) == 0x080);
FABLE_STATIC_ASSERT_AT(504, offsetof(CPlayerGuiDef, HealthBarMiddleLength) == 0x088);
FABLE_STATIC_ASSERT_AT(505, offsetof(CPlayerGuiDef, HealthBarMiddleGraphic) == 0x08c);
FABLE_STATIC_ASSERT_AT(506, offsetof(CPlayerGuiDef, HealthBarRightGraphic) == 0x090);
FABLE_STATIC_ASSERT_AT(507, offsetof(CPlayerGuiDef, HealthBarHealthOffset) == 0x094);
FABLE_STATIC_ASSERT_AT(508, offsetof(CPlayerGuiDef, HealthBarHealthGraphic) == 0x09c);
FABLE_STATIC_ASSERT_AT(509, offsetof(CPlayerGuiDef, HealthBarHealthEvilGraphic) == 0x0a0);
FABLE_STATIC_ASSERT_AT(510, offsetof(CPlayerGuiDef, HealthBarHealthGoodGraphic) == 0x0a4);
FABLE_STATIC_ASSERT_AT(511, offsetof(CPlayerGuiDef, HealthBarHealthEffectOffset) == 0x0a8);
FABLE_STATIC_ASSERT_AT(512, offsetof(CPlayerGuiDef, HealthBarHealthIncreaseEffectOffset) == 0x0b0);
FABLE_STATIC_ASSERT_AT(513, offsetof(CPlayerGuiDef, HealthBarHealthDefaultEffect) == 0x0b8);
FABLE_STATIC_ASSERT_AT(514, offsetof(CPlayerGuiDef, HealthBarHealthIncreaseEffect) == 0x0bc);
FABLE_STATIC_ASSERT_AT(515, offsetof(CPlayerGuiDef, HealthBarHealthLevelUpEffect) == 0x0c0);
FABLE_STATIC_ASSERT_AT(516, offsetof(CPlayerGuiDef, HealthBarHealthAdrenalineEffect) == 0x0c4);
FABLE_STATIC_ASSERT_AT(517, offsetof(CPlayerGuiDef, HealthBarHealthBerserkEffect) == 0x0c8);
FABLE_STATIC_ASSERT_AT(518, offsetof(CPlayerGuiDef, HealthBarHealthLowHealthEffect) == 0x0cc);
FABLE_STATIC_ASSERT_AT(519, offsetof(CPlayerGuiDef, HealthBarHealthLowPercentage) == 0x0d0);
FABLE_STATIC_ASSERT_AT(520, offsetof(CPlayerGuiDef, HealthBarHealthInnerOffset) == 0x0d4);
FABLE_STATIC_ASSERT_AT(521, offsetof(CPlayerGuiDef, HealthBarHealthInnerGraphic) == 0x0dc);
FABLE_STATIC_ASSERT_AT(522, offsetof(CPlayerGuiDef, HealthBarHealthEndGraphic) == 0x0e0);
FABLE_STATIC_ASSERT_AT(523, offsetof(CPlayerGuiDef, HealthBarResurrectionOffset) == 0x0e4);
FABLE_STATIC_ASSERT_AT(524, offsetof(CPlayerGuiDef, HealthBarResurrectionColour) == 0x0ec);
FABLE_STATIC_ASSERT_AT(525, offsetof(CPlayerGuiDef, HealthBarStaminaBackOffset) == 0x0f0);
FABLE_STATIC_ASSERT_AT(526, offsetof(CPlayerGuiDef, HealthBarStaminaOffset) == 0x0f8);
FABLE_STATIC_ASSERT_AT(527, offsetof(CPlayerGuiDef, HealthBarStaminaGraphic) == 0x100);
FABLE_STATIC_ASSERT_AT(528, offsetof(CPlayerGuiDef, HealthBarStaminaInnerOffset) == 0x104);
FABLE_STATIC_ASSERT_AT(529, offsetof(CPlayerGuiDef, HealthBarStaminaInnerGraphic) == 0x10c);
FABLE_STATIC_ASSERT_AT(530, offsetof(CPlayerGuiDef, HealthBarStaminaEndGraphic) == 0x110);
FABLE_STATIC_ASSERT_AT(531, offsetof(CPlayerGuiDef, HealthBarStaminaEffectOffset) == 0x114);
FABLE_STATIC_ASSERT_AT(532, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffectOffset) == 0x11c);
FABLE_STATIC_ASSERT_AT(533, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffectWidth) == 0x124);
FABLE_STATIC_ASSERT_AT(534, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffectSegmentWidth) == 0x128);
FABLE_STATIC_ASSERT_AT(535, offsetof(CPlayerGuiDef, HealthBarStaminaDefaultEffect) == 0x12c);
FABLE_STATIC_ASSERT_AT(536, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffect) == 0x130);
FABLE_STATIC_ASSERT_AT(537, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseSegmentEffect) == 0x134);
FABLE_STATIC_ASSERT_AT(538, offsetof(CPlayerGuiDef, StealthEyePos) == 0x138);
FABLE_STATIC_ASSERT_AT(539, offsetof(CPlayerGuiDef, StealthEyeFriendGraphic) == 0x140);
FABLE_STATIC_ASSERT_AT(540, offsetof(CPlayerGuiDef, StealthEyeNeutralGraphic) == 0x144);
FABLE_STATIC_ASSERT_AT(541, offsetof(CPlayerGuiDef, StealthEyeEnemyGraphic) == 0x148);
FABLE_STATIC_ASSERT_AT(542, offsetof(CPlayerGuiDef, StealthEyeQuestionMarkGraphic) == 0x14c);
FABLE_STATIC_ASSERT_AT(543, offsetof(CPlayerGuiDef, StealthEyeGraphicFrames) == 0x150);
FABLE_STATIC_ASSERT_AT(544, offsetof(CPlayerGuiDef, StealthEyeTextOffset) == 0x15c);
FABLE_STATIC_ASSERT_AT(545, offsetof(CPlayerGuiDef, StealthEyeSecondsToOpen) == 0x164);
FABLE_STATIC_ASSERT_AT(546, offsetof(CPlayerGuiDef, StealthEyeSecondsToThrob) == 0x168);
FABLE_STATIC_ASSERT_AT(547, offsetof(CPlayerGuiDef, StealthEyeThrobScale) == 0x16c);
FABLE_STATIC_ASSERT_AT(548, offsetof(CPlayerGuiDef, DPadRingsGraphic) == 0x170);
FABLE_STATIC_ASSERT_AT(549, offsetof(CPlayerGuiDef, DPadRingsPos) == 0x174);
FABLE_STATIC_ASSERT_AT(550, offsetof(CPlayerGuiDef, DPadRingsTopGraphic) == 0x17c);
FABLE_STATIC_ASSERT_AT(551, offsetof(CPlayerGuiDef, DPadRingsTopOffset) == 0x180);
FABLE_STATIC_ASSERT_AT(552, offsetof(CPlayerGuiDef, DPadRingsExtendGraphic) == 0x188);
FABLE_STATIC_ASSERT_AT(553, offsetof(CPlayerGuiDef, DPadRingsChargeGraphics) == 0x18c);
FABLE_STATIC_ASSERT_AT(554, offsetof(CPlayerGuiDef, DPadRingsChargeOffsets) == 0x198);
FABLE_STATIC_ASSERT_AT(555, offsetof(CPlayerGuiDef, DPadRingsChargeAngles) == 0x1a4);
FABLE_STATIC_ASSERT_AT(556, offsetof(CPlayerGuiDef, DPadRingsFavouriteGraphic) == 0x1b0);
FABLE_STATIC_ASSERT_AT(557, offsetof(CPlayerGuiDef, DPadRingsTopFavouriteGraphic) == 0x1b4);
FABLE_STATIC_ASSERT_AT(558, offsetof(CPlayerGuiDef, DPadRingsTopAggressiveGraphic) == 0x1b8);
FABLE_STATIC_ASSERT_AT(559, offsetof(CPlayerGuiDef, DPadGuildSealLevelUpGraphic) == 0x1bc);
FABLE_STATIC_ASSERT_AT(560, offsetof(CPlayerGuiDef, DPadGuildSealTooltipOffset) == 0x1c0);
FABLE_STATIC_ASSERT_AT(561, offsetof(CPlayerGuiDef, DPadMiddleOffset) == 0x1c8);
FABLE_STATIC_ASSERT_AT(562, offsetof(CPlayerGuiDef, DPadArrowUpGraphic) == 0x1d0);
FABLE_STATIC_ASSERT_AT(563, offsetof(CPlayerGuiDef, DPadArrowUpDepGraphic) == 0x1d4);
FABLE_STATIC_ASSERT_AT(564, offsetof(CPlayerGuiDef, DPadArrowRightGraphic) == 0x1d8);
FABLE_STATIC_ASSERT_AT(565, offsetof(CPlayerGuiDef, DPadArrowRightDepGraphic) == 0x1dc);
FABLE_STATIC_ASSERT_AT(566, offsetof(CPlayerGuiDef, DPadArrowDownGraphic) == 0x1e0);
FABLE_STATIC_ASSERT_AT(567, offsetof(CPlayerGuiDef, DPadArrowDownDepGraphic) == 0x1e4);
FABLE_STATIC_ASSERT_AT(568, offsetof(CPlayerGuiDef, DPadArrowLeftGraphic) == 0x1e8);
FABLE_STATIC_ASSERT_AT(569, offsetof(CPlayerGuiDef, DPadArrowLeftDepGraphic) == 0x1ec);
FABLE_STATIC_ASSERT_AT(570, offsetof(CPlayerGuiDef, DPadGuildSealRecallGraphic) == 0x1f0);
FABLE_STATIC_ASSERT_AT(571, offsetof(CPlayerGuiDef, GuildSealLevelUpGraphic) == 0x1f4);
FABLE_STATIC_ASSERT_AT(572, offsetof(CPlayerGuiDef, GuildSealQuestGraphic) == 0x1f8);
FABLE_STATIC_ASSERT_AT(573, offsetof(CPlayerGuiDef, GuildSealRecallGraphic) == 0x1fc);
FABLE_STATIC_ASSERT_AT(574, offsetof(CPlayerGuiDef, GuildSealLevelUpOffset) == 0x200);
FABLE_STATIC_ASSERT_AT(575, offsetof(CPlayerGuiDef, GuildSealMainLevelUpOffset) == 0x208);
FABLE_STATIC_ASSERT_AT(576, offsetof(CPlayerGuiDef, ABXYRingsGraphic) == 0x210);
FABLE_STATIC_ASSERT_AT(577, offsetof(CPlayerGuiDef, ABXYRingsPos) == 0x214);
FABLE_STATIC_ASSERT_AT(578, offsetof(CPlayerGuiDef, ABXYRingsAlpha) == 0x21c);
FABLE_STATIC_ASSERT_AT(579, offsetof(CPlayerGuiDef, ABXYRingsTopGraphic) == 0x220);
FABLE_STATIC_ASSERT_AT(580, offsetof(CPlayerGuiDef, ABXYRingsTopOffset) == 0x224);
FABLE_STATIC_ASSERT_AT(581, offsetof(CPlayerGuiDef, ABXYMiddleGraphic) == 0x22c);
FABLE_STATIC_ASSERT_AT(582, offsetof(CPlayerGuiDef, ABXYMiddleOffset) == 0x230);
FABLE_STATIC_ASSERT_AT(583, offsetof(CPlayerGuiDef, ABXYMiddleUpGraphic) == 0x238);
FABLE_STATIC_ASSERT_AT(584, offsetof(CPlayerGuiDef, ABXYMiddleRightGraphic) == 0x23c);
FABLE_STATIC_ASSERT_AT(585, offsetof(CPlayerGuiDef, ABXYMiddleDownGraphic) == 0x240);
FABLE_STATIC_ASSERT_AT(586, offsetof(CPlayerGuiDef, ABXYMiddleLeftGraphic) == 0x244);
FABLE_STATIC_ASSERT_AT(587, offsetof(CPlayerGuiDef, ABXYRingsFavouriteGraphic) == 0x248);
FABLE_STATIC_ASSERT_AT(588, offsetof(CPlayerGuiDef, ABXYRingsTopFavouriteGraphic) == 0x24c);
FABLE_STATIC_ASSERT_AT(589, offsetof(CPlayerGuiDef, WhiteButtonGraphic) == 0x250);
FABLE_STATIC_ASSERT_AT(590, offsetof(CPlayerGuiDef, WhiteButtonPos) == 0x254);
FABLE_STATIC_ASSERT_AT(591, offsetof(CPlayerGuiDef, WhiteButtonIconOffset) == 0x25c);
FABLE_STATIC_ASSERT_AT(592, offsetof(CPlayerGuiDef, WhiteButtonTooltipOffset) == 0x264);
FABLE_STATIC_ASSERT_AT(593, offsetof(CPlayerGuiDef, BlackButtonGraphic) == 0x26c);
FABLE_STATIC_ASSERT_AT(594, offsetof(CPlayerGuiDef, BlackButtonPos) == 0x270);
FABLE_STATIC_ASSERT_AT(595, offsetof(CPlayerGuiDef, BlackButtonIconOffset) == 0x278);
FABLE_STATIC_ASSERT_AT(596, offsetof(CPlayerGuiDef, BlackButtonTooltipOffset) == 0x280);
FABLE_STATIC_ASSERT_AT(597, offsetof(CPlayerGuiDef, TextBoxTLGraphic) == 0x288);
FABLE_STATIC_ASSERT_AT(598, offsetof(CPlayerGuiDef, TextBoxTMGraphic) == 0x28c);
FABLE_STATIC_ASSERT_AT(599, offsetof(CPlayerGuiDef, TextBoxTRGraphic) == 0x290);
FABLE_STATIC_ASSERT_AT(600, offsetof(CPlayerGuiDef, TextBoxMLGraphic) == 0x294);
FABLE_STATIC_ASSERT_AT(601, offsetof(CPlayerGuiDef, TextBoxMRGraphic) == 0x298);
FABLE_STATIC_ASSERT_AT(602, offsetof(CPlayerGuiDef, TextBoxBLGraphic) == 0x29c);
FABLE_STATIC_ASSERT_AT(603, offsetof(CPlayerGuiDef, TextBoxBMGraphic) == 0x2a0);
FABLE_STATIC_ASSERT_AT(604, offsetof(CPlayerGuiDef, TextBoxBRGraphic) == 0x2a4);
FABLE_STATIC_ASSERT_AT(605, offsetof(CPlayerGuiDef, TextBoxBackGraphic) == 0x2a8);
FABLE_STATIC_ASSERT_AT(606, offsetof(CPlayerGuiDef, TextBoxMaxWidth) == 0x2ac);
FABLE_STATIC_ASSERT_AT(607, offsetof(CPlayerGuiDef, TextBoxMinWidth) == 0x2b0);
FABLE_STATIC_ASSERT_AT(608, offsetof(CPlayerGuiDef, TextBoxMaxHeight) == 0x2b4);
FABLE_STATIC_ASSERT_AT(609, offsetof(CPlayerGuiDef, TextBoxMinHeight) == 0x2b8);
FABLE_STATIC_ASSERT_AT(610, offsetof(CPlayerGuiDef, TextBoxBorderWidth) == 0x2bc);
FABLE_STATIC_ASSERT_AT(611, offsetof(CPlayerGuiDef, TextBoxBorderHeight) == 0x2c0);
FABLE_STATIC_ASSERT_AT(612, offsetof(CPlayerGuiDef, TextBoxCutsceneSecondsBeforeSkip) == 0x2c4);
FABLE_STATIC_ASSERT_AT(613, offsetof(CPlayerGuiDef, StatBoxMaxWidth) == 0x2c8);
FABLE_STATIC_ASSERT_AT(614, offsetof(CPlayerGuiDef, StatBoxMiddleGraphic) == 0x2cc);
FABLE_STATIC_ASSERT_AT(615, offsetof(CPlayerGuiDef, StatBoxLeftOffset) == 0x2d0);
FABLE_STATIC_ASSERT_AT(616, offsetof(CPlayerGuiDef, StatBoxRightOffset) == 0x2d8);
FABLE_STATIC_ASSERT_AT(617, offsetof(CPlayerGuiDef, StatBoxStartGraphic) == 0x2e0);
FABLE_STATIC_ASSERT_AT(618, offsetof(CPlayerGuiDef, StatBoxEndGraphic) == 0x2e4);
FABLE_STATIC_ASSERT_AT(619, offsetof(CPlayerGuiDef, StatBoxGoldGraphic) == 0x2e8);
FABLE_STATIC_ASSERT_AT(620, offsetof(CPlayerGuiDef, StatBoxGoldGainEffect) == 0x2ec);
FABLE_STATIC_ASSERT_AT(621, offsetof(CPlayerGuiDef, StatBoxGoldLossEffect) == 0x2f0);
FABLE_STATIC_ASSERT_AT(622, offsetof(CPlayerGuiDef, ClockPos) == 0x2f4);
FABLE_STATIC_ASSERT_AT(623, offsetof(CPlayerGuiDef, ClockFaceGraphic) == 0x2fc);
FABLE_STATIC_ASSERT_AT(624, offsetof(CPlayerGuiDef, ClockHandGraphic) == 0x300);
FABLE_STATIC_ASSERT_AT(625, offsetof(CPlayerGuiDef, ClockRingPos) == 0x304);
FABLE_STATIC_ASSERT_AT(626, offsetof(CPlayerGuiDef, ClockRingGraphic) == 0x30c);
FABLE_STATIC_ASSERT_AT(627, offsetof(CPlayerGuiDef, ModePos) == 0x310);
FABLE_STATIC_ASSERT_AT(628, offsetof(CPlayerGuiDef, ModeOffset) == 0x318);
FABLE_STATIC_ASSERT_AT(629, offsetof(CPlayerGuiDef, ModeInnerOffset) == 0x320);
FABLE_STATIC_ASSERT_AT(630, offsetof(CPlayerGuiDef, ModeBorderGraphic) == 0x328);
FABLE_STATIC_ASSERT_AT(631, offsetof(CPlayerGuiDef, ModeLockOffGraphic) == 0x32c);
FABLE_STATIC_ASSERT_AT(632, offsetof(CPlayerGuiDef, ModeLockOnGraphic) == 0x330);
FABLE_STATIC_ASSERT_AT(633, offsetof(CPlayerGuiDef, ModeSneakOffGraphic) == 0x334);
FABLE_STATIC_ASSERT_AT(634, offsetof(CPlayerGuiDef, ModeSneakOnGraphic) == 0x338);
FABLE_STATIC_ASSERT_AT(635, offsetof(CPlayerGuiDef, ModeSafetyOffGraphic) == 0x33c);
FABLE_STATIC_ASSERT_AT(636, offsetof(CPlayerGuiDef, ModeSafetyOnGraphic) == 0x340);
FABLE_STATIC_ASSERT_AT(637, offsetof(CPlayerGuiDef, ModeTextOffset) == 0x344);
FABLE_STATIC_ASSERT_AT(638, offsetof(CPlayerGuiDef, CombatPos) == 0x34c);
FABLE_STATIC_ASSERT_AT(639, offsetof(CPlayerGuiDef, CombatLockedOffset) == 0x354);
FABLE_STATIC_ASSERT_AT(640, offsetof(CPlayerGuiDef, CombatLockedGraphics) == 0x35c);
FABLE_STATIC_ASSERT_AT(641, offsetof(CPlayerGuiDef, CombatRingOffset) == 0x368);
FABLE_STATIC_ASSERT_AT(642, offsetof(CPlayerGuiDef, CombatRingGraphic) == 0x370);
FABLE_STATIC_ASSERT_AT(643, offsetof(CPlayerGuiDef, CombatCurrentOffset) == 0x374);
FABLE_STATIC_ASSERT_AT(644, offsetof(CPlayerGuiDef, CombatCurrentTextOffset) == 0x37c);
FABLE_STATIC_ASSERT_AT(645, offsetof(CPlayerGuiDef, CombatCountOffsets) == 0x384);
FABLE_STATIC_ASSERT_AT(646, offsetof(CPlayerGuiDef, CombatCountEmptyGraphic) == 0x390);
FABLE_STATIC_ASSERT_AT(647, offsetof(CPlayerGuiDef, CombatCountGraphics) == 0x394);
FABLE_STATIC_ASSERT_AT(648, offsetof(CPlayerGuiDef, CombatRingGraphics) == 0x3a0);
FABLE_STATIC_ASSERT_AT(649, offsetof(CPlayerGuiDef, CombatRingBlackGraphic) == 0x3ac);
FABLE_STATIC_ASSERT_AT(650, offsetof(CPlayerGuiDef, CombatRingWhiteGraphic) == 0x3b0);
FABLE_STATIC_ASSERT_AT(651, offsetof(CPlayerGuiDef, CombatCrossGraphic) == 0x3b4);
FABLE_STATIC_ASSERT_AT(652, offsetof(CPlayerGuiDef, CombatCrossOffset) == 0x3b8);
FABLE_STATIC_ASSERT_AT(653, offsetof(CPlayerGuiDef, CombatMiddleOffset) == 0x3c0);
FABLE_STATIC_ASSERT_AT(654, offsetof(CPlayerGuiDef, CombatMiddleMinWidth) == 0x3c8);
FABLE_STATIC_ASSERT_AT(655, offsetof(CPlayerGuiDef, CombatMiddleGraphic) == 0x3cc);
FABLE_STATIC_ASSERT_AT(656, offsetof(CPlayerGuiDef, CombatEndGraphic) == 0x3d0);
FABLE_STATIC_ASSERT_AT(657, offsetof(CPlayerGuiDef, ExperiencePos) == 0x3d4);
FABLE_STATIC_ASSERT_AT(658, offsetof(CPlayerGuiDef, ExperienceGraphic) == 0x3dc);
FABLE_STATIC_ASSERT_AT(659, offsetof(CPlayerGuiDef, ExperienceGeneralGraphic) == 0x3e0);
FABLE_STATIC_ASSERT_AT(660, offsetof(CPlayerGuiDef, ExperienceSkillGraphic) == 0x3e4);
FABLE_STATIC_ASSERT_AT(661, offsetof(CPlayerGuiDef, ExperienceStrengthGraphic) == 0x3e8);
FABLE_STATIC_ASSERT_AT(662, offsetof(CPlayerGuiDef, ExperienceWillGraphic) == 0x3ec);
FABLE_STATIC_ASSERT_AT(663, offsetof(CPlayerGuiDef, ExperienceTextOffset) == 0x3f0);
FABLE_STATIC_ASSERT_AT(664, offsetof(CPlayerGuiDef, ExperienceTextColour) == 0x3f8);
FABLE_STATIC_ASSERT_AT(665, offsetof(CPlayerGuiDef, ExperienceMiddleOffset) == 0x3fc);
FABLE_STATIC_ASSERT_AT(666, offsetof(CPlayerGuiDef, ExperienceMiddleMinWidth) == 0x404);
FABLE_STATIC_ASSERT_AT(667, offsetof(CPlayerGuiDef, ExperienceMiddleGraphic) == 0x408);
FABLE_STATIC_ASSERT_AT(668, offsetof(CPlayerGuiDef, ExperienceEndGraphic) == 0x40c);
FABLE_STATIC_ASSERT_AT(669, offsetof(CPlayerGuiDef, CrimePos) == 0x410);
FABLE_STATIC_ASSERT_AT(670, offsetof(CPlayerGuiDef, CrimeTextOffset) == 0x418);
FABLE_STATIC_ASSERT_AT(671, offsetof(CPlayerGuiDef, CrimeTextColour) == 0x420);
FABLE_STATIC_ASSERT_AT(672, offsetof(CPlayerGuiDef, CrimeTextAlertColour) == 0x424);
FABLE_STATIC_ASSERT_AT(673, offsetof(CPlayerGuiDef, CrimeWarningGraphic) == 0x428);
FABLE_STATIC_ASSERT_AT(674, offsetof(CPlayerGuiDef, CrimeCriminalGraphic) == 0x42c);
FABLE_STATIC_ASSERT_AT(675, offsetof(CPlayerGuiDef, CrimeBarGraphic) == 0x430);
FABLE_STATIC_ASSERT_AT(676, offsetof(CPlayerGuiDef, CrimeBarIconOffset) == 0x434);
FABLE_STATIC_ASSERT_AT(677, offsetof(CPlayerGuiDef, CrimeBarBorderOffset) == 0x43c);
FABLE_STATIC_ASSERT_AT(678, offsetof(CPlayerGuiDef, CrosshairOffsets) == 0x444);
FABLE_STATIC_ASSERT_AT(679, offsetof(CPlayerGuiDef, CrosshairGraphics) == 0x450);
FABLE_STATIC_ASSERT_AT(680, offsetof(CPlayerGuiDef, CrosshairGreenGraphics) == 0x45c);
FABLE_STATIC_ASSERT_AT(681, offsetof(CPlayerGuiDef, MiniGameFishingLeftGraphic) == 0x468);
FABLE_STATIC_ASSERT_AT(682, offsetof(CPlayerGuiDef, MiniGameFishingRightGraphic) == 0x46c);
FABLE_STATIC_ASSERT_AT(683, offsetof(CPlayerGuiDef, MiniGameBettingGraphic) == 0x470);
FABLE_STATIC_ASSERT_AT(684, offsetof(CPlayerGuiDef, MiniGameDiggingGraphic) == 0x474);
FABLE_STATIC_ASSERT_AT(685, offsetof(CPlayerGuiDef, MiniGamePickpocketGraphic) == 0x478);
FABLE_STATIC_ASSERT_AT(686, offsetof(CPlayerGuiDef, MiniGamePicklockGraphic) == 0x47c);
FABLE_STATIC_ASSERT_AT(687, offsetof(CPlayerGuiDef, MiniGameStealGraphic) == 0x480);
FABLE_STATIC_ASSERT_AT(688, offsetof(CPlayerGuiDef, MiniGameTrophyGotGraphic) == 0x484);
FABLE_STATIC_ASSERT_AT(689, offsetof(CPlayerGuiDef, MiniGameTrophyLeftGraphic) == 0x488);
FABLE_STATIC_ASSERT_AT(690, offsetof(CPlayerGuiDef, SmackEffect) == 0x48c);
FABLE_STATIC_ASSERT_AT(691, offsetof(CPlayerGuiDef, SmackAlphaFadePerFrame) == 0x490);
FABLE_STATIC_ASSERT_AT(692, offsetof(CPlayerGuiDef, SmackAlphaStartValue) == 0x494);
FABLE_STATIC_ASSERT_AT(693, offsetof(CPlayerGuiDef, SmackAlphaEndValue) == 0x498);
FABLE_STATIC_ASSERT_AT(694, offsetof(CPlayerGuiDef, SmackScaleFactorPerFrame) == 0x49c);
FABLE_STATIC_ASSERT_AT(695, offsetof(CPlayerGuiDef, SmackTimeToRotateSeconds) == 0x4a0);
FABLE_STATIC_ASSERT_AT(696, offsetof(CPlayerGuiDef, MoneyPos) == 0x4a4);
FABLE_STATIC_ASSERT_AT(697, offsetof(CPlayerGuiDef, MoneyTextOffset) == 0x4ac);
FABLE_STATIC_ASSERT_AT(698, offsetof(CPlayerGuiDef, MoneyTextRightOffset) == 0x4b4);
FABLE_STATIC_ASSERT_AT(699, offsetof(CPlayerGuiDef, MoneyWidth) == 0x4bc);
FABLE_STATIC_ASSERT_AT(700, offsetof(CPlayerGuiDef, MoneyTextColour) == 0x4c0);
FABLE_STATIC_ASSERT_AT(701, offsetof(CPlayerGuiDef, MoneyIncreaseTextColour) == 0x4c4);
FABLE_STATIC_ASSERT_AT(702, offsetof(CPlayerGuiDef, MoneyDecreaseTextColour) == 0x4c8);
FABLE_STATIC_ASSERT_AT(703, offsetof(CPlayerGuiDef, MoneyChangeStartOffset) == 0x4cc);
FABLE_STATIC_ASSERT_AT(704, offsetof(CPlayerGuiDef, MoneyChangeEndOffset) == 0x4d4);
FABLE_STATIC_ASSERT_AT(705, offsetof(CPlayerGuiDef, MoneyChangeTextSpeed) == 0x4dc);
FABLE_STATIC_ASSERT_AT(706, offsetof(CPlayerGuiDef, StatBarsFontName) == 0x4e0);
FABLE_STATIC_ASSERT_AT(707, offsetof(CPlayerGuiDef, SecondsForStatsBarsToAppear) == 0x4e4);
FABLE_STATIC_ASSERT_AT(708, offsetof(CPlayerGuiDef, SecondsBeforeStatsBackBarMoves) == 0x4e8);
FABLE_STATIC_ASSERT_AT(709, offsetof(CPlayerGuiDef, SecondsToShowStatsBars) == 0x4ec);
FABLE_STATIC_ASSERT_AT(710, offsetof(CPlayerGuiDef, SecondsForStatsBarsToDisappear) == 0x4f0);
FABLE_STATIC_ASSERT_AT(711, offsetof(CPlayerGuiDef, StatUpdatePos) == 0x4f4);
FABLE_STATIC_ASSERT_AT(712, offsetof(CPlayerGuiDef, StatUpdateMoralityGoodPos) == 0x4fc);
FABLE_STATIC_ASSERT_AT(713, offsetof(CPlayerGuiDef, StatUpdateMoralityEvilPos) == 0x504);
FABLE_STATIC_ASSERT_AT(714, offsetof(CPlayerGuiDef, StatUpdateRenownPos) == 0x50c);
FABLE_STATIC_ASSERT_AT(715, offsetof(CPlayerGuiDef, StatUpdateTextOffset) == 0x514);
FABLE_STATIC_ASSERT_AT(716, offsetof(CPlayerGuiDef, StatUpdateTextColour) == 0x51c);
FABLE_STATIC_ASSERT_AT(717, offsetof(CPlayerGuiDef, StatUpdateDisplayDuration) == 0x520);
FABLE_STATIC_ASSERT_AT(718, offsetof(CPlayerGuiDef, StatUpdateWaitingDuration) == 0x524);
FABLE_STATIC_ASSERT_AT(719, offsetof(CPlayerGuiDef, StatUpdateEffectOffset) == 0x528);
FABLE_STATIC_ASSERT_AT(720, offsetof(CPlayerGuiDef, StatUpdateMoralityGoodGraphic) == 0x530);
FABLE_STATIC_ASSERT_AT(721, offsetof(CPlayerGuiDef, StatUpdateMoralityEvilGraphic) == 0x534);
FABLE_STATIC_ASSERT_AT(722, offsetof(CPlayerGuiDef, StatUpdateMoralityGoodEffect) == 0x538);
FABLE_STATIC_ASSERT_AT(723, offsetof(CPlayerGuiDef, StatUpdateMoralityEvilEffect) == 0x53c);
FABLE_STATIC_ASSERT_AT(724, offsetof(CPlayerGuiDef, StatUpdateColours) == 0x540);
FABLE_STATIC_ASSERT_AT(725, offsetof(CPlayerGuiDef, StatUpdateGraphics) == 0x54c);
FABLE_STATIC_ASSERT_AT(726, offsetof(CPlayerGuiDef, StatUpdateEffects) == 0x558);
FABLE_STATIC_ASSERT_AT(727, offsetof(CPlayerGuiDef, AutoPickupPos) == 0x564);
FABLE_STATIC_ASSERT_AT(728, offsetof(CPlayerGuiDef, QuestInfoPos) == 0x56c);
FABLE_STATIC_ASSERT_AT(729, offsetof(CPlayerGuiDef, QuestInfoBarOffsetX) == 0x574);
FABLE_STATIC_ASSERT_AT(730, offsetof(CPlayerGuiDef, QuestInfoGraphicWidth) == 0x578);
FABLE_STATIC_ASSERT_AT(731, offsetof(CPlayerGuiDef, QuestInfoGraphicHeight) == 0x57c);
FABLE_STATIC_ASSERT_AT(732, offsetof(CPlayerGuiDef, QuestInfoGraphicMinHeight) == 0x580);
FABLE_STATIC_ASSERT_AT(733, offsetof(CPlayerGuiDef, QuestInfoSecondsToScroll) == 0x584);
FABLE_STATIC_ASSERT_AT(734, offsetof(CPlayerGuiDef, QuestInfoSecondsToAppear) == 0x588);
FABLE_STATIC_ASSERT_AT(735, offsetof(CPlayerGuiDef, QuestInfoTurncoatColour) == 0x58c);
FABLE_STATIC_ASSERT_AT(736, offsetof(CPlayerGuiDef, QuestInfoTickGraphic) == 0x590);
FABLE_STATIC_ASSERT_AT(737, offsetof(CPlayerGuiDef, OracleSymbolPos) == 0x594);
FABLE_STATIC_ASSERT_AT(738, offsetof(CPlayerGuiDef, OracleSymbolOffset) == 0x59c);
FABLE_STATIC_ASSERT_AT(739, offsetof(CPlayerGuiDef, TextBoxTextAreaTLPos) == 0x5a4);
FABLE_STATIC_ASSERT_AT(740, offsetof(CPlayerGuiDef, TextBoxTextAreaBRPos) == 0x5ac);
FABLE_STATIC_ASSERT_AT(741, offsetof(CPlayerGuiDef, TextBoxTextColour) == 0x5b4);
FABLE_STATIC_ASSERT_AT(742, offsetof(CPlayerGuiDef, TextBoxTextGameInfoColour) == 0x5b8);
FABLE_STATIC_ASSERT_AT(743, offsetof(CPlayerGuiDef, TextBoxTextGameActionColour) == 0x5bc);
FABLE_STATIC_ASSERT_AT(744, offsetof(CPlayerGuiDef, TextBoxButtonGraphicOffset) == 0x5c0);
FABLE_STATIC_ASSERT_AT(745, offsetof(CPlayerGuiDef, TextBoxButtonOffsetY) == 0x5c8);
FABLE_STATIC_ASSERT_AT(746, offsetof(CPlayerGuiDef, TextBoxButtonInBoxOffsetY) == 0x5cc);
FABLE_STATIC_ASSERT_AT(747, offsetof(CPlayerGuiDef, TextBoxButtonGapWidth) == 0x5d0);
FABLE_STATIC_ASSERT_AT(748, offsetof(CPlayerGuiDef, TextBoxButtonTextFontName) == 0x5d4);
FABLE_STATIC_ASSERT_AT(749, offsetof(CPlayerGuiDef, TextBoxConfirmGraphic) == 0x5d8);
FABLE_STATIC_ASSERT_AT(750, offsetof(CPlayerGuiDef, TextBoxCancelGraphic) == 0x5dc);
FABLE_STATIC_ASSERT_AT(751, offsetof(CPlayerGuiDef, TextBoxThirdGraphic) == 0x5e0);
FABLE_STATIC_ASSERT_AT(752, offsetof(CPlayerGuiDef, TextBoxSkipCutsceneGraphic) == 0x5e4);
FABLE_STATIC_ASSERT_AT(753, offsetof(CPlayerGuiDef, TextBoxButtonASoundCriteria) == 0x5e8);
FABLE_STATIC_ASSERT_AT(754, offsetof(CPlayerGuiDef, TextBoxButtonBSoundCriteria) == 0x5ec);
FABLE_STATIC_ASSERT_AT(755, offsetof(CPlayerGuiDef, TextBoxHugeButtonGraphic) == 0x5f0);
FABLE_STATIC_ASSERT_AT(756, offsetof(CPlayerGuiDef, TextBoxHugeMouseButtonGraphic) == 0x5f4);
FABLE_STATIC_ASSERT_AT(757, offsetof(CPlayerGuiDef, TextBoxHugeMouseButtonLeftGraphic) == 0x5f8);
FABLE_STATIC_ASSERT_AT(758, offsetof(CPlayerGuiDef, TextBoxHugeButtonOffset) == 0x5fc);
FABLE_STATIC_ASSERT_AT(759, offsetof(CPlayerGuiDef, TextBoxHugeButtonLeftOffset) == 0x604);
FABLE_STATIC_ASSERT_AT(760, offsetof(CPlayerGuiDef, TextBoxFishingReelTextPos) == 0x60c);
FABLE_STATIC_ASSERT_AT(761, offsetof(CPlayerGuiDef, TextBoxFishingReelGraphicOffset) == 0x614);
FABLE_STATIC_ASSERT_AT(762, offsetof(CPlayerGuiDef, TextBoxBettingGraphicPos) == 0x61c);
FABLE_STATIC_ASSERT_AT(763, offsetof(CPlayerGuiDef, TextBoxBettingUpOffset) == 0x624);
FABLE_STATIC_ASSERT_AT(764, offsetof(CPlayerGuiDef, TextBoxBettingDownOffset) == 0x62c);
FABLE_STATIC_ASSERT_AT(765, offsetof(CPlayerGuiDef, TextBoxBettingLeftOffset) == 0x634);
FABLE_STATIC_ASSERT_AT(766, offsetof(CPlayerGuiDef, TextBoxBettingRightOffset) == 0x63c);
FABLE_STATIC_ASSERT_AT(767, offsetof(CPlayerGuiDef, ReceiveItemsSoundCriteria) == 0x644);
FABLE_STATIC_ASSERT_AT(768, offsetof(CPlayerGuiDef, ControllerAGraphic) == 0x648);
FABLE_STATIC_ASSERT_AT(769, offsetof(CPlayerGuiDef, ControllerBGraphic) == 0x64c);
FABLE_STATIC_ASSERT_AT(770, offsetof(CPlayerGuiDef, ControllerXGraphic) == 0x650);
FABLE_STATIC_ASSERT_AT(771, offsetof(CPlayerGuiDef, ControllerYGraphic) == 0x654);
FABLE_STATIC_ASSERT_AT(772, offsetof(CPlayerGuiDef, ControllerDPadGraphic) == 0x658);
FABLE_STATIC_ASSERT_AT(773, offsetof(CPlayerGuiDef, ControllerDPadDownGraphic) == 0x65c);
FABLE_STATIC_ASSERT_AT(774, offsetof(CPlayerGuiDef, ControllerDPadLeftGraphic) == 0x660);
FABLE_STATIC_ASSERT_AT(775, offsetof(CPlayerGuiDef, ControllerDPadRightGraphic) == 0x664);
FABLE_STATIC_ASSERT_AT(776, offsetof(CPlayerGuiDef, ControllerDPadUpGraphic) == 0x668);
FABLE_STATIC_ASSERT_AT(777, offsetof(CPlayerGuiDef, ControllerThumbLeftGraphic) == 0x66c);
FABLE_STATIC_ASSERT_AT(778, offsetof(CPlayerGuiDef, ControllerThumbRightGraphic) == 0x670);
FABLE_STATIC_ASSERT_AT(779, offsetof(CPlayerGuiDef, ControllerThumbClickLeftGraphic) == 0x674);
FABLE_STATIC_ASSERT_AT(780, offsetof(CPlayerGuiDef, ControllerThumbClickRightGraphic) == 0x678);
FABLE_STATIC_ASSERT_AT(781, offsetof(CPlayerGuiDef, ControllerBackGraphic) == 0x67c);
FABLE_STATIC_ASSERT_AT(782, offsetof(CPlayerGuiDef, ControllerStartGraphic) == 0x680);
FABLE_STATIC_ASSERT_AT(783, offsetof(CPlayerGuiDef, ControllerTriggerLeftGraphic) == 0x684);
FABLE_STATIC_ASSERT_AT(784, offsetof(CPlayerGuiDef, ControllerTriggerRightGraphic) == 0x688);
FABLE_STATIC_ASSERT_AT(785, offsetof(CPlayerGuiDef, ControllerTriggerBlackGraphic) == 0x68c);
FABLE_STATIC_ASSERT_AT(786, offsetof(CPlayerGuiDef, ControllerTriggerWhiteGraphic) == 0x690);
FABLE_STATIC_ASSERT_AT(787, offsetof(CPlayerGuiDef, ControllerGraphicOffset) == 0x694);
FABLE_STATIC_ASSERT_AT(788, offsetof(CPlayerGuiDef, ControllerGraphicTextOffset) == 0x69c);
FABLE_STATIC_ASSERT_AT(789, offsetof(CPlayerGuiDef, ControllerClickGraphicTextOffset) == 0x6a4);
FABLE_STATIC_ASSERT_AT(790, offsetof(CPlayerGuiDef, ControllerTriggerGraphicTextOffset) == 0x6ac);
FABLE_STATIC_ASSERT_AT(791, offsetof(CPlayerGuiDef, MenuConfirmPos) == 0x6b4);
FABLE_STATIC_ASSERT_AT(792, offsetof(CPlayerGuiDef, MenuConfirmTextPos) == 0x6bc);
FABLE_STATIC_ASSERT_AT(793, offsetof(CPlayerGuiDef, MenuConfirmGraphic) == 0x6c4);
FABLE_STATIC_ASSERT_AT(794, offsetof(CPlayerGuiDef, MenuCancelPos) == 0x6c8);
FABLE_STATIC_ASSERT_AT(795, offsetof(CPlayerGuiDef, MenuCancelTextPos) == 0x6d0);
FABLE_STATIC_ASSERT_AT(796, offsetof(CPlayerGuiDef, MenuCancelGraphic) == 0x6d8);
FABLE_STATIC_ASSERT_AT(797, offsetof(CPlayerGuiDef, QuickAccessDPadGraphic) == 0x6dc);
FABLE_STATIC_ASSERT_AT(798, offsetof(CPlayerGuiDef, QuickAccessMenuGraphic) == 0x6e0);
FABLE_STATIC_ASSERT_AT(799, offsetof(CPlayerGuiDef, QuickAccessLampEffect) == 0x6e4);
FABLE_STATIC_ASSERT_AT(800, offsetof(CPlayerGuiDef, QuickAccessGuildSealEffect) == 0x6e8);
FABLE_STATIC_ASSERT_AT(801, offsetof(CPlayerGuiDef, QuickAccessMainGuildSealEffect) == 0x6ec);
FABLE_STATIC_ASSERT_AT(802, offsetof(CPlayerGuiDef, QuickAccessEffectOffset) == 0x6f0);
FABLE_STATIC_ASSERT_AT(803, offsetof(CPlayerGuiDef, QuickAccessAbilityCrossOffset) == 0x6f8);
FABLE_STATIC_ASSERT_AT(804, offsetof(CPlayerGuiDef, HotBarSingleGraphic) == 0x700);
FABLE_STATIC_ASSERT_AT(805, offsetof(CPlayerGuiDef, HotBarMainGraphic) == 0x704);
FABLE_STATIC_ASSERT_AT(806, offsetof(CPlayerGuiDef, HotBarEndGraphics) == 0x708);
FABLE_STATIC_ASSERT_AT(807, offsetof(CPlayerGuiDef, HotBarOffset) == 0x714);
FABLE_STATIC_ASSERT_AT(808, offsetof(CPlayerGuiDef, HotBarEndOffset) == 0x71c);
FABLE_STATIC_ASSERT_AT(809, offsetof(CPlayerGuiDef, HotBarItemWidth) == 0x724);
FABLE_STATIC_ASSERT_AT(810, offsetof(CPlayerGuiDef, QuickAccessItemButtons) == 0x728);
FABLE_STATIC_ASSERT_AT(811, offsetof(CPlayerGuiDef, ContextSensitiveItemButtons) == 0x734);
FABLE_STATIC_ASSERT_AT(812, offsetof(CPlayerGuiDef, TargetingCursorSectionEnemyEmptyGraphic) == 0x740);
FABLE_STATIC_ASSERT_AT(813, offsetof(CPlayerGuiDef, CompassGraphic) == 0x744);
FABLE_STATIC_ASSERT_AT(814, offsetof(CPlayerGuiDef, CompassPos) == 0x748);
FABLE_STATIC_ASSERT_AT(815, offsetof(CPlayerGuiDef, CompassShadowGraphic) == 0x750);
FABLE_STATIC_ASSERT_AT(816, offsetof(CPlayerGuiDef, CompassShadowOffset) == 0x754);
FABLE_STATIC_ASSERT_AT(817, offsetof(CPlayerGuiDef, AbilityButtonTalkGraphic) == 0x75c);
FABLE_STATIC_ASSERT_AT(818, offsetof(CPlayerGuiDef, AbilityButtonActivateGraphic) == 0x760);
FABLE_STATIC_ASSERT_AT(819, offsetof(CPlayerGuiDef, AbilityButtonBlockGraphic) == 0x764);
FABLE_STATIC_ASSERT_AT(820, offsetof(CPlayerGuiDef, AbilityButtonUnarmedGraphic) == 0x768);
FABLE_STATIC_ASSERT_AT(821, offsetof(CPlayerGuiDef, AbilityButtonMeleeGraphic) == 0x76c);
FABLE_STATIC_ASSERT_AT(822, offsetof(CPlayerGuiDef, AbilityButtonRangedGraphic) == 0x770);
FABLE_STATIC_ASSERT_AT(823, offsetof(CPlayerGuiDef, AbilityButtonSheatheAxeGraphic) == 0x774);
FABLE_STATIC_ASSERT_AT(824, offsetof(CPlayerGuiDef, AbilityButtonSheatheBowGraphic) == 0x778);
FABLE_STATIC_ASSERT_AT(825, offsetof(CPlayerGuiDef, AbilityButtonSheatheMaceGraphic) == 0x77c);
FABLE_STATIC_ASSERT_AT(826, offsetof(CPlayerGuiDef, AbilityButtonSheatheStickGraphic) == 0x780);
FABLE_STATIC_ASSERT_AT(827, offsetof(CPlayerGuiDef, AbilityButtonSheatheSwordGraphic) == 0x784);
FABLE_STATIC_ASSERT_AT(828, offsetof(CPlayerGuiDef, AbilityButtonFlourishEffectPos) == 0x788);
FABLE_STATIC_ASSERT_AT(829, offsetof(CPlayerGuiDef, AbilityButtonFlourishGraphic) == 0x790);
FABLE_STATIC_ASSERT_AT(830, offsetof(CPlayerGuiDef, AbilityButtonFlourishGraphicOffset) == 0x794);
FABLE_STATIC_ASSERT_AT(831, offsetof(CPlayerGuiDef, ABXYButtonMiddleGraphic) == 0x79c);
FABLE_STATIC_ASSERT_AT(832, offsetof(CPlayerGuiDef, ABXYAbilityLevelInitialOffset) == 0x7a0);
FABLE_STATIC_ASSERT_AT(833, offsetof(CPlayerGuiDef, ABXYAbilityLevelOffset) == 0x7a8);
FABLE_STATIC_ASSERT_AT(834, offsetof(CPlayerGuiDef, ABXYAbilityUnavailableGraphic) == 0x7b0);
FABLE_STATIC_ASSERT_AT(835, offsetof(CPlayerGuiDef, ABXYAbilityUncastableGraphic) == 0x7b4);
FABLE_STATIC_ASSERT_AT(836, offsetof(CPlayerGuiDef, ABXYAbilitySwitchGraphic) == 0x7b8);
FABLE_STATIC_ASSERT_AT(837, offsetof(CPlayerGuiDef, ABXYAbilityShieldOffGraphic) == 0x7bc);
FABLE_STATIC_ASSERT_AT(838, offsetof(CPlayerGuiDef, ABXYRunGraphic) == 0x7c0);
FABLE_STATIC_ASSERT_AT(839, offsetof(CPlayerGuiDef, ABXYTargetingEnterGraphic) == 0x7c4);
FABLE_STATIC_ASSERT_AT(840, offsetof(CPlayerGuiDef, ABXYTargetingCancelGraphic) == 0x7c8);
FABLE_STATIC_ASSERT_AT(841, offsetof(CPlayerGuiDef, ABXYButtonFadeDurationSeconds) == 0x7cc);
FABLE_STATIC_ASSERT_AT(842, offsetof(CPlayerGuiDef, TargetingBorderLeftGraphic) == 0x7d0);
FABLE_STATIC_ASSERT_AT(843, offsetof(CPlayerGuiDef, TargetingBorderLeftPos) == 0x7d4);
FABLE_STATIC_ASSERT_AT(844, offsetof(CPlayerGuiDef, TargetingBorderRightGraphic) == 0x7dc);
FABLE_STATIC_ASSERT_AT(845, offsetof(CPlayerGuiDef, TargetingBorderRightPos) == 0x7e0);
FABLE_STATIC_ASSERT_AT(846, offsetof(CPlayerGuiDef, InteractButtonBorderGraphic) == 0x7e8);
FABLE_STATIC_ASSERT_AT(847, offsetof(CPlayerGuiDef, InteractButtonBorderOffset) == 0x7ec);
FABLE_STATIC_ASSERT_AT(848, offsetof(CPlayerGuiDef, InteractButtonTooltipOffset) == 0x7f4);
FABLE_STATIC_ASSERT_AT(849, offsetof(CPlayerGuiDef, AbilityButtons) == 0x7fc);
FABLE_STATIC_ASSERT_AT(850, offsetof(CPlayerGuiDef, SpecialAbilityButtons) == 0x808);
FABLE_STATIC_ASSERT_AT(851, offsetof(CPlayerGuiDef, DigitPos) == 0x814);
FABLE_STATIC_ASSERT_AT(852, offsetof(CPlayerGuiDef, DigitHeroPos) == 0x81c);
FABLE_STATIC_ASSERT_AT(853, offsetof(CPlayerGuiDef, DigitHeroOffset) == 0x824);
FABLE_STATIC_ASSERT_AT(854, offsetof(CPlayerGuiDef, DigitGraphics) == 0x82c);
FABLE_STATIC_ASSERT_AT(855, offsetof(CPlayerGuiDef, RegionDisplayPos) == 0x838);
FABLE_STATIC_ASSERT_AT(856, offsetof(CPlayerGuiDef, InfoDisplayPos) == 0x840);
FABLE_STATIC_ASSERT_AT(857, offsetof(CPlayerGuiDef, HeroSprintBarLeftGraphic) == 0x848);
FABLE_STATIC_ASSERT_AT(858, offsetof(CPlayerGuiDef, HeroSprintBarLeftGlowGraphic) == 0x84c);
FABLE_STATIC_ASSERT_AT(859, offsetof(CPlayerGuiDef, HeroSprintBarMiddleGraphic) == 0x850);
FABLE_STATIC_ASSERT_AT(860, offsetof(CPlayerGuiDef, HeroSprintBarMiddleGlowGraphic) == 0x854);
FABLE_STATIC_ASSERT_AT(861, offsetof(CPlayerGuiDef, HeroSprintBarRightGraphic) == 0x858);
FABLE_STATIC_ASSERT_AT(862, offsetof(CPlayerGuiDef, HeroSprintBarRightGlowGraphic) == 0x85c);
FABLE_STATIC_ASSERT_AT(863, offsetof(CPlayerGuiDef, HeroSprintBarInnerGraphic) == 0x860);
FABLE_STATIC_ASSERT_AT(864, offsetof(CPlayerGuiDef, HeroSprintBarInnerGraphicOffset) == 0x864);
FABLE_STATIC_ASSERT_AT(865, offsetof(CPlayerGuiDef, HighlightStartColour) == 0x86c);
FABLE_STATIC_ASSERT_AT(866, offsetof(CPlayerGuiDef, HighlightEndColour) == 0x878);
FABLE_STATIC_ASSERT_AT(867, offsetof(CPlayerGuiDef, HighlightStartWidthWorldSpace) == 0x884);
FABLE_STATIC_ASSERT_AT(868, offsetof(CPlayerGuiDef, HighlightEndWidthWorldSpace) == 0x890);
FABLE_STATIC_ASSERT_AT(869, offsetof(CPlayerGuiDef, HighlightStartWidthScreenSpace) == 0x89c);
FABLE_STATIC_ASSERT_AT(870, offsetof(CPlayerGuiDef, HighlightEndWidthScreenSpace) == 0x8a8);
FABLE_STATIC_ASSERT_AT(871, offsetof(CPlayerGuiDef, HighlightFadeSteps) == 0x8b4);
FABLE_STATIC_ASSERT_AT(872, offsetof(CPlayerGuiDef, NumberOfSecondsForContainerItemToReachFullSize) == 0x8c0);
FABLE_STATIC_ASSERT_AT(873, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaTLPos) == 0x8c4);
FABLE_STATIC_ASSERT_AT(874, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaBRPos) == 0x8cc);
FABLE_STATIC_ASSERT_AT(875, offsetof(CPlayerGuiDef, NumberOfSecondsForContainerItemToRotate) == 0x8d4);
FABLE_STATIC_ASSERT_AT(876, offsetof(CPlayerGuiDef, NumberOfSecondsForContainerItemToStayAtFullSize) == 0x8d8);
FABLE_STATIC_ASSERT_AT(877, offsetof(CPlayerGuiDef, ContainerItemDisplayBackgroundColour) == 0x8dc);
FABLE_STATIC_ASSERT_AT(878, offsetof(CPlayerGuiDef, ScreenMessageTextPos) == 0x8e0);
FABLE_STATIC_ASSERT_AT(879, offsetof(CPlayerGuiDef, ScreenMessageTextColour) == 0x8e8);
FABLE_STATIC_ASSERT_AT(880, offsetof(CPlayerGuiDef, ScreenMessageTextDropShadowOffset) == 0x8ec);
FABLE_STATIC_ASSERT_AT(881, offsetof(CPlayerGuiDef, ScreenMessageTextDropShadowColour) == 0x8f4);
FABLE_STATIC_ASSERT_AT(882, offsetof(CPlayerGuiDef, ScreenMessageFont) == 0x8f8);
FABLE_STATIC_ASSERT_AT(883, offsetof(CPlayerGuiDef, ScreenMessageNextMessageTextOffset) == 0x8fc);
FABLE_STATIC_ASSERT_AT(884, offsetof(CPlayerGuiDef, MaximumNumberOfScreenMessages) == 0x904);
FABLE_STATIC_ASSERT_AT(885, offsetof(CPlayerGuiDef, NumberOfSecondsScreenMessageStaysOnScreen) == 0x908);
FABLE_STATIC_ASSERT_AT(886, offsetof(CPlayerGuiDef, NumberOfCharactersScreenMessageAddsPerFrame) == 0x90c);
FABLE_STATIC_ASSERT_AT(887, offsetof(CPlayerGuiDef, TutorialText) == 0x910);
FABLE_STATIC_ASSERT_AT(888, offsetof(CPlayerGuiDef, TutorialLogBookText) == 0x91c);
FABLE_STATIC_ASSERT_AT(889, offsetof(CPlayerGuiDef, TutorialGuildSealGraphics) == 0x928);
FABLE_STATIC_ASSERT_AT(890, offsetof(CPlayerGuiDef, ScriptSprites) == 0x934);
FABLE_STATIC_ASSERT_AT(891, offsetof(CPlayerGuiDef, GameActionValues) == 0x940);
FABLE_STATIC_ASSERT_AT(892, offsetof(CPlayerGuiDef, MiniMapGraphics) == 0x94c);
FABLE_STATIC_ASSERT_AT(893, offsetof(CPlayerGuiDef, MiniMapMarkerGraphics) == 0x958);
FABLE_STATIC_ASSERT_AT(894, offsetof(CPlayerGuiDef, MiniMapScreenOrigin) == 0x964);
FABLE_STATIC_ASSERT_AT(895, offsetof(CPlayerGuiDef, MiniMapScreenSize) == 0x96c);
FABLE_STATIC_ASSERT_AT(896, offsetof(CPlayerGuiDef, MiniMapScreenRadius) == 0x974);
FABLE_STATIC_ASSERT_AT(897, offsetof(CPlayerGuiDef, MiniMapTextureWidth) == 0x978);
FABLE_STATIC_ASSERT_AT(898, offsetof(CPlayerGuiDef, MiniMapMarkerTextureWidth) == 0x97c);
FABLE_STATIC_ASSERT_AT(899, offsetof(CPlayerGuiDef, MiniMapWorldResolution) == 0x980);
FABLE_STATIC_ASSERT_AT(900, offsetof(CPlayerGuiDef, MiniMapPassableColour) == 0x984);
FABLE_STATIC_ASSERT_AT(901, offsetof(CPlayerGuiDef, MiniMapImpassableColour) == 0x988);
FABLE_STATIC_ASSERT_AT(902, offsetof(CPlayerGuiDef, MiniMapWaterColour) == 0x98c);
FABLE_STATIC_ASSERT_AT(903, offsetof(CPlayerGuiDef, MiniMapMaplessColour) == 0x990);
FABLE_STATIC_ASSERT_AT(904, offsetof(CPlayerGuiDef, MiniMapImpassableWaterColour) == 0x994);
FABLE_STATIC_ASSERT_AT(905, offsetof(CPlayerGuiDef, MaxMinimapZoneColours) == 0x998);
FABLE_STATIC_ASSERT_AT(906, offsetof(CPlayerGuiDef, MaxMinimapThemeColours) == 0x99c);
FABLE_STATIC_ASSERT_AT(907, offsetof(CPlayerGuiDef, MinimapZoneColours) == 0x9a0);
FABLE_STATIC_ASSERT_AT(908, offsetof(CPlayerGuiDef, MinimapThemeColours) == 0x9ac);
FABLE_STATIC_ASSERT_AT(909, offsetof(CPlayerGuiDef, RegionChangeTLOffset) == 0x9b8);
FABLE_STATIC_ASSERT_AT(910, offsetof(CPlayerGuiDef, RegionChangeTMOffset) == 0x9c0);
FABLE_STATIC_ASSERT_AT(911, offsetof(CPlayerGuiDef, RegionChangeTROffset) == 0x9c8);
FABLE_STATIC_ASSERT_AT(912, offsetof(CPlayerGuiDef, RegionChangeBLOffset) == 0x9d0);
FABLE_STATIC_ASSERT_AT(913, offsetof(CPlayerGuiDef, RegionChangeBMOffset) == 0x9d8);
FABLE_STATIC_ASSERT_AT(914, offsetof(CPlayerGuiDef, RegionChangeBROffset) == 0x9e0);
FABLE_STATIC_ASSERT_AT(915, offsetof(CPlayerGuiDef, RegionChangeTLGraphic) == 0x9e8);
FABLE_STATIC_ASSERT_AT(916, offsetof(CPlayerGuiDef, RegionChangeTMGraphic) == 0x9ec);
FABLE_STATIC_ASSERT_AT(917, offsetof(CPlayerGuiDef, RegionChangeTRGraphic) == 0x9f0);
FABLE_STATIC_ASSERT_AT(918, offsetof(CPlayerGuiDef, RegionChangeBLGraphic) == 0x9f4);
FABLE_STATIC_ASSERT_AT(919, offsetof(CPlayerGuiDef, RegionChangeBMGraphic) == 0x9f8);
FABLE_STATIC_ASSERT_AT(920, offsetof(CPlayerGuiDef, RegionChangeBRGraphic) == 0x9fc);
FABLE_STATIC_ASSERT_AT(921, offsetof(CPlayerGuiDef, RegionChangeBorderLeftOffset) == 0xa00);
FABLE_STATIC_ASSERT_AT(922, offsetof(CPlayerGuiDef, RegionChangeBorderRightOffset) == 0xa08);
FABLE_STATIC_ASSERT_AT(923, offsetof(CPlayerGuiDef, RegionChangeBorderLeftGraphic) == 0xa10);
FABLE_STATIC_ASSERT_AT(924, offsetof(CPlayerGuiDef, RegionChangeBorderRightGraphic) == 0xa14);
FABLE_STATIC_ASSERT_AT(925, offsetof(CPlayerGuiDef, RegionChangeGuildSealBorderGraphic) == 0xa18);
FABLE_STATIC_ASSERT_AT(926, offsetof(CPlayerGuiDef, RegionChangeGuildSealBorderOffset) == 0xa1c);
FABLE_STATIC_ASSERT_AT(927, offsetof(CPlayerGuiDef, RegionChangeGuildSealGraphics) == 0xa24);
FABLE_STATIC_ASSERT_AT(928, offsetof(CPlayerGuiDef, LoadProgressBarLeftGraphic) == 0xa30);
FABLE_STATIC_ASSERT_AT(929, offsetof(CPlayerGuiDef, LoadProgressBarMidGraphic) == 0xa34);
FABLE_STATIC_ASSERT_AT(930, offsetof(CPlayerGuiDef, LoadProgressBarRightGraphic) == 0xa38);
FABLE_STATIC_ASSERT_AT(931, offsetof(CPlayerGuiDef, LoadProgressBarInnerGraphic) == 0xa3c);
FABLE_STATIC_ASSERT_AT(932, offsetof(CPlayerGuiDef, LoadProgressBackdropGraphics) == 0xa40);
FABLE_STATIC_ASSERT_AT(933, offsetof(CPlayerGuiDef, TavernGameBlockTLOffset) == 0xa4c);
FABLE_STATIC_ASSERT_AT(934, offsetof(CPlayerGuiDef, TavernGameBlockTMOffset) == 0xa54);
FABLE_STATIC_ASSERT_AT(935, offsetof(CPlayerGuiDef, TavernGameBlockTROffset) == 0xa5c);
FABLE_STATIC_ASSERT_AT(936, offsetof(CPlayerGuiDef, TavernGameBlockBLOffset) == 0xa64);
FABLE_STATIC_ASSERT_AT(937, offsetof(CPlayerGuiDef, TavernGameBlockBMOffset) == 0xa6c);
FABLE_STATIC_ASSERT_AT(938, offsetof(CPlayerGuiDef, TavernGameBlockBROffset) == 0xa74);
FABLE_STATIC_ASSERT_AT(939, offsetof(CPlayerGuiDef, TavernGameBlockTLGraphic) == 0xa7c);
FABLE_STATIC_ASSERT_AT(940, offsetof(CPlayerGuiDef, TavernGameBlockTMGraphic) == 0xa80);
FABLE_STATIC_ASSERT_AT(941, offsetof(CPlayerGuiDef, TavernGameBlockTRGraphic) == 0xa84);
FABLE_STATIC_ASSERT_AT(942, offsetof(CPlayerGuiDef, TavernGameBlockBLGraphic) == 0xa88);
FABLE_STATIC_ASSERT_AT(943, offsetof(CPlayerGuiDef, TavernGameBlockBMGraphic) == 0xa8c);
FABLE_STATIC_ASSERT_AT(944, offsetof(CPlayerGuiDef, TavernGameBlockBRGraphic) == 0xa90);
FABLE_STATIC_ASSERT_AT(945, offsetof(CPlayerGuiDef, RegionGraphFileName) == 0xa94);
FABLE_STATIC_ASSERT_AT(946, offsetof(CPlayerGuiDef, MouseCursorScaleX) == 0xa98);
FABLE_STATIC_ASSERT_AT(947, offsetof(CPlayerGuiDef, MouseCursorScaleY) == 0xa9c);
FABLE_STATIC_ASSERT_AT(948, offsetof(CPlayerGuiDef, MouseCursorGraphic) == 0xaa0);
FABLE_STATIC_ASSERT_AT(949, offsetof(CPlayerGuiDef, MouseLMBGraphic) == 0xaa4);
FABLE_STATIC_ASSERT_AT(950, offsetof(CPlayerGuiDef, MouseMMBGraphic) == 0xaa8);
FABLE_STATIC_ASSERT_AT(951, offsetof(CPlayerGuiDef, MouseRMBGraphic) == 0xaac);
FABLE_STATIC_ASSERT_AT(952, offsetof(CPlayerGuiDef, MouseOverlayGraphic) == 0xab0);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CPlayerGuiDef = 0xb50.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CPlayerGuiDef = 0xab4.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Retail layout check (chunk 855): ControllerAGraphic .. ControllerTriggerWhiteGraphic at +0x648 .. +0x690 (row 0x00490BE0 reads them
// for the L"A" .. L"WHITE" button tags), ScriptSprites at +0x934 (landed 0x0064A37B / 0x006E77F0), TextBoxTextAreaTLPos at +0x5A4
// (chunk 784's 0x00491AD2 evidence): the generated STLport layout agrees at each.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
// Retail opt-in (Codex pass20): both PDBs name these vectors; native reads434/438 and43c/440.
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_MINIMAPMARKERGRAPHICS
// Retail opt-in (wf12, row 0x0082B7E0 DrawMarkers): MiniMapMarkerGraphics typed as its Ego_r.pdb vector<long> at retail +0x958
// (DrawMarkers / IsHeroMarker 0x0082A210 read [def+0x958] as the vector start and compare element 0).
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CRIME
#include "engine/C2DVector.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_MINIGAME_OFFSET
#include "engine/C2DVector.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_FLOURISH
#include "engine/C2DVector.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_QUICKACCESSEFFECTOFFSET
// Retail opt-in (row 0x0064546F CDrawQuickAccessIcons::DrawEffectAtPos): QuickAccessEffectOffset typed as its Ego_r.pdb type C2DVector at retail +0x6F0.
#include "engine/C2DVector.h"
#endif
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_PROGRESS
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_QUESTINFO
#include "engine/C2DVector.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_TARGETING
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_SCRIPTSPRITES
// Retail opt-in (chunk 855, row 0x00490BE0 CSubtitleRenderer::GetGraphicFromEmbeddedTag): ScriptSprites typed as its Ego_r.pdb type
// map<CCharString,long> (STLport 4.6, 0xC bytes) at retail +0x934. Evidence: the row looks the tag up at def+0x934 through the
// _Rb_tree<CCharString,...>::_M_find<CCharString> 0x0042B467 and reads the mapped long at node +0x14; the CPlayerGuiDef binder
// registers def+0x934 under the member-name string "ScriptSprites" (0x012362CC, 0x00474C8F..0x00474C9D, engine/CGameScriptInterface.h).
#include "fable_string.h"
#include "stlport/fable_map.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_DAMAGE
// Retail opt-in (chunk 2043, row 0x0064ED4F NPlayerGui::CDrawDamage::Draw): DigitPos / DigitHeroPos / DigitHeroOffset typed as their
// Ego_r.pdb type C2DVector and DigitGraphics as vector<long> (STLport 4.6, 0xC bytes) at retail +0x814 / +0x81C / +0x824 / +0x82C.
// Evidence: Draw passes def+0x814 to GFAnchorToBottomRight(const C2DVector&) (0x0064EDC9), copies def+0x81C as a vector (0x0064EDE2),
// scales def+0x824 / +0x828 by the duration (0x0064EE62), and indexes the start word of def+0x82C by the digit (0x0064EF22).
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_ABILITYBUTTONS
// Retail opt-in (chunk 863, row 0x0043B570 CPlayerGui::CPlayerGui): AbilityButtons typed as its Ego_r.pdb type
// vector<CAbilityButtonGuiDef> (STLport 4.6, 0xC bytes) at retail +0x7FC. Evidence: the CPlayerGui ctor sizes its three button vectors
// with (def+0x800 - def+0x7FC) / 0x5C (`imul 0B21642C9h ; add ; sar 6`, 0x0043B95F); CAbilityButtonGuiDef is 96 bytes in Ego_r.pdb
// (a 0x40-byte base, then ControllerType +0x40 .. Offset +0x58), 0x5C in retail (the base 4 bytes smaller: one STLport container).
// Only the element size is needed here; the members are the PDB's at retail offsets (base opaque).
#include "stlport/fable_containers.h"
class CAbilityButtonGuiDef {
public:
    unsigned char _base[0x3c];                                           // +0x00 base (opaque)
    long ControllerType;                                                 // +0x3c EControllerType
    long ControllerButton;                                               // +0x40 EXboxControllerButton
    long MouseButton;                                                    // +0x44 EMouseButtonControl
    long ButtonGraphic;                                                  // +0x48
    float Position_X, Position_Y;                                        // +0x4c C2DVector Position
    float Offset_X, Offset_Y;                                            // +0x54 C2DVector Offset
};
FABLE_STATIC_ASSERT_AT(1028, sizeof(CAbilityButtonGuiDef) == 0x5c);
#endif

class CCharStringData;
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CONTAINERITEM
// Retail opt-in (w22 agent2057 scout, row 0x007CACB0 CTCHeroReceiveItems::GlobalUpdate): ReceiveItemsSoundCriteria typed as the
// Ego_r.pdb CCharString (struct_layouts_egor.tsv CPlayerGuiDef: CCharString ReceiveItemsSoundCriteria; the row passes its address to
// CASoundEmitter::PlaySoundEvent's `const CCharString&`, `mov ecx,[esp+30h] ; add ecx,644h ; push ecx` at 0x007CAFF3..0x007CAFFD) and the two container-item display
// corners as the Ego_r.pdb C2DVector members ContainerItemDisplayAreaTLPos / ContainerItemDisplayAreaBRPos (the row reads .X / .Y at
// +0x8C4 / +0x8C8 / +0x8CC / +0x8D0, 0x007CB73A..0x007CB7AC). Same offsets and sizes as the flattened default; the default text
// is unchanged.
#include "fable_string.h"
#include "engine/C2DVector.h"
#endif

#pragma pack(push, 1)
class CPlayerGuiDef {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    unsigned char    _pad_0x0c[0x4];                         // +0x0c
    unsigned char    _pad_0x10[0x4];                         // +0x10
    unsigned char    _pad_0x14[0x4];                         // +0x14
    unsigned char    _pad_0x18[0x4];                         // +0x18
    unsigned char    _pad_0x1c[0x4];                         // +0x1c
    unsigned char    _pad_0x20[0x4];                         // +0x20
    unsigned char    _pad_0x24[0x4];                         // +0x24
    unsigned char    _pad_0x28[0x1];                         // +0x28
    unsigned char    _pad_0x29[0x13];                        // +0x29
    long             InventoryNoMovementSound;               // +0x3c
    float            SecondsToFadeWholeGui;                  // +0x40
    float            AlphaValueToFadeWholeGui;               // +0x44
    unsigned char    AmbientColour[0x4];                     // +0x48 CRGBColour
    unsigned char    DiffuseColour[0x4];                     // +0x4c CRGBColour
    unsigned char    BacklightColour[0x4];                   // +0x50 CRGBColour
    float            DiffuseVector_X;                        // +0x54 C3DVector::X
    float            DiffuseVector_Y;                        // +0x58 C3DVector::Y
    float            DiffuseVector_Z;                        // +0x5c C3DVector::Z
    float            GuildSealPos_X;                         // +0x60 C2DVector::X
    float            GuildSealPos_Y;                         // +0x64 C2DVector::Y
    long             GuildSealFlashCycles;                   // +0x68
    float            GuildSealFlashCycleSeconds;             // +0x6c
    float            GuildSealReminderTimeSeconds;           // +0x70
    float            HealthBarPos_X;                         // +0x74 C2DVector::X
    float            HealthBarPos_Y;                         // +0x78 C2DVector::Y
    long             HealthBarLeftGraphic;                   // +0x7c
    float            HealthBarMiddleOffset_X;                // +0x80 C2DVector::X
    float            HealthBarMiddleOffset_Y;                // +0x84 C2DVector::Y
    float            HealthBarMiddleLength;                  // +0x88
    long             HealthBarMiddleGraphic;                 // +0x8c
    long             HealthBarRightGraphic;                  // +0x90
    float            HealthBarHealthOffset_X;                // +0x94 C2DVector::X
    float            HealthBarHealthOffset_Y;                // +0x98 C2DVector::Y
    long             HealthBarHealthGraphic;                 // +0x9c
    long             HealthBarHealthEvilGraphic;             // +0xa0
    long             HealthBarHealthGoodGraphic;             // +0xa4
    float            HealthBarHealthEffectOffset_X;          // +0xa8 C2DVector::X
    float            HealthBarHealthEffectOffset_Y;          // +0xac C2DVector::Y
    float            HealthBarHealthIncreaseEffectOffset_X;  // +0xb0 C2DVector::X
    float            HealthBarHealthIncreaseEffectOffset_Y;  // +0xb4 C2DVector::Y
    long             HealthBarHealthDefaultEffect;           // +0xb8
    long             HealthBarHealthIncreaseEffect;          // +0xbc
    long             HealthBarHealthLevelUpEffect;           // +0xc0
    long             HealthBarHealthAdrenalineEffect;        // +0xc4
    long             HealthBarHealthBerserkEffect;           // +0xc8
    long             HealthBarHealthLowHealthEffect;         // +0xcc
    float            HealthBarHealthLowPercentage;           // +0xd0
    float            HealthBarHealthInnerOffset_X;           // +0xd4 C2DVector::X
    float            HealthBarHealthInnerOffset_Y;           // +0xd8 C2DVector::Y
    long             HealthBarHealthInnerGraphic;            // +0xdc
    long             HealthBarHealthEndGraphic;              // +0xe0
    float            HealthBarResurrectionOffset_X;          // +0xe4 C2DVector::X
    float            HealthBarResurrectionOffset_Y;          // +0xe8 C2DVector::Y
    unsigned char    HealthBarResurrectionColour[0x4];       // +0xec CRGBColour
    float            HealthBarStaminaBackOffset_X;           // +0xf0 C2DVector::X
    float            HealthBarStaminaBackOffset_Y;           // +0xf4 C2DVector::Y
    float            HealthBarStaminaOffset_X;               // +0xf8 C2DVector::X
    float            HealthBarStaminaOffset_Y;               // +0xfc C2DVector::Y
    long             HealthBarStaminaGraphic;                // +0x100
    float            HealthBarStaminaInnerOffset_X;          // +0x104 C2DVector::X
    float            HealthBarStaminaInnerOffset_Y;          // +0x108 C2DVector::Y
    long             HealthBarStaminaInnerGraphic;           // +0x10c
    long             HealthBarStaminaEndGraphic;             // +0x110
    float            HealthBarStaminaEffectOffset_X;         // +0x114 C2DVector::X
    float            HealthBarStaminaEffectOffset_Y;         // +0x118 C2DVector::Y
    float            HealthBarStaminaIncreaseEffectOffset_X; // +0x11c C2DVector::X
    float            HealthBarStaminaIncreaseEffectOffset_Y; // +0x120 C2DVector::Y
    float            HealthBarStaminaIncreaseEffectWidth;    // +0x124
    float            HealthBarStaminaIncreaseEffectSegmentWidth; // +0x128
    long             HealthBarStaminaDefaultEffect;          // +0x12c
    long             HealthBarStaminaIncreaseEffect;         // +0x130
    long             HealthBarStaminaIncreaseSegmentEffect;  // +0x134
    float            StealthEyePos_X;                        // +0x138 C2DVector::X
    float            StealthEyePos_Y;                        // +0x13c C2DVector::Y
    long             StealthEyeFriendGraphic;                // +0x140
    long             StealthEyeNeutralGraphic;               // +0x144
    long             StealthEyeEnemyGraphic;                 // +0x148
    long             StealthEyeQuestionMarkGraphic;          // +0x14c
    unsigned char    StealthEyeGraphicFrames[0xc];           // +0x150 vector<long,std::allocator<long>_>
    float            StealthEyeTextOffset_X;                 // +0x15c C2DVector::X
    float            StealthEyeTextOffset_Y;                 // +0x160 C2DVector::Y
    float            StealthEyeSecondsToOpen;                // +0x164
    float            StealthEyeSecondsToThrob;               // +0x168
    float            StealthEyeThrobScale;                   // +0x16c
    long             DPadRingsGraphic;                       // +0x170
    float            DPadRingsPos_X;                         // +0x174 C2DVector::X
    float            DPadRingsPos_Y;                         // +0x178 C2DVector::Y
    long             DPadRingsTopGraphic;                    // +0x17c
    float            DPadRingsTopOffset_X;                   // +0x180 C2DVector::X
    float            DPadRingsTopOffset_Y;                   // +0x184 C2DVector::Y
    long             DPadRingsExtendGraphic;                 // +0x188
    unsigned char    DPadRingsChargeGraphics[0xc];           // +0x18c vector<long,std::allocator<long>_>
    unsigned char    DPadRingsChargeOffsets[0xc];            // +0x198 vector<C2DVector,std::allocator<C2DVector>_>
    unsigned char    DPadRingsChargeAngles[0xc];             // +0x1a4 vector<float,std::allocator<float>_>
    long             DPadRingsFavouriteGraphic;              // +0x1b0
    long             DPadRingsTopFavouriteGraphic;           // +0x1b4
    long             DPadRingsTopAggressiveGraphic;          // +0x1b8
    long             DPadGuildSealLevelUpGraphic;            // +0x1bc
    float            DPadGuildSealTooltipOffset_X;           // +0x1c0 C2DVector::X
    float            DPadGuildSealTooltipOffset_Y;           // +0x1c4 C2DVector::Y
    float            DPadMiddleOffset_X;                     // +0x1c8 C2DVector::X
    float            DPadMiddleOffset_Y;                     // +0x1cc C2DVector::Y
    long             DPadArrowUpGraphic;                     // +0x1d0
    long             DPadArrowUpDepGraphic;                  // +0x1d4
    long             DPadArrowRightGraphic;                  // +0x1d8
    long             DPadArrowRightDepGraphic;               // +0x1dc
    long             DPadArrowDownGraphic;                   // +0x1e0
    long             DPadArrowDownDepGraphic;                // +0x1e4
    long             DPadArrowLeftGraphic;                   // +0x1e8
    long             DPadArrowLeftDepGraphic;                // +0x1ec
    long             DPadGuildSealRecallGraphic;             // +0x1f0
    long             GuildSealLevelUpGraphic;                // +0x1f4
    long             GuildSealQuestGraphic;                  // +0x1f8
    long             GuildSealRecallGraphic;                 // +0x1fc
    float            GuildSealLevelUpOffset_X;               // +0x200 C2DVector::X
    float            GuildSealLevelUpOffset_Y;               // +0x204 C2DVector::Y
    float            GuildSealMainLevelUpOffset_X;           // +0x208 C2DVector::X
    float            GuildSealMainLevelUpOffset_Y;           // +0x20c C2DVector::Y
    long             ABXYRingsGraphic;                       // +0x210
    float            ABXYRingsPos_X;                         // +0x214 C2DVector::X
    float            ABXYRingsPos_Y;                         // +0x218 C2DVector::Y
    long             ABXYRingsAlpha;                         // +0x21c
    long             ABXYRingsTopGraphic;                    // +0x220
    float            ABXYRingsTopOffset_X;                   // +0x224 C2DVector::X
    float            ABXYRingsTopOffset_Y;                   // +0x228 C2DVector::Y
    long             ABXYMiddleGraphic;                      // +0x22c
    float            ABXYMiddleOffset_X;                     // +0x230 C2DVector::X
    float            ABXYMiddleOffset_Y;                     // +0x234 C2DVector::Y
    long             ABXYMiddleUpGraphic;                    // +0x238
    long             ABXYMiddleRightGraphic;                 // +0x23c
    long             ABXYMiddleDownGraphic;                  // +0x240
    long             ABXYMiddleLeftGraphic;                  // +0x244
    long             ABXYRingsFavouriteGraphic;              // +0x248
    long             ABXYRingsTopFavouriteGraphic;           // +0x24c
    long             WhiteButtonGraphic;                     // +0x250
    float            WhiteButtonPos_X;                       // +0x254 C2DVector::X
    float            WhiteButtonPos_Y;                       // +0x258 C2DVector::Y
    float            WhiteButtonIconOffset_X;                // +0x25c C2DVector::X
    float            WhiteButtonIconOffset_Y;                // +0x260 C2DVector::Y
    float            WhiteButtonTooltipOffset_X;             // +0x264 C2DVector::X
    float            WhiteButtonTooltipOffset_Y;             // +0x268 C2DVector::Y
    long             BlackButtonGraphic;                     // +0x26c
    float            BlackButtonPos_X;                       // +0x270 C2DVector::X
    float            BlackButtonPos_Y;                       // +0x274 C2DVector::Y
    float            BlackButtonIconOffset_X;                // +0x278 C2DVector::X
    float            BlackButtonIconOffset_Y;                // +0x27c C2DVector::Y
    float            BlackButtonTooltipOffset_X;             // +0x280 C2DVector::X
    float            BlackButtonTooltipOffset_Y;             // +0x284 C2DVector::Y
    long             TextBoxTLGraphic;                       // +0x288
    long             TextBoxTMGraphic;                       // +0x28c
    long             TextBoxTRGraphic;                       // +0x290
    long             TextBoxMLGraphic;                       // +0x294
    long             TextBoxMRGraphic;                       // +0x298
    long             TextBoxBLGraphic;                       // +0x29c
    long             TextBoxBMGraphic;                       // +0x2a0
    long             TextBoxBRGraphic;                       // +0x2a4
    long             TextBoxBackGraphic;                     // +0x2a8
    float            TextBoxMaxWidth;                        // +0x2ac
    float            TextBoxMinWidth;                        // +0x2b0
    float            TextBoxMaxHeight;                       // +0x2b4
    float            TextBoxMinHeight;                       // +0x2b8
    float            TextBoxBorderWidth;                     // +0x2bc
    float            TextBoxBorderHeight;                    // +0x2c0
    float            TextBoxCutsceneSecondsBeforeSkip;       // +0x2c4
    float            StatBoxMaxWidth;                        // +0x2c8
    long             StatBoxMiddleGraphic;                   // +0x2cc
    float            StatBoxLeftOffset_X;                    // +0x2d0 C2DVector::X
    float            StatBoxLeftOffset_Y;                    // +0x2d4 C2DVector::Y
    float            StatBoxRightOffset_X;                   // +0x2d8 C2DVector::X
    float            StatBoxRightOffset_Y;                   // +0x2dc C2DVector::Y
    long             StatBoxStartGraphic;                    // +0x2e0
    long             StatBoxEndGraphic;                      // +0x2e4
    long             StatBoxGoldGraphic;                     // +0x2e8
    long             StatBoxGoldGainEffect;                  // +0x2ec
    long             StatBoxGoldLossEffect;                  // +0x2f0
    float            ClockPos_X;                             // +0x2f4 C2DVector::X
    float            ClockPos_Y;                             // +0x2f8 C2DVector::Y
    long             ClockFaceGraphic;                       // +0x2fc
    long             ClockHandGraphic;                       // +0x300
    float            ClockRingPos_X;                         // +0x304 C2DVector::X
    float            ClockRingPos_Y;                         // +0x308 C2DVector::Y
    long             ClockRingGraphic;                       // +0x30c
    float            ModePos_X;                              // +0x310 C2DVector::X
    float            ModePos_Y;                              // +0x314 C2DVector::Y
    float            ModeOffset_X;                           // +0x318 C2DVector::X
    float            ModeOffset_Y;                           // +0x31c C2DVector::Y
    float            ModeInnerOffset_X;                      // +0x320 C2DVector::X
    float            ModeInnerOffset_Y;                      // +0x324 C2DVector::Y
    long             ModeBorderGraphic;                      // +0x328
    long             ModeLockOffGraphic;                     // +0x32c
    long             ModeLockOnGraphic;                      // +0x330
    long             ModeSneakOffGraphic;                    // +0x334
    long             ModeSneakOnGraphic;                     // +0x338
    long             ModeSafetyOffGraphic;                   // +0x33c
    long             ModeSafetyOnGraphic;                    // +0x340
    float            ModeTextOffset_X;                       // +0x344 C2DVector::X
    float            ModeTextOffset_Y;                       // +0x348 C2DVector::Y
    float            CombatPos_X;                            // +0x34c C2DVector::X
    float            CombatPos_Y;                            // +0x350 C2DVector::Y
    float            CombatLockedOffset_X;                   // +0x354 C2DVector::X
    float            CombatLockedOffset_Y;                   // +0x358 C2DVector::Y
    unsigned char    CombatLockedGraphics[0xc];              // +0x35c vector<long,std::allocator<long>_>
    float            CombatRingOffset_X;                     // +0x368 C2DVector::X
    float            CombatRingOffset_Y;                     // +0x36c C2DVector::Y
    long             CombatRingGraphic;                      // +0x370
    float            CombatCurrentOffset_X;                  // +0x374 C2DVector::X
    float            CombatCurrentOffset_Y;                  // +0x378 C2DVector::Y
    float            CombatCurrentTextOffset_X;              // +0x37c C2DVector::X
    float            CombatCurrentTextOffset_Y;              // +0x380 C2DVector::Y
    unsigned char    CombatCountOffsets[0xc];                // +0x384 vector<C2DVector,std::allocator<C2DVector>_>
    long             CombatCountEmptyGraphic;                // +0x390
    unsigned char    CombatCountGraphics[0xc];               // +0x394 vector<long,std::allocator<long>_>
    unsigned char    CombatRingGraphics[0xc];                // +0x3a0 vector<long,std::allocator<long>_>
    long             CombatRingBlackGraphic;                 // +0x3ac
    long             CombatRingWhiteGraphic;                 // +0x3b0
    long             CombatCrossGraphic;                     // +0x3b4
    float            CombatCrossOffset_X;                    // +0x3b8 C2DVector::X
    float            CombatCrossOffset_Y;                    // +0x3bc C2DVector::Y
    float            CombatMiddleOffset_X;                   // +0x3c0 C2DVector::X
    float            CombatMiddleOffset_Y;                   // +0x3c4 C2DVector::Y
    float            CombatMiddleMinWidth;                   // +0x3c8
    long             CombatMiddleGraphic;                    // +0x3cc
    long             CombatEndGraphic;                       // +0x3d0
    float            ExperiencePos_X;                        // +0x3d4 C2DVector::X
    float            ExperiencePos_Y;                        // +0x3d8 C2DVector::Y
    long             ExperienceGraphic;                      // +0x3dc
    long             ExperienceGeneralGraphic;               // +0x3e0
    long             ExperienceSkillGraphic;                 // +0x3e4
    long             ExperienceStrengthGraphic;              // +0x3e8
    long             ExperienceWillGraphic;                  // +0x3ec
    float            ExperienceTextOffset_X;                 // +0x3f0 C2DVector::X
    float            ExperienceTextOffset_Y;                 // +0x3f4 C2DVector::Y
    unsigned char    ExperienceTextColour[0x4];              // +0x3f8 CRGBColour
    float            ExperienceMiddleOffset_X;               // +0x3fc C2DVector::X
    float            ExperienceMiddleOffset_Y;               // +0x400 C2DVector::Y
    float            ExperienceMiddleMinWidth;               // +0x404
    long             ExperienceMiddleGraphic;                // +0x408
    long             ExperienceEndGraphic;                   // +0x40c
    float            CrimePos_X;                             // +0x410 C2DVector::X
    float            CrimePos_Y;                             // +0x414 C2DVector::Y
    float            CrimeTextOffset_X;                      // +0x418 C2DVector::X
    float            CrimeTextOffset_Y;                      // +0x41c C2DVector::Y
    unsigned char    CrimeTextColour[0x4];                   // +0x420 CRGBColour
    unsigned char    CrimeTextAlertColour[0x4];              // +0x424 CRGBColour
    long             CrimeWarningGraphic;                    // +0x428
    long             CrimeCriminalGraphic;                   // +0x42c
    long             CrimeBarGraphic;                        // +0x430
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CRIME
    C2DVector CrimeBarIconOffset;
#else
    float            CrimeBarIconOffset_X;                   // +0x434 C2DVector::X
    float            CrimeBarIconOffset_Y;                   // +0x438 C2DVector::Y
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CRIME
    C2DVector CrimeBarBorderOffset;
#else
    float            CrimeBarBorderOffset_X;                 // +0x43c C2DVector::X
    float            CrimeBarBorderOffset_Y;                 // +0x440 C2DVector::Y
#endif
    unsigned char    CrosshairOffsets[0xc];                  // +0x444 vector<C2DVector,std::allocator<C2DVector>_>
    unsigned char    CrosshairGraphics[0xc];                 // +0x450 vector<long,std::allocator<long>_>
    unsigned char    CrosshairGreenGraphics[0xc];            // +0x45c vector<long,std::allocator<long>_>
    long             MiniGameFishingLeftGraphic;             // +0x468
    long             MiniGameFishingRightGraphic;            // +0x46c
    long             MiniGameBettingGraphic;                 // +0x470
    long             MiniGameDiggingGraphic;                 // +0x474
    long             MiniGamePickpocketGraphic;              // +0x478
    long             MiniGamePicklockGraphic;                // +0x47c
    long             MiniGameStealGraphic;                   // +0x480
    long             MiniGameTrophyGotGraphic;               // +0x484
    long             MiniGameTrophyLeftGraphic;              // +0x488
    long             SmackEffect;                            // +0x48c
    long             SmackAlphaFadePerFrame;                 // +0x490
    long             SmackAlphaStartValue;                   // +0x494
    long             SmackAlphaEndValue;                     // +0x498
    float            SmackScaleFactorPerFrame;               // +0x49c
    float            SmackTimeToRotateSeconds;               // +0x4a0
    float            MoneyPos_X;                             // +0x4a4 C2DVector::X
    float            MoneyPos_Y;                             // +0x4a8 C2DVector::Y
    float            MoneyTextOffset_X;                      // +0x4ac C2DVector::X
    float            MoneyTextOffset_Y;                      // +0x4b0 C2DVector::Y
    float            MoneyTextRightOffset_X;                 // +0x4b4 C2DVector::X
    float            MoneyTextRightOffset_Y;                 // +0x4b8 C2DVector::Y
    float            MoneyWidth;                             // +0x4bc
    unsigned char    MoneyTextColour[0x4];                   // +0x4c0 CRGBColour
    unsigned char    MoneyIncreaseTextColour[0x4];           // +0x4c4 CRGBColour
    unsigned char    MoneyDecreaseTextColour[0x4];           // +0x4c8 CRGBColour
    float            MoneyChangeStartOffset_X;               // +0x4cc C2DVector::X
    float            MoneyChangeStartOffset_Y;               // +0x4d0 C2DVector::Y
    float            MoneyChangeEndOffset_X;                 // +0x4d4 C2DVector::X
    float            MoneyChangeEndOffset_Y;                 // +0x4d8 C2DVector::Y
    float            MoneyChangeTextSpeed;                   // +0x4dc
    CCharStringData* StatBarsFontName_PStringData;           // +0x4e0 CCharString::PStringData
    float            SecondsForStatsBarsToAppear;            // +0x4e4
    float            SecondsBeforeStatsBackBarMoves;         // +0x4e8
    float            SecondsToShowStatsBars;                 // +0x4ec
    float            SecondsForStatsBarsToDisappear;         // +0x4f0
    float            StatUpdatePos_X;                        // +0x4f4 C2DVector::X
    float            StatUpdatePos_Y;                        // +0x4f8 C2DVector::Y
    float            StatUpdateMoralityGoodPos_X;            // +0x4fc C2DVector::X
    float            StatUpdateMoralityGoodPos_Y;            // +0x500 C2DVector::Y
    float            StatUpdateMoralityEvilPos_X;            // +0x504 C2DVector::X
    float            StatUpdateMoralityEvilPos_Y;            // +0x508 C2DVector::Y
    float            StatUpdateRenownPos_X;                  // +0x50c C2DVector::X
    float            StatUpdateRenownPos_Y;                  // +0x510 C2DVector::Y
    float            StatUpdateTextOffset_X;                 // +0x514 C2DVector::X
    float            StatUpdateTextOffset_Y;                 // +0x518 C2DVector::Y
    unsigned char    StatUpdateTextColour[0x4];              // +0x51c CRGBColour
    float            StatUpdateDisplayDuration;              // +0x520
    float            StatUpdateWaitingDuration;              // +0x524
    float            StatUpdateEffectOffset_X;               // +0x528 C2DVector::X
    float            StatUpdateEffectOffset_Y;               // +0x52c C2DVector::Y
    long             StatUpdateMoralityGoodGraphic;          // +0x530
    long             StatUpdateMoralityEvilGraphic;          // +0x534
    long             StatUpdateMoralityGoodEffect;           // +0x538
    long             StatUpdateMoralityEvilEffect;           // +0x53c
    unsigned char    StatUpdateColours[0xc];                 // +0x540 vector<CRGBColour,std::allocator<CRGBColour>_>
    unsigned char    StatUpdateGraphics[0xc];                // +0x54c vector<long,std::allocator<long>_>
    unsigned char    StatUpdateEffects[0xc];                 // +0x558 vector<long,std::allocator<long>_>
    float            AutoPickupPos_X;                        // +0x564 C2DVector::X
    float            AutoPickupPos_Y;                        // +0x568 C2DVector::Y
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_QUESTINFO
    // Opt-in (chunk 898, row 0x00654438 NPlayerGui::CDrawQuestInfo::Draw): QuestInfoPos as the C2DVector it is (same offset; the row
    // passes it by reference to GFAnchorToTopRight 0x00643CA1).
    C2DVector        QuestInfoPos;                           // +0x56c
#else
    float            QuestInfoPos_X;                         // +0x56c C2DVector::X
    float            QuestInfoPos_Y;                         // +0x570 C2DVector::Y
#endif
    float            QuestInfoBarOffsetX;                    // +0x574
    long             QuestInfoGraphicWidth;                  // +0x578
    long             QuestInfoGraphicHeight;                 // +0x57c
    float            QuestInfoGraphicMinHeight;              // +0x580
    float            QuestInfoSecondsToScroll;               // +0x584
    float            QuestInfoSecondsToAppear;               // +0x588
    unsigned char    QuestInfoTurncoatColour[0x4];           // +0x58c CRGBColour
    long             QuestInfoTickGraphic;                   // +0x590
    float            OracleSymbolPos_X;                      // +0x594 C2DVector::X
    float            OracleSymbolPos_Y;                      // +0x598 C2DVector::Y
    float            OracleSymbolOffset_X;                   // +0x59c C2DVector::X
    float            OracleSymbolOffset_Y;                   // +0x5a0 C2DVector::Y
    float            TextBoxTextAreaTLPos_X;                 // +0x5a4 C2DVector::X
    float            TextBoxTextAreaTLPos_Y;                 // +0x5a8 C2DVector::Y
    float            TextBoxTextAreaBRPos_X;                 // +0x5ac C2DVector::X
    float            TextBoxTextAreaBRPos_Y;                 // +0x5b0 C2DVector::Y
    unsigned char    TextBoxTextColour[0x4];                 // +0x5b4 CRGBColour
    unsigned char    TextBoxTextGameInfoColour[0x4];         // +0x5b8 CRGBColour
    unsigned char    TextBoxTextGameActionColour[0x4];       // +0x5bc CRGBColour
    float            TextBoxButtonGraphicOffset_X;           // +0x5c0 C2DVector::X
    float            TextBoxButtonGraphicOffset_Y;           // +0x5c4 C2DVector::Y
    float            TextBoxButtonOffsetY;                   // +0x5c8
    float            TextBoxButtonInBoxOffsetY;              // +0x5cc
    float            TextBoxButtonGapWidth;                  // +0x5d0
    CCharStringData* TextBoxButtonTextFontName_PStringData;  // +0x5d4 CCharString::PStringData
    long             TextBoxConfirmGraphic;                  // +0x5d8
    long             TextBoxCancelGraphic;                   // +0x5dc
    long             TextBoxThirdGraphic;                    // +0x5e0
    long             TextBoxSkipCutsceneGraphic;             // +0x5e4
    CCharStringData* TextBoxButtonASoundCriteria_PStringData; // +0x5e8 CCharString::PStringData
    CCharStringData* TextBoxButtonBSoundCriteria_PStringData; // +0x5ec CCharString::PStringData
    long             TextBoxHugeButtonGraphic;               // +0x5f0
    long             TextBoxHugeMouseButtonGraphic;          // +0x5f4
    long             TextBoxHugeMouseButtonLeftGraphic;      // +0x5f8
    float            TextBoxHugeButtonOffset_X;              // +0x5fc C2DVector::X
    float            TextBoxHugeButtonOffset_Y;              // +0x600 C2DVector::Y
    float            TextBoxHugeButtonLeftOffset_X;          // +0x604 C2DVector::X
    float            TextBoxHugeButtonLeftOffset_Y;          // +0x608 C2DVector::Y
    float            TextBoxFishingReelTextPos_X;            // +0x60c C2DVector::X
    float            TextBoxFishingReelTextPos_Y;            // +0x610 C2DVector::Y
    float            TextBoxFishingReelGraphicOffset_X;      // +0x614 C2DVector::X
    float            TextBoxFishingReelGraphicOffset_Y;      // +0x618 C2DVector::Y
    float            TextBoxBettingGraphicPos_X;             // +0x61c C2DVector::X
    float            TextBoxBettingGraphicPos_Y;             // +0x620 C2DVector::Y
    float            TextBoxBettingUpOffset_X;               // +0x624 C2DVector::X
    float            TextBoxBettingUpOffset_Y;               // +0x628 C2DVector::Y
    float            TextBoxBettingDownOffset_X;             // +0x62c C2DVector::X
    float            TextBoxBettingDownOffset_Y;             // +0x630 C2DVector::Y
    float            TextBoxBettingLeftOffset_X;             // +0x634 C2DVector::X
    float            TextBoxBettingLeftOffset_Y;             // +0x638 C2DVector::Y
    float            TextBoxBettingRightOffset_X;            // +0x63c C2DVector::X
    float            TextBoxBettingRightOffset_Y;            // +0x640 C2DVector::Y
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CONTAINERITEM
    CCharString      ReceiveItemsSoundCriteria;              // +0x644
#else
    CCharStringData* ReceiveItemsSoundCriteria_PStringData;  // +0x644 CCharString::PStringData
#endif
    long             ControllerAGraphic;                     // +0x648
    long             ControllerBGraphic;                     // +0x64c
    long             ControllerXGraphic;                     // +0x650
    long             ControllerYGraphic;                     // +0x654
    long             ControllerDPadGraphic;                  // +0x658
    long             ControllerDPadDownGraphic;              // +0x65c
    long             ControllerDPadLeftGraphic;              // +0x660
    long             ControllerDPadRightGraphic;             // +0x664
    long             ControllerDPadUpGraphic;                // +0x668
    long             ControllerThumbLeftGraphic;             // +0x66c
    long             ControllerThumbRightGraphic;            // +0x670
    long             ControllerThumbClickLeftGraphic;        // +0x674
    long             ControllerThumbClickRightGraphic;       // +0x678
    long             ControllerBackGraphic;                  // +0x67c
    long             ControllerStartGraphic;                 // +0x680
    long             ControllerTriggerLeftGraphic;           // +0x684
    long             ControllerTriggerRightGraphic;          // +0x688
    long             ControllerTriggerBlackGraphic;          // +0x68c
    long             ControllerTriggerWhiteGraphic;          // +0x690
    float            ControllerGraphicOffset_X;              // +0x694 C2DVector::X
    float            ControllerGraphicOffset_Y;              // +0x698 C2DVector::Y
    float            ControllerGraphicTextOffset_X;          // +0x69c C2DVector::X
    float            ControllerGraphicTextOffset_Y;          // +0x6a0 C2DVector::Y
    float            ControllerClickGraphicTextOffset_X;     // +0x6a4 C2DVector::X
    float            ControllerClickGraphicTextOffset_Y;     // +0x6a8 C2DVector::Y
    float            ControllerTriggerGraphicTextOffset_X;   // +0x6ac C2DVector::X
    float            ControllerTriggerGraphicTextOffset_Y;   // +0x6b0 C2DVector::Y
    float            MenuConfirmPos_X;                       // +0x6b4 C2DVector::X
    float            MenuConfirmPos_Y;                       // +0x6b8 C2DVector::Y
    float            MenuConfirmTextPos_X;                   // +0x6bc C2DVector::X
    float            MenuConfirmTextPos_Y;                   // +0x6c0 C2DVector::Y
    long             MenuConfirmGraphic;                     // +0x6c4
    float            MenuCancelPos_X;                        // +0x6c8 C2DVector::X
    float            MenuCancelPos_Y;                        // +0x6cc C2DVector::Y
    float            MenuCancelTextPos_X;                    // +0x6d0 C2DVector::X
    float            MenuCancelTextPos_Y;                    // +0x6d4 C2DVector::Y
    long             MenuCancelGraphic;                      // +0x6d8
    long             QuickAccessDPadGraphic;                 // +0x6dc
    long             QuickAccessMenuGraphic;                 // +0x6e0
    long             QuickAccessLampEffect;                  // +0x6e4
    long             QuickAccessGuildSealEffect;             // +0x6e8
    long             QuickAccessMainGuildSealEffect;         // +0x6ec
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_QUICKACCESSEFFECTOFFSET
    C2DVector        QuickAccessEffectOffset;                // +0x6f0 (row 0x0064546F opt-in)
#else
    float            QuickAccessEffectOffset_X;              // +0x6f0 C2DVector::X
    float            QuickAccessEffectOffset_Y;              // +0x6f4 C2DVector::Y
#endif
    float            QuickAccessAbilityCrossOffset_X;        // +0x6f8 C2DVector::X
    float            QuickAccessAbilityCrossOffset_Y;        // +0x6fc C2DVector::Y
    long             HotBarSingleGraphic;                    // +0x700
    long             HotBarMainGraphic;                      // +0x704
    unsigned char    HotBarEndGraphics[0xc];                 // +0x708 vector<long,std::allocator<long>_>
    float            HotBarOffset_X;                         // +0x714 C2DVector::X
    float            HotBarOffset_Y;                         // +0x718 C2DVector::Y
    float            HotBarEndOffset_X;                      // +0x71c C2DVector::X
    float            HotBarEndOffset_Y;                      // +0x720 C2DVector::Y
    long             HotBarItemWidth;                        // +0x724
    unsigned char    QuickAccessItemButtons[0xc];            // +0x728 vector<CQuickAccessItemButtonGuiDef,std::allocator<CQuickAccessItemButtonGuiDef>_>
    unsigned char    ContextSensitiveItemButtons[0xc];       // +0x734 vector<CQuickAccessItemButtonGuiDef,std::allocator<CQuickAccessItemButtonGuiDef>_>
    long             TargetingCursorSectionEnemyEmptyGraphic; // +0x740
    long             CompassGraphic;                         // +0x744
    float            CompassPos_X;                           // +0x748 C2DVector::X
    float            CompassPos_Y;                           // +0x74c C2DVector::Y
    long             CompassShadowGraphic;                   // +0x750
    float            CompassShadowOffset_X;                  // +0x754 C2DVector::X
    float            CompassShadowOffset_Y;                  // +0x758 C2DVector::Y
    long             AbilityButtonTalkGraphic;               // +0x75c
    long             AbilityButtonActivateGraphic;           // +0x760
    long             AbilityButtonBlockGraphic;              // +0x764
    long             AbilityButtonUnarmedGraphic;            // +0x768
    long             AbilityButtonMeleeGraphic;              // +0x76c
    long             AbilityButtonRangedGraphic;             // +0x770
    long             AbilityButtonSheatheAxeGraphic;         // +0x774
    long             AbilityButtonSheatheBowGraphic;         // +0x778
    long             AbilityButtonSheatheMaceGraphic;        // +0x77c
    long             AbilityButtonSheatheStickGraphic;       // +0x780
    long             AbilityButtonSheatheSwordGraphic;       // +0x784
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_FLOURISH
    // Retail opt-in (wf3, row 0x00646580 NPlayerGui::CDrawMeleeActionButtonEffects::Draw): Ego_r.pdb types both members C2DVector; the row
    // passes def+0x788 whole to GFAnchorToBottomRight (`lea edx,[edi+788h]`) and adds def+0x794 with C2DVector::operator+. Same layout.
    C2DVector        AbilityButtonFlourishEffectPos;         // +0x788
    long             AbilityButtonFlourishGraphic;           // +0x790
    C2DVector        AbilityButtonFlourishGraphicOffset;     // +0x794
#else
    float            AbilityButtonFlourishEffectPos_X;       // +0x788 C2DVector::X
    float            AbilityButtonFlourishEffectPos_Y;       // +0x78c C2DVector::Y
    long             AbilityButtonFlourishGraphic;           // +0x790
    float            AbilityButtonFlourishGraphicOffset_X;   // +0x794 C2DVector::X
    float            AbilityButtonFlourishGraphicOffset_Y;   // +0x798 C2DVector::Y
#endif
    long             ABXYButtonMiddleGraphic;                // +0x79c
    float            ABXYAbilityLevelInitialOffset_X;        // +0x7a0 C2DVector::X
    float            ABXYAbilityLevelInitialOffset_Y;        // +0x7a4 C2DVector::Y
    float            ABXYAbilityLevelOffset_X;               // +0x7a8 C2DVector::X
    float            ABXYAbilityLevelOffset_Y;               // +0x7ac C2DVector::Y
    long             ABXYAbilityUnavailableGraphic;          // +0x7b0
    long             ABXYAbilityUncastableGraphic;           // +0x7b4
    long             ABXYAbilitySwitchGraphic;               // +0x7b8
    long             ABXYAbilityShieldOffGraphic;            // +0x7bc
    long             ABXYRunGraphic;                         // +0x7c0
    long             ABXYTargetingEnterGraphic;              // +0x7c4
    long             ABXYTargetingCancelGraphic;             // +0x7c8
    float            ABXYButtonFadeDurationSeconds;          // +0x7cc
    long             TargetingBorderLeftGraphic;             // +0x7d0
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_TARGETING
    C2DVector        TargetingBorderLeftPos;                 // +0x7d4 (the two C2DVector members as such: the row passes the right one by reference)
    long             TargetingBorderRightGraphic;            // +0x7dc
    C2DVector        TargetingBorderRightPos;                // +0x7e0
#else
    float            TargetingBorderLeftPos_X;               // +0x7d4 C2DVector::X
    float            TargetingBorderLeftPos_Y;               // +0x7d8 C2DVector::Y
    long             TargetingBorderRightGraphic;            // +0x7dc
    float            TargetingBorderRightPos_X;              // +0x7e0 C2DVector::X
    float            TargetingBorderRightPos_Y;              // +0x7e4 C2DVector::Y
#endif
    long             InteractButtonBorderGraphic;            // +0x7e8
    float            InteractButtonBorderOffset_X;           // +0x7ec C2DVector::X
    float            InteractButtonBorderOffset_Y;           // +0x7f0 C2DVector::Y
    float            InteractButtonTooltipOffset_X;          // +0x7f4 C2DVector::X
    float            InteractButtonTooltipOffset_Y;          // +0x7f8 C2DVector::Y
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_ABILITYBUTTONS
    std::vector<CAbilityButtonGuiDef> AbilityButtons;                  // +0x7fc (chunk 863 opt-in)
#else
    unsigned char    AbilityButtons[0xc];                    // +0x7fc vector<CAbilityButtonGuiDef,std::allocator<CAbilityButtonGuiDef>_>
#endif
    unsigned char    SpecialAbilityButtons[0xc];             // +0x808 vector<CAbilityButtonGuiDef,std::allocator<CAbilityButtonGuiDef>_>
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_DAMAGE
    C2DVector        DigitPos;                               // +0x814 (chunk 2043 opt-in)
    C2DVector        DigitHeroPos;                           // +0x81c
    C2DVector        DigitHeroOffset;                        // +0x824
    std::vector<long> DigitGraphics;                         // +0x82c
#else
    float            DigitPos_X;                             // +0x814 C2DVector::X
    float            DigitPos_Y;                             // +0x818 C2DVector::Y
    float            DigitHeroPos_X;                         // +0x81c C2DVector::X
    float            DigitHeroPos_Y;                         // +0x820 C2DVector::Y
    float            DigitHeroOffset_X;                      // +0x824 C2DVector::X
    float            DigitHeroOffset_Y;                      // +0x828 C2DVector::Y
    unsigned char    DigitGraphics[0xc];                     // +0x82c vector<long,std::allocator<long>_>
#endif
    float            RegionDisplayPos_X;                     // +0x838 C2DVector::X
    float            RegionDisplayPos_Y;                     // +0x83c C2DVector::Y
    float            InfoDisplayPos_X;                       // +0x840 C2DVector::X
    float            InfoDisplayPos_Y;                       // +0x844 C2DVector::Y
    long             HeroSprintBarLeftGraphic;               // +0x848
    long             HeroSprintBarLeftGlowGraphic;           // +0x84c
    long             HeroSprintBarMiddleGraphic;             // +0x850
    long             HeroSprintBarMiddleGlowGraphic;         // +0x854
    long             HeroSprintBarRightGraphic;              // +0x858
    long             HeroSprintBarRightGlowGraphic;          // +0x85c
    long             HeroSprintBarInnerGraphic;              // +0x860
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_MINIGAME_OFFSET
    // Ego_r donor member at2232 is C2DVector; native00651655 takes def+864 then reads X/Y.
    C2DVector HeroSprintBarInnerGraphicOffset;
#else
    float            HeroSprintBarInnerGraphicOffset_X;      // +0x864 C2DVector::X
    float            HeroSprintBarInnerGraphicOffset_Y;      // +0x868 C2DVector::Y
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_TARGETING
    // Retail opt-in (chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): the seven highlight tables as the
    // STLport vectors they are (12 bytes each, same offsets), indexed by the cursor type; the row reads _M_start[type] of each.
    std::vector<CRGBColour> HighlightStartColour;            // +0x86c
    std::vector<CRGBColour> HighlightEndColour;              // +0x878
    std::vector<float>      HighlightStartWidthWorldSpace;   // +0x884
    std::vector<float>      HighlightEndWidthWorldSpace;     // +0x890
    std::vector<float>      HighlightStartWidthScreenSpace;  // +0x89c
    std::vector<float>      HighlightEndWidthScreenSpace;    // +0x8a8
    std::vector<long>       HighlightFadeSteps;              // +0x8b4
#else
    unsigned char    HighlightStartColour[0xc];              // +0x86c vector<CRGBColour,std::allocator<CRGBColour>_>
    unsigned char    HighlightEndColour[0xc];                // +0x878 vector<CRGBColour,std::allocator<CRGBColour>_>
    unsigned char    HighlightStartWidthWorldSpace[0xc];     // +0x884 vector<float,std::allocator<float>_>
    unsigned char    HighlightEndWidthWorldSpace[0xc];       // +0x890 vector<float,std::allocator<float>_>
    unsigned char    HighlightStartWidthScreenSpace[0xc];    // +0x89c vector<float,std::allocator<float>_>
    unsigned char    HighlightEndWidthScreenSpace[0xc];      // +0x8a8 vector<float,std::allocator<float>_>
    unsigned char    HighlightFadeSteps[0xc];                // +0x8b4 vector<long,std::allocator<long>_>
#endif
    float            NumberOfSecondsForContainerItemToReachFullSize; // +0x8c0
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CONTAINERITEM
    C2DVector        ContainerItemDisplayAreaTLPos;          // +0x8c4
    C2DVector        ContainerItemDisplayAreaBRPos;          // +0x8cc
#else
    float            ContainerItemDisplayAreaTLPos_X;        // +0x8c4 C2DVector::X
    float            ContainerItemDisplayAreaTLPos_Y;        // +0x8c8 C2DVector::Y
    float            ContainerItemDisplayAreaBRPos_X;        // +0x8cc C2DVector::X
    float            ContainerItemDisplayAreaBRPos_Y;        // +0x8d0 C2DVector::Y
#endif
    float            NumberOfSecondsForContainerItemToRotate; // +0x8d4
    float            NumberOfSecondsForContainerItemToStayAtFullSize; // +0x8d8
    unsigned char    ContainerItemDisplayBackgroundColour[0x4]; // +0x8dc CRGBColour
    float            ScreenMessageTextPos_X;                 // +0x8e0 C2DVector::X
    float            ScreenMessageTextPos_Y;                 // +0x8e4 C2DVector::Y
    unsigned char    ScreenMessageTextColour[0x4];           // +0x8e8 CRGBColour
    float            ScreenMessageTextDropShadowOffset_X;    // +0x8ec C2DVector::X
    float            ScreenMessageTextDropShadowOffset_Y;    // +0x8f0 C2DVector::Y
    unsigned char    ScreenMessageTextDropShadowColour[0x4]; // +0x8f4 CRGBColour
    CCharStringData* ScreenMessageFont_PStringData;          // +0x8f8 CCharString::PStringData
    float            ScreenMessageNextMessageTextOffset_X;   // +0x8fc C2DVector::X
    float            ScreenMessageNextMessageTextOffset_Y;   // +0x900 C2DVector::Y
    long             MaximumNumberOfScreenMessages;          // +0x904
    float            NumberOfSecondsScreenMessageStaysOnScreen; // +0x908
    long             NumberOfCharactersScreenMessageAddsPerFrame; // +0x90c
    unsigned char    TutorialText[0xc];                      // +0x910 vector<CCharString,std::allocator<CCharString>_>
    unsigned char    TutorialLogBookText[0xc];               // +0x91c vector<CCharString,std::allocator<CCharString>_>
    unsigned char    TutorialGuildSealGraphics[0xc];         // +0x928 vector<long,std::allocator<long>_>
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_SCRIPTSPRITES
    std::map<CCharString,long> ScriptSprites;                // +0x934 (retail opt-in, chunk 855)
#else
    unsigned char    ScriptSprites[0xc];                     // +0x934 map<CCharString,long,std::less<CCharString>,std::allocator<std::pair<CCharString_const_,long>_>_>
#endif
    unsigned char    GameActionValues[0xc];                  // +0x940 map<CCharString,EGameAction,std::less<CCharString>,std::allocator<std::pair<CCharString_const_,EGameAction>_>_>
    unsigned char    MiniMapGraphics[0xc];                   // +0x94c map<CCharString,long,std::less<CCharString>,std::allocator<std::pair<CCharString_const_,long>_>_>
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_MINIMAPMARKERGRAPHICS
    std::vector<long> MiniMapMarkerGraphics;                 // +0x958 (retail opt-in, wf12 row 0x0082B7E0)
#else
    unsigned char    MiniMapMarkerGraphics[0xc];             // +0x958 vector<long,std::allocator<long>_>
#endif
    float            MiniMapScreenOrigin_X;                  // +0x964 C2DVector::X
    float            MiniMapScreenOrigin_Y;                  // +0x968 C2DVector::Y
    float            MiniMapScreenSize_X;                    // +0x96c C2DVector::X
    float            MiniMapScreenSize_Y;                    // +0x970 C2DVector::Y
    long             MiniMapScreenRadius;                    // +0x974
    long             MiniMapTextureWidth;                    // +0x978
    long             MiniMapMarkerTextureWidth;              // +0x97c
    float            MiniMapWorldResolution;                 // +0x980
    unsigned char    MiniMapPassableColour[0x4];             // +0x984 CRGBColour
    unsigned char    MiniMapImpassableColour[0x4];           // +0x988 CRGBColour
    unsigned char    MiniMapWaterColour[0x4];                // +0x98c CRGBColour
    unsigned char    MiniMapMaplessColour[0x4];              // +0x990 CRGBColour
    unsigned char    MiniMapImpassableWaterColour[0x4];      // +0x994 CRGBColour
    unsigned long    MaxMinimapZoneColours;                  // +0x998
    unsigned long    MaxMinimapThemeColours;                 // +0x99c
    unsigned char    MinimapZoneColours[0xc];                // +0x9a0 vector<CRGBColour,std::allocator<CRGBColour>_>
    unsigned char    MinimapThemeColours[0xc];               // +0x9ac vector<CRGBColour,std::allocator<CRGBColour>_>
    float            RegionChangeTLOffset_X;                 // +0x9b8 C2DVector::X
    float            RegionChangeTLOffset_Y;                 // +0x9bc C2DVector::Y
    float            RegionChangeTMOffset_X;                 // +0x9c0 C2DVector::X
    float            RegionChangeTMOffset_Y;                 // +0x9c4 C2DVector::Y
    float            RegionChangeTROffset_X;                 // +0x9c8 C2DVector::X
    float            RegionChangeTROffset_Y;                 // +0x9cc C2DVector::Y
    float            RegionChangeBLOffset_X;                 // +0x9d0 C2DVector::X
    float            RegionChangeBLOffset_Y;                 // +0x9d4 C2DVector::Y
    float            RegionChangeBMOffset_X;                 // +0x9d8 C2DVector::X
    float            RegionChangeBMOffset_Y;                 // +0x9dc C2DVector::Y
    float            RegionChangeBROffset_X;                 // +0x9e0 C2DVector::X
    float            RegionChangeBROffset_Y;                 // +0x9e4 C2DVector::Y
    long             RegionChangeTLGraphic;                  // +0x9e8
    long             RegionChangeTMGraphic;                  // +0x9ec
    long             RegionChangeTRGraphic;                  // +0x9f0
    long             RegionChangeBLGraphic;                  // +0x9f4
    long             RegionChangeBMGraphic;                  // +0x9f8
    long             RegionChangeBRGraphic;                  // +0x9fc
    float            RegionChangeBorderLeftOffset_X;         // +0xa00 C2DVector::X
    float            RegionChangeBorderLeftOffset_Y;         // +0xa04 C2DVector::Y
    float            RegionChangeBorderRightOffset_X;        // +0xa08 C2DVector::X
    float            RegionChangeBorderRightOffset_Y;        // +0xa0c C2DVector::Y
    long             RegionChangeBorderLeftGraphic;          // +0xa10
    long             RegionChangeBorderRightGraphic;         // +0xa14
    long             RegionChangeGuildSealBorderGraphic;     // +0xa18
    float            RegionChangeGuildSealBorderOffset_X;    // +0xa1c C2DVector::X
    float            RegionChangeGuildSealBorderOffset_Y;    // +0xa20 C2DVector::Y
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_PROGRESS
    // Retail opt-in (chunk 890, row 0x00498490 CProgressDisplay::DrawRetailDisplay): the two STLport vector<long> members the
    // loading screen reads typed (same 12 bytes each): RegionChangeGuildSealGraphics +0xA24 (size (+0xA28 - +0xA24) >> 2,
    // element [GuildSealFrameIndex], 0x0049917B / 0x004992A4) and LoadProgressBackdropGraphics +0xA40 (elements 0..5 read
    // through the start word, 0x004986C4 .. 0x0049895A).
    std::vector<long> RegionChangeGuildSealGraphics;         // +0xa24
#else
    unsigned char    RegionChangeGuildSealGraphics[0xc];     // +0xa24 vector<long,std::allocator<long>_>
#endif
    long             LoadProgressBarLeftGraphic;             // +0xa30
    long             LoadProgressBarMidGraphic;              // +0xa34
    long             LoadProgressBarRightGraphic;            // +0xa38
    long             LoadProgressBarInnerGraphic;            // +0xa3c
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_PROGRESS
    std::vector<long> LoadProgressBackdropGraphics;          // +0xa40
#else
    unsigned char    LoadProgressBackdropGraphics[0xc];      // +0xa40 vector<long,std::allocator<long>_>
#endif
    float            TavernGameBlockTLOffset_X;              // +0xa4c C2DVector::X
    float            TavernGameBlockTLOffset_Y;              // +0xa50 C2DVector::Y
    float            TavernGameBlockTMOffset_X;              // +0xa54 C2DVector::X
    float            TavernGameBlockTMOffset_Y;              // +0xa58 C2DVector::Y
    float            TavernGameBlockTROffset_X;              // +0xa5c C2DVector::X
    float            TavernGameBlockTROffset_Y;              // +0xa60 C2DVector::Y
    float            TavernGameBlockBLOffset_X;              // +0xa64 C2DVector::X
    float            TavernGameBlockBLOffset_Y;              // +0xa68 C2DVector::Y
    float            TavernGameBlockBMOffset_X;              // +0xa6c C2DVector::X
    float            TavernGameBlockBMOffset_Y;              // +0xa70 C2DVector::Y
    float            TavernGameBlockBROffset_X;              // +0xa74 C2DVector::X
    float            TavernGameBlockBROffset_Y;              // +0xa78 C2DVector::Y
    long             TavernGameBlockTLGraphic;               // +0xa7c
    long             TavernGameBlockTMGraphic;               // +0xa80
    long             TavernGameBlockTRGraphic;               // +0xa84
    long             TavernGameBlockBLGraphic;               // +0xa88
    long             TavernGameBlockBMGraphic;               // +0xa8c
    long             TavernGameBlockBRGraphic;               // +0xa90
    CCharStringData* RegionGraphFileName_PStringData;        // +0xa94 CCharString::PStringData
    float            MouseCursorScaleX;                      // +0xa98
    float            MouseCursorScaleY;                      // +0xa9c
    long             MouseCursorGraphic;                     // +0xaa0
    long             MouseLMBGraphic;                        // +0xaa4
    long             MouseMMBGraphic;                        // +0xaa8
    long             MouseRMBGraphic;                        // +0xaac
    long             MouseOverlayGraphic;                    // +0xab0
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CPlayerGuiDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(1744, sizeof(CPlayerGuiDef) == 0xab4);
FABLE_STATIC_ASSERT_AT(1745, offsetof(CPlayerGuiDef, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(1746, offsetof(CPlayerGuiDef, InventoryNoMovementSound) == 0x3c);
FABLE_STATIC_ASSERT_AT(1747, offsetof(CPlayerGuiDef, SecondsToFadeWholeGui) == 0x40);
FABLE_STATIC_ASSERT_AT(1748, offsetof(CPlayerGuiDef, AlphaValueToFadeWholeGui) == 0x44);
FABLE_STATIC_ASSERT_AT(1749, offsetof(CPlayerGuiDef, AmbientColour) == 0x48);
FABLE_STATIC_ASSERT_AT(1750, offsetof(CPlayerGuiDef, DiffuseColour) == 0x4c);
FABLE_STATIC_ASSERT_AT(1751, offsetof(CPlayerGuiDef, BacklightColour) == 0x50);
FABLE_STATIC_ASSERT_AT(1752, offsetof(CPlayerGuiDef, DiffuseVector_X) == 0x54);
FABLE_STATIC_ASSERT_AT(1753, offsetof(CPlayerGuiDef, DiffuseVector_Y) == 0x58);
FABLE_STATIC_ASSERT_AT(1754, offsetof(CPlayerGuiDef, DiffuseVector_Z) == 0x5c);
FABLE_STATIC_ASSERT_AT(1755, offsetof(CPlayerGuiDef, GuildSealPos_X) == 0x60);
FABLE_STATIC_ASSERT_AT(1756, offsetof(CPlayerGuiDef, GuildSealPos_Y) == 0x64);
FABLE_STATIC_ASSERT_AT(1757, offsetof(CPlayerGuiDef, GuildSealFlashCycles) == 0x68);
FABLE_STATIC_ASSERT_AT(1758, offsetof(CPlayerGuiDef, GuildSealFlashCycleSeconds) == 0x6c);
FABLE_STATIC_ASSERT_AT(1759, offsetof(CPlayerGuiDef, GuildSealReminderTimeSeconds) == 0x70);
FABLE_STATIC_ASSERT_AT(1760, offsetof(CPlayerGuiDef, HealthBarPos_X) == 0x74);
FABLE_STATIC_ASSERT_AT(1761, offsetof(CPlayerGuiDef, HealthBarPos_Y) == 0x78);
FABLE_STATIC_ASSERT_AT(1762, offsetof(CPlayerGuiDef, HealthBarLeftGraphic) == 0x7c);
FABLE_STATIC_ASSERT_AT(1763, offsetof(CPlayerGuiDef, HealthBarMiddleOffset_X) == 0x80);
FABLE_STATIC_ASSERT_AT(1764, offsetof(CPlayerGuiDef, HealthBarMiddleOffset_Y) == 0x84);
FABLE_STATIC_ASSERT_AT(1765, offsetof(CPlayerGuiDef, HealthBarMiddleLength) == 0x88);
FABLE_STATIC_ASSERT_AT(1766, offsetof(CPlayerGuiDef, HealthBarMiddleGraphic) == 0x8c);
FABLE_STATIC_ASSERT_AT(1767, offsetof(CPlayerGuiDef, HealthBarRightGraphic) == 0x90);
FABLE_STATIC_ASSERT_AT(1768, offsetof(CPlayerGuiDef, HealthBarHealthOffset_X) == 0x94);
FABLE_STATIC_ASSERT_AT(1769, offsetof(CPlayerGuiDef, HealthBarHealthOffset_Y) == 0x98);
FABLE_STATIC_ASSERT_AT(1770, offsetof(CPlayerGuiDef, HealthBarHealthGraphic) == 0x9c);
FABLE_STATIC_ASSERT_AT(1771, offsetof(CPlayerGuiDef, HealthBarHealthEvilGraphic) == 0xa0);
FABLE_STATIC_ASSERT_AT(1772, offsetof(CPlayerGuiDef, HealthBarHealthGoodGraphic) == 0xa4);
FABLE_STATIC_ASSERT_AT(1773, offsetof(CPlayerGuiDef, HealthBarHealthEffectOffset_X) == 0xa8);
FABLE_STATIC_ASSERT_AT(1774, offsetof(CPlayerGuiDef, HealthBarHealthEffectOffset_Y) == 0xac);
FABLE_STATIC_ASSERT_AT(1775, offsetof(CPlayerGuiDef, HealthBarHealthIncreaseEffectOffset_X) == 0xb0);
FABLE_STATIC_ASSERT_AT(1776, offsetof(CPlayerGuiDef, HealthBarHealthIncreaseEffectOffset_Y) == 0xb4);
FABLE_STATIC_ASSERT_AT(1777, offsetof(CPlayerGuiDef, HealthBarHealthDefaultEffect) == 0xb8);
FABLE_STATIC_ASSERT_AT(1778, offsetof(CPlayerGuiDef, HealthBarHealthIncreaseEffect) == 0xbc);
FABLE_STATIC_ASSERT_AT(1779, offsetof(CPlayerGuiDef, HealthBarHealthLevelUpEffect) == 0xc0);
FABLE_STATIC_ASSERT_AT(1780, offsetof(CPlayerGuiDef, HealthBarHealthAdrenalineEffect) == 0xc4);
FABLE_STATIC_ASSERT_AT(1781, offsetof(CPlayerGuiDef, HealthBarHealthBerserkEffect) == 0xc8);
FABLE_STATIC_ASSERT_AT(1782, offsetof(CPlayerGuiDef, HealthBarHealthLowHealthEffect) == 0xcc);
FABLE_STATIC_ASSERT_AT(1783, offsetof(CPlayerGuiDef, HealthBarHealthLowPercentage) == 0xd0);
FABLE_STATIC_ASSERT_AT(1784, offsetof(CPlayerGuiDef, HealthBarHealthInnerOffset_X) == 0xd4);
FABLE_STATIC_ASSERT_AT(1785, offsetof(CPlayerGuiDef, HealthBarHealthInnerOffset_Y) == 0xd8);
FABLE_STATIC_ASSERT_AT(1786, offsetof(CPlayerGuiDef, HealthBarHealthInnerGraphic) == 0xdc);
FABLE_STATIC_ASSERT_AT(1787, offsetof(CPlayerGuiDef, HealthBarHealthEndGraphic) == 0xe0);
FABLE_STATIC_ASSERT_AT(1788, offsetof(CPlayerGuiDef, HealthBarResurrectionOffset_X) == 0xe4);
FABLE_STATIC_ASSERT_AT(1789, offsetof(CPlayerGuiDef, HealthBarResurrectionOffset_Y) == 0xe8);
FABLE_STATIC_ASSERT_AT(1790, offsetof(CPlayerGuiDef, HealthBarResurrectionColour) == 0xec);
FABLE_STATIC_ASSERT_AT(1791, offsetof(CPlayerGuiDef, HealthBarStaminaBackOffset_X) == 0xf0);
FABLE_STATIC_ASSERT_AT(1792, offsetof(CPlayerGuiDef, HealthBarStaminaBackOffset_Y) == 0xf4);
FABLE_STATIC_ASSERT_AT(1793, offsetof(CPlayerGuiDef, HealthBarStaminaOffset_X) == 0xf8);
FABLE_STATIC_ASSERT_AT(1794, offsetof(CPlayerGuiDef, HealthBarStaminaOffset_Y) == 0xfc);
FABLE_STATIC_ASSERT_AT(1795, offsetof(CPlayerGuiDef, HealthBarStaminaGraphic) == 0x100);
FABLE_STATIC_ASSERT_AT(1796, offsetof(CPlayerGuiDef, HealthBarStaminaInnerOffset_X) == 0x104);
FABLE_STATIC_ASSERT_AT(1797, offsetof(CPlayerGuiDef, HealthBarStaminaInnerOffset_Y) == 0x108);
FABLE_STATIC_ASSERT_AT(1798, offsetof(CPlayerGuiDef, HealthBarStaminaInnerGraphic) == 0x10c);
FABLE_STATIC_ASSERT_AT(1799, offsetof(CPlayerGuiDef, HealthBarStaminaEndGraphic) == 0x110);
FABLE_STATIC_ASSERT_AT(1800, offsetof(CPlayerGuiDef, HealthBarStaminaEffectOffset_X) == 0x114);
FABLE_STATIC_ASSERT_AT(1801, offsetof(CPlayerGuiDef, HealthBarStaminaEffectOffset_Y) == 0x118);
FABLE_STATIC_ASSERT_AT(1802, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffectOffset_X) == 0x11c);
FABLE_STATIC_ASSERT_AT(1803, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffectOffset_Y) == 0x120);
FABLE_STATIC_ASSERT_AT(1804, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffectWidth) == 0x124);
FABLE_STATIC_ASSERT_AT(1805, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffectSegmentWidth) == 0x128);
FABLE_STATIC_ASSERT_AT(1806, offsetof(CPlayerGuiDef, HealthBarStaminaDefaultEffect) == 0x12c);
FABLE_STATIC_ASSERT_AT(1807, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseEffect) == 0x130);
FABLE_STATIC_ASSERT_AT(1808, offsetof(CPlayerGuiDef, HealthBarStaminaIncreaseSegmentEffect) == 0x134);
FABLE_STATIC_ASSERT_AT(1809, offsetof(CPlayerGuiDef, StealthEyePos_X) == 0x138);
FABLE_STATIC_ASSERT_AT(1810, offsetof(CPlayerGuiDef, StealthEyePos_Y) == 0x13c);
FABLE_STATIC_ASSERT_AT(1811, offsetof(CPlayerGuiDef, StealthEyeFriendGraphic) == 0x140);
FABLE_STATIC_ASSERT_AT(1812, offsetof(CPlayerGuiDef, StealthEyeNeutralGraphic) == 0x144);
FABLE_STATIC_ASSERT_AT(1813, offsetof(CPlayerGuiDef, StealthEyeEnemyGraphic) == 0x148);
FABLE_STATIC_ASSERT_AT(1814, offsetof(CPlayerGuiDef, StealthEyeQuestionMarkGraphic) == 0x14c);
FABLE_STATIC_ASSERT_AT(1815, offsetof(CPlayerGuiDef, StealthEyeGraphicFrames) == 0x150);
FABLE_STATIC_ASSERT_AT(1816, offsetof(CPlayerGuiDef, StealthEyeTextOffset_X) == 0x15c);
FABLE_STATIC_ASSERT_AT(1817, offsetof(CPlayerGuiDef, StealthEyeTextOffset_Y) == 0x160);
FABLE_STATIC_ASSERT_AT(1818, offsetof(CPlayerGuiDef, StealthEyeSecondsToOpen) == 0x164);
FABLE_STATIC_ASSERT_AT(1819, offsetof(CPlayerGuiDef, StealthEyeSecondsToThrob) == 0x168);
FABLE_STATIC_ASSERT_AT(1820, offsetof(CPlayerGuiDef, StealthEyeThrobScale) == 0x16c);
FABLE_STATIC_ASSERT_AT(1821, offsetof(CPlayerGuiDef, DPadRingsGraphic) == 0x170);
FABLE_STATIC_ASSERT_AT(1822, offsetof(CPlayerGuiDef, DPadRingsPos_X) == 0x174);
FABLE_STATIC_ASSERT_AT(1823, offsetof(CPlayerGuiDef, DPadRingsPos_Y) == 0x178);
FABLE_STATIC_ASSERT_AT(1824, offsetof(CPlayerGuiDef, DPadRingsTopGraphic) == 0x17c);
FABLE_STATIC_ASSERT_AT(1825, offsetof(CPlayerGuiDef, DPadRingsTopOffset_X) == 0x180);
FABLE_STATIC_ASSERT_AT(1826, offsetof(CPlayerGuiDef, DPadRingsTopOffset_Y) == 0x184);
FABLE_STATIC_ASSERT_AT(1827, offsetof(CPlayerGuiDef, DPadRingsExtendGraphic) == 0x188);
FABLE_STATIC_ASSERT_AT(1828, offsetof(CPlayerGuiDef, DPadRingsChargeGraphics) == 0x18c);
FABLE_STATIC_ASSERT_AT(1829, offsetof(CPlayerGuiDef, DPadRingsChargeOffsets) == 0x198);
FABLE_STATIC_ASSERT_AT(1830, offsetof(CPlayerGuiDef, DPadRingsChargeAngles) == 0x1a4);
FABLE_STATIC_ASSERT_AT(1831, offsetof(CPlayerGuiDef, DPadRingsFavouriteGraphic) == 0x1b0);
FABLE_STATIC_ASSERT_AT(1832, offsetof(CPlayerGuiDef, DPadRingsTopFavouriteGraphic) == 0x1b4);
FABLE_STATIC_ASSERT_AT(1833, offsetof(CPlayerGuiDef, DPadRingsTopAggressiveGraphic) == 0x1b8);
FABLE_STATIC_ASSERT_AT(1834, offsetof(CPlayerGuiDef, DPadGuildSealLevelUpGraphic) == 0x1bc);
FABLE_STATIC_ASSERT_AT(1835, offsetof(CPlayerGuiDef, DPadGuildSealTooltipOffset_X) == 0x1c0);
FABLE_STATIC_ASSERT_AT(1836, offsetof(CPlayerGuiDef, DPadGuildSealTooltipOffset_Y) == 0x1c4);
FABLE_STATIC_ASSERT_AT(1837, offsetof(CPlayerGuiDef, DPadMiddleOffset_X) == 0x1c8);
FABLE_STATIC_ASSERT_AT(1838, offsetof(CPlayerGuiDef, DPadMiddleOffset_Y) == 0x1cc);
FABLE_STATIC_ASSERT_AT(1839, offsetof(CPlayerGuiDef, DPadArrowUpGraphic) == 0x1d0);
FABLE_STATIC_ASSERT_AT(1840, offsetof(CPlayerGuiDef, DPadArrowUpDepGraphic) == 0x1d4);
FABLE_STATIC_ASSERT_AT(1841, offsetof(CPlayerGuiDef, DPadArrowRightGraphic) == 0x1d8);
FABLE_STATIC_ASSERT_AT(1842, offsetof(CPlayerGuiDef, DPadArrowRightDepGraphic) == 0x1dc);
FABLE_STATIC_ASSERT_AT(1843, offsetof(CPlayerGuiDef, DPadArrowDownGraphic) == 0x1e0);
FABLE_STATIC_ASSERT_AT(1844, offsetof(CPlayerGuiDef, DPadArrowDownDepGraphic) == 0x1e4);
FABLE_STATIC_ASSERT_AT(1845, offsetof(CPlayerGuiDef, DPadArrowLeftGraphic) == 0x1e8);
FABLE_STATIC_ASSERT_AT(1846, offsetof(CPlayerGuiDef, DPadArrowLeftDepGraphic) == 0x1ec);
FABLE_STATIC_ASSERT_AT(1847, offsetof(CPlayerGuiDef, DPadGuildSealRecallGraphic) == 0x1f0);
FABLE_STATIC_ASSERT_AT(1848, offsetof(CPlayerGuiDef, GuildSealLevelUpGraphic) == 0x1f4);
FABLE_STATIC_ASSERT_AT(1849, offsetof(CPlayerGuiDef, GuildSealQuestGraphic) == 0x1f8);
FABLE_STATIC_ASSERT_AT(1850, offsetof(CPlayerGuiDef, GuildSealRecallGraphic) == 0x1fc);
FABLE_STATIC_ASSERT_AT(1851, offsetof(CPlayerGuiDef, GuildSealLevelUpOffset_X) == 0x200);
FABLE_STATIC_ASSERT_AT(1852, offsetof(CPlayerGuiDef, GuildSealLevelUpOffset_Y) == 0x204);
FABLE_STATIC_ASSERT_AT(1853, offsetof(CPlayerGuiDef, GuildSealMainLevelUpOffset_X) == 0x208);
FABLE_STATIC_ASSERT_AT(1854, offsetof(CPlayerGuiDef, GuildSealMainLevelUpOffset_Y) == 0x20c);
FABLE_STATIC_ASSERT_AT(1855, offsetof(CPlayerGuiDef, ABXYRingsGraphic) == 0x210);
FABLE_STATIC_ASSERT_AT(1856, offsetof(CPlayerGuiDef, ABXYRingsPos_X) == 0x214);
FABLE_STATIC_ASSERT_AT(1857, offsetof(CPlayerGuiDef, ABXYRingsPos_Y) == 0x218);
FABLE_STATIC_ASSERT_AT(1858, offsetof(CPlayerGuiDef, ABXYRingsAlpha) == 0x21c);
FABLE_STATIC_ASSERT_AT(1859, offsetof(CPlayerGuiDef, ABXYRingsTopGraphic) == 0x220);
FABLE_STATIC_ASSERT_AT(1860, offsetof(CPlayerGuiDef, ABXYRingsTopOffset_X) == 0x224);
FABLE_STATIC_ASSERT_AT(1861, offsetof(CPlayerGuiDef, ABXYRingsTopOffset_Y) == 0x228);
FABLE_STATIC_ASSERT_AT(1862, offsetof(CPlayerGuiDef, ABXYMiddleGraphic) == 0x22c);
FABLE_STATIC_ASSERT_AT(1863, offsetof(CPlayerGuiDef, ABXYMiddleOffset_X) == 0x230);
FABLE_STATIC_ASSERT_AT(1864, offsetof(CPlayerGuiDef, ABXYMiddleOffset_Y) == 0x234);
FABLE_STATIC_ASSERT_AT(1865, offsetof(CPlayerGuiDef, ABXYMiddleUpGraphic) == 0x238);
FABLE_STATIC_ASSERT_AT(1866, offsetof(CPlayerGuiDef, ABXYMiddleRightGraphic) == 0x23c);
FABLE_STATIC_ASSERT_AT(1867, offsetof(CPlayerGuiDef, ABXYMiddleDownGraphic) == 0x240);
FABLE_STATIC_ASSERT_AT(1868, offsetof(CPlayerGuiDef, ABXYMiddleLeftGraphic) == 0x244);
FABLE_STATIC_ASSERT_AT(1869, offsetof(CPlayerGuiDef, ABXYRingsFavouriteGraphic) == 0x248);
FABLE_STATIC_ASSERT_AT(1870, offsetof(CPlayerGuiDef, ABXYRingsTopFavouriteGraphic) == 0x24c);
FABLE_STATIC_ASSERT_AT(1871, offsetof(CPlayerGuiDef, WhiteButtonGraphic) == 0x250);
FABLE_STATIC_ASSERT_AT(1872, offsetof(CPlayerGuiDef, WhiteButtonPos_X) == 0x254);
FABLE_STATIC_ASSERT_AT(1873, offsetof(CPlayerGuiDef, WhiteButtonPos_Y) == 0x258);
FABLE_STATIC_ASSERT_AT(1874, offsetof(CPlayerGuiDef, WhiteButtonIconOffset_X) == 0x25c);
FABLE_STATIC_ASSERT_AT(1875, offsetof(CPlayerGuiDef, WhiteButtonIconOffset_Y) == 0x260);
FABLE_STATIC_ASSERT_AT(1876, offsetof(CPlayerGuiDef, WhiteButtonTooltipOffset_X) == 0x264);
FABLE_STATIC_ASSERT_AT(1877, offsetof(CPlayerGuiDef, WhiteButtonTooltipOffset_Y) == 0x268);
FABLE_STATIC_ASSERT_AT(1878, offsetof(CPlayerGuiDef, BlackButtonGraphic) == 0x26c);
FABLE_STATIC_ASSERT_AT(1879, offsetof(CPlayerGuiDef, BlackButtonPos_X) == 0x270);
FABLE_STATIC_ASSERT_AT(1880, offsetof(CPlayerGuiDef, BlackButtonPos_Y) == 0x274);
FABLE_STATIC_ASSERT_AT(1881, offsetof(CPlayerGuiDef, BlackButtonIconOffset_X) == 0x278);
FABLE_STATIC_ASSERT_AT(1882, offsetof(CPlayerGuiDef, BlackButtonIconOffset_Y) == 0x27c);
FABLE_STATIC_ASSERT_AT(1883, offsetof(CPlayerGuiDef, BlackButtonTooltipOffset_X) == 0x280);
FABLE_STATIC_ASSERT_AT(1884, offsetof(CPlayerGuiDef, BlackButtonTooltipOffset_Y) == 0x284);
FABLE_STATIC_ASSERT_AT(1885, offsetof(CPlayerGuiDef, TextBoxTLGraphic) == 0x288);
FABLE_STATIC_ASSERT_AT(1886, offsetof(CPlayerGuiDef, TextBoxTMGraphic) == 0x28c);
FABLE_STATIC_ASSERT_AT(1887, offsetof(CPlayerGuiDef, TextBoxTRGraphic) == 0x290);
FABLE_STATIC_ASSERT_AT(1888, offsetof(CPlayerGuiDef, TextBoxMLGraphic) == 0x294);
FABLE_STATIC_ASSERT_AT(1889, offsetof(CPlayerGuiDef, TextBoxMRGraphic) == 0x298);
FABLE_STATIC_ASSERT_AT(1890, offsetof(CPlayerGuiDef, TextBoxBLGraphic) == 0x29c);
FABLE_STATIC_ASSERT_AT(1891, offsetof(CPlayerGuiDef, TextBoxBMGraphic) == 0x2a0);
FABLE_STATIC_ASSERT_AT(1892, offsetof(CPlayerGuiDef, TextBoxBRGraphic) == 0x2a4);
FABLE_STATIC_ASSERT_AT(1893, offsetof(CPlayerGuiDef, TextBoxBackGraphic) == 0x2a8);
FABLE_STATIC_ASSERT_AT(1894, offsetof(CPlayerGuiDef, TextBoxMaxWidth) == 0x2ac);
FABLE_STATIC_ASSERT_AT(1895, offsetof(CPlayerGuiDef, TextBoxMinWidth) == 0x2b0);
FABLE_STATIC_ASSERT_AT(1896, offsetof(CPlayerGuiDef, TextBoxMaxHeight) == 0x2b4);
FABLE_STATIC_ASSERT_AT(1897, offsetof(CPlayerGuiDef, TextBoxMinHeight) == 0x2b8);
FABLE_STATIC_ASSERT_AT(1898, offsetof(CPlayerGuiDef, TextBoxBorderWidth) == 0x2bc);
FABLE_STATIC_ASSERT_AT(1899, offsetof(CPlayerGuiDef, TextBoxBorderHeight) == 0x2c0);
FABLE_STATIC_ASSERT_AT(1900, offsetof(CPlayerGuiDef, TextBoxCutsceneSecondsBeforeSkip) == 0x2c4);
FABLE_STATIC_ASSERT_AT(1901, offsetof(CPlayerGuiDef, StatBoxMaxWidth) == 0x2c8);
FABLE_STATIC_ASSERT_AT(1902, offsetof(CPlayerGuiDef, StatBoxMiddleGraphic) == 0x2cc);
FABLE_STATIC_ASSERT_AT(1903, offsetof(CPlayerGuiDef, StatBoxLeftOffset_X) == 0x2d0);
FABLE_STATIC_ASSERT_AT(1904, offsetof(CPlayerGuiDef, StatBoxLeftOffset_Y) == 0x2d4);
FABLE_STATIC_ASSERT_AT(1905, offsetof(CPlayerGuiDef, StatBoxRightOffset_X) == 0x2d8);
FABLE_STATIC_ASSERT_AT(1906, offsetof(CPlayerGuiDef, StatBoxRightOffset_Y) == 0x2dc);
FABLE_STATIC_ASSERT_AT(1907, offsetof(CPlayerGuiDef, StatBoxStartGraphic) == 0x2e0);
FABLE_STATIC_ASSERT_AT(1908, offsetof(CPlayerGuiDef, StatBoxEndGraphic) == 0x2e4);
FABLE_STATIC_ASSERT_AT(1909, offsetof(CPlayerGuiDef, StatBoxGoldGraphic) == 0x2e8);
FABLE_STATIC_ASSERT_AT(1910, offsetof(CPlayerGuiDef, StatBoxGoldGainEffect) == 0x2ec);
FABLE_STATIC_ASSERT_AT(1911, offsetof(CPlayerGuiDef, StatBoxGoldLossEffect) == 0x2f0);
FABLE_STATIC_ASSERT_AT(1912, offsetof(CPlayerGuiDef, ClockPos_X) == 0x2f4);
FABLE_STATIC_ASSERT_AT(1913, offsetof(CPlayerGuiDef, ClockPos_Y) == 0x2f8);
FABLE_STATIC_ASSERT_AT(1914, offsetof(CPlayerGuiDef, ClockFaceGraphic) == 0x2fc);
FABLE_STATIC_ASSERT_AT(1915, offsetof(CPlayerGuiDef, ClockHandGraphic) == 0x300);
FABLE_STATIC_ASSERT_AT(1916, offsetof(CPlayerGuiDef, ClockRingPos_X) == 0x304);
FABLE_STATIC_ASSERT_AT(1917, offsetof(CPlayerGuiDef, ClockRingPos_Y) == 0x308);
FABLE_STATIC_ASSERT_AT(1918, offsetof(CPlayerGuiDef, ClockRingGraphic) == 0x30c);
FABLE_STATIC_ASSERT_AT(1919, offsetof(CPlayerGuiDef, ModePos_X) == 0x310);
FABLE_STATIC_ASSERT_AT(1920, offsetof(CPlayerGuiDef, ModePos_Y) == 0x314);
FABLE_STATIC_ASSERT_AT(1921, offsetof(CPlayerGuiDef, ModeOffset_X) == 0x318);
FABLE_STATIC_ASSERT_AT(1922, offsetof(CPlayerGuiDef, ModeOffset_Y) == 0x31c);
FABLE_STATIC_ASSERT_AT(1923, offsetof(CPlayerGuiDef, ModeInnerOffset_X) == 0x320);
FABLE_STATIC_ASSERT_AT(1924, offsetof(CPlayerGuiDef, ModeInnerOffset_Y) == 0x324);
FABLE_STATIC_ASSERT_AT(1925, offsetof(CPlayerGuiDef, ModeBorderGraphic) == 0x328);
FABLE_STATIC_ASSERT_AT(1926, offsetof(CPlayerGuiDef, ModeLockOffGraphic) == 0x32c);
FABLE_STATIC_ASSERT_AT(1927, offsetof(CPlayerGuiDef, ModeLockOnGraphic) == 0x330);
FABLE_STATIC_ASSERT_AT(1928, offsetof(CPlayerGuiDef, ModeSneakOffGraphic) == 0x334);
FABLE_STATIC_ASSERT_AT(1929, offsetof(CPlayerGuiDef, ModeSneakOnGraphic) == 0x338);
FABLE_STATIC_ASSERT_AT(1930, offsetof(CPlayerGuiDef, ModeSafetyOffGraphic) == 0x33c);
FABLE_STATIC_ASSERT_AT(1931, offsetof(CPlayerGuiDef, ModeSafetyOnGraphic) == 0x340);
FABLE_STATIC_ASSERT_AT(1932, offsetof(CPlayerGuiDef, ModeTextOffset_X) == 0x344);
FABLE_STATIC_ASSERT_AT(1933, offsetof(CPlayerGuiDef, ModeTextOffset_Y) == 0x348);
FABLE_STATIC_ASSERT_AT(1934, offsetof(CPlayerGuiDef, CombatPos_X) == 0x34c);
FABLE_STATIC_ASSERT_AT(1935, offsetof(CPlayerGuiDef, CombatPos_Y) == 0x350);
FABLE_STATIC_ASSERT_AT(1936, offsetof(CPlayerGuiDef, CombatLockedOffset_X) == 0x354);
FABLE_STATIC_ASSERT_AT(1937, offsetof(CPlayerGuiDef, CombatLockedOffset_Y) == 0x358);
FABLE_STATIC_ASSERT_AT(1938, offsetof(CPlayerGuiDef, CombatLockedGraphics) == 0x35c);
FABLE_STATIC_ASSERT_AT(1939, offsetof(CPlayerGuiDef, CombatRingOffset_X) == 0x368);
FABLE_STATIC_ASSERT_AT(1940, offsetof(CPlayerGuiDef, CombatRingOffset_Y) == 0x36c);
FABLE_STATIC_ASSERT_AT(1941, offsetof(CPlayerGuiDef, CombatRingGraphic) == 0x370);
FABLE_STATIC_ASSERT_AT(1942, offsetof(CPlayerGuiDef, CombatCurrentOffset_X) == 0x374);
FABLE_STATIC_ASSERT_AT(1943, offsetof(CPlayerGuiDef, CombatCurrentOffset_Y) == 0x378);
FABLE_STATIC_ASSERT_AT(1944, offsetof(CPlayerGuiDef, CombatCurrentTextOffset_X) == 0x37c);
FABLE_STATIC_ASSERT_AT(1945, offsetof(CPlayerGuiDef, CombatCurrentTextOffset_Y) == 0x380);
FABLE_STATIC_ASSERT_AT(1946, offsetof(CPlayerGuiDef, CombatCountOffsets) == 0x384);
FABLE_STATIC_ASSERT_AT(1947, offsetof(CPlayerGuiDef, CombatCountEmptyGraphic) == 0x390);
FABLE_STATIC_ASSERT_AT(1948, offsetof(CPlayerGuiDef, CombatCountGraphics) == 0x394);
FABLE_STATIC_ASSERT_AT(1949, offsetof(CPlayerGuiDef, CombatRingGraphics) == 0x3a0);
FABLE_STATIC_ASSERT_AT(1950, offsetof(CPlayerGuiDef, CombatRingBlackGraphic) == 0x3ac);
FABLE_STATIC_ASSERT_AT(1951, offsetof(CPlayerGuiDef, CombatRingWhiteGraphic) == 0x3b0);
FABLE_STATIC_ASSERT_AT(1952, offsetof(CPlayerGuiDef, CombatCrossGraphic) == 0x3b4);
FABLE_STATIC_ASSERT_AT(1953, offsetof(CPlayerGuiDef, CombatCrossOffset_X) == 0x3b8);
FABLE_STATIC_ASSERT_AT(1954, offsetof(CPlayerGuiDef, CombatCrossOffset_Y) == 0x3bc);
FABLE_STATIC_ASSERT_AT(1955, offsetof(CPlayerGuiDef, CombatMiddleOffset_X) == 0x3c0);
FABLE_STATIC_ASSERT_AT(1956, offsetof(CPlayerGuiDef, CombatMiddleOffset_Y) == 0x3c4);
FABLE_STATIC_ASSERT_AT(1957, offsetof(CPlayerGuiDef, CombatMiddleMinWidth) == 0x3c8);
FABLE_STATIC_ASSERT_AT(1958, offsetof(CPlayerGuiDef, CombatMiddleGraphic) == 0x3cc);
FABLE_STATIC_ASSERT_AT(1959, offsetof(CPlayerGuiDef, CombatEndGraphic) == 0x3d0);
FABLE_STATIC_ASSERT_AT(1960, offsetof(CPlayerGuiDef, ExperiencePos_X) == 0x3d4);
FABLE_STATIC_ASSERT_AT(1961, offsetof(CPlayerGuiDef, ExperiencePos_Y) == 0x3d8);
FABLE_STATIC_ASSERT_AT(1962, offsetof(CPlayerGuiDef, ExperienceGraphic) == 0x3dc);
FABLE_STATIC_ASSERT_AT(1963, offsetof(CPlayerGuiDef, ExperienceGeneralGraphic) == 0x3e0);
FABLE_STATIC_ASSERT_AT(1964, offsetof(CPlayerGuiDef, ExperienceSkillGraphic) == 0x3e4);
FABLE_STATIC_ASSERT_AT(1965, offsetof(CPlayerGuiDef, ExperienceStrengthGraphic) == 0x3e8);
FABLE_STATIC_ASSERT_AT(1966, offsetof(CPlayerGuiDef, ExperienceWillGraphic) == 0x3ec);
FABLE_STATIC_ASSERT_AT(1967, offsetof(CPlayerGuiDef, ExperienceTextOffset_X) == 0x3f0);
FABLE_STATIC_ASSERT_AT(1968, offsetof(CPlayerGuiDef, ExperienceTextOffset_Y) == 0x3f4);
FABLE_STATIC_ASSERT_AT(1969, offsetof(CPlayerGuiDef, ExperienceTextColour) == 0x3f8);
FABLE_STATIC_ASSERT_AT(1970, offsetof(CPlayerGuiDef, ExperienceMiddleOffset_X) == 0x3fc);
FABLE_STATIC_ASSERT_AT(1971, offsetof(CPlayerGuiDef, ExperienceMiddleOffset_Y) == 0x400);
FABLE_STATIC_ASSERT_AT(1972, offsetof(CPlayerGuiDef, ExperienceMiddleMinWidth) == 0x404);
FABLE_STATIC_ASSERT_AT(1973, offsetof(CPlayerGuiDef, ExperienceMiddleGraphic) == 0x408);
FABLE_STATIC_ASSERT_AT(1974, offsetof(CPlayerGuiDef, ExperienceEndGraphic) == 0x40c);
FABLE_STATIC_ASSERT_AT(1975, offsetof(CPlayerGuiDef, CrimePos_X) == 0x410);
FABLE_STATIC_ASSERT_AT(1976, offsetof(CPlayerGuiDef, CrimePos_Y) == 0x414);
FABLE_STATIC_ASSERT_AT(1977, offsetof(CPlayerGuiDef, CrimeTextOffset_X) == 0x418);
FABLE_STATIC_ASSERT_AT(1978, offsetof(CPlayerGuiDef, CrimeTextOffset_Y) == 0x41c);
FABLE_STATIC_ASSERT_AT(1979, offsetof(CPlayerGuiDef, CrimeTextColour) == 0x420);
FABLE_STATIC_ASSERT_AT(1980, offsetof(CPlayerGuiDef, CrimeTextAlertColour) == 0x424);
FABLE_STATIC_ASSERT_AT(1981, offsetof(CPlayerGuiDef, CrimeWarningGraphic) == 0x428);
FABLE_STATIC_ASSERT_AT(1982, offsetof(CPlayerGuiDef, CrimeCriminalGraphic) == 0x42c);
FABLE_STATIC_ASSERT_AT(1983, offsetof(CPlayerGuiDef, CrimeBarGraphic) == 0x430);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CRIME
FABLE_STATIC_ASSERT_AT(1985, offsetof(CPlayerGuiDef, CrimeBarIconOffset) == 0x434);
#else
FABLE_STATIC_ASSERT_AT(1987, offsetof(CPlayerGuiDef, CrimeBarIconOffset_X) == 0x434);
FABLE_STATIC_ASSERT_AT(1988, offsetof(CPlayerGuiDef, CrimeBarIconOffset_Y) == 0x438);
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CRIME
FABLE_STATIC_ASSERT_AT(1991, offsetof(CPlayerGuiDef, CrimeBarBorderOffset) == 0x43c);
#else
FABLE_STATIC_ASSERT_AT(1993, offsetof(CPlayerGuiDef, CrimeBarBorderOffset_X) == 0x43c);
FABLE_STATIC_ASSERT_AT(1994, offsetof(CPlayerGuiDef, CrimeBarBorderOffset_Y) == 0x440);
#endif
FABLE_STATIC_ASSERT_AT(1996, offsetof(CPlayerGuiDef, CrosshairOffsets) == 0x444);
FABLE_STATIC_ASSERT_AT(1997, offsetof(CPlayerGuiDef, CrosshairGraphics) == 0x450);
FABLE_STATIC_ASSERT_AT(1998, offsetof(CPlayerGuiDef, CrosshairGreenGraphics) == 0x45c);
FABLE_STATIC_ASSERT_AT(1999, offsetof(CPlayerGuiDef, MiniGameFishingLeftGraphic) == 0x468);
FABLE_STATIC_ASSERT_AT(2000, offsetof(CPlayerGuiDef, MiniGameFishingRightGraphic) == 0x46c);
FABLE_STATIC_ASSERT_AT(2001, offsetof(CPlayerGuiDef, MiniGameBettingGraphic) == 0x470);
FABLE_STATIC_ASSERT_AT(2002, offsetof(CPlayerGuiDef, MiniGameDiggingGraphic) == 0x474);
FABLE_STATIC_ASSERT_AT(2003, offsetof(CPlayerGuiDef, MiniGamePickpocketGraphic) == 0x478);
FABLE_STATIC_ASSERT_AT(2004, offsetof(CPlayerGuiDef, MiniGamePicklockGraphic) == 0x47c);
FABLE_STATIC_ASSERT_AT(2005, offsetof(CPlayerGuiDef, MiniGameStealGraphic) == 0x480);
FABLE_STATIC_ASSERT_AT(2006, offsetof(CPlayerGuiDef, MiniGameTrophyGotGraphic) == 0x484);
FABLE_STATIC_ASSERT_AT(2007, offsetof(CPlayerGuiDef, MiniGameTrophyLeftGraphic) == 0x488);
FABLE_STATIC_ASSERT_AT(2008, offsetof(CPlayerGuiDef, SmackEffect) == 0x48c);
FABLE_STATIC_ASSERT_AT(2009, offsetof(CPlayerGuiDef, SmackAlphaFadePerFrame) == 0x490);
FABLE_STATIC_ASSERT_AT(2010, offsetof(CPlayerGuiDef, SmackAlphaStartValue) == 0x494);
FABLE_STATIC_ASSERT_AT(2011, offsetof(CPlayerGuiDef, SmackAlphaEndValue) == 0x498);
FABLE_STATIC_ASSERT_AT(2012, offsetof(CPlayerGuiDef, SmackScaleFactorPerFrame) == 0x49c);
FABLE_STATIC_ASSERT_AT(2013, offsetof(CPlayerGuiDef, SmackTimeToRotateSeconds) == 0x4a0);
FABLE_STATIC_ASSERT_AT(2014, offsetof(CPlayerGuiDef, MoneyPos_X) == 0x4a4);
FABLE_STATIC_ASSERT_AT(2015, offsetof(CPlayerGuiDef, MoneyPos_Y) == 0x4a8);
FABLE_STATIC_ASSERT_AT(2016, offsetof(CPlayerGuiDef, MoneyTextOffset_X) == 0x4ac);
FABLE_STATIC_ASSERT_AT(2017, offsetof(CPlayerGuiDef, MoneyTextOffset_Y) == 0x4b0);
FABLE_STATIC_ASSERT_AT(2018, offsetof(CPlayerGuiDef, MoneyTextRightOffset_X) == 0x4b4);
FABLE_STATIC_ASSERT_AT(2019, offsetof(CPlayerGuiDef, MoneyTextRightOffset_Y) == 0x4b8);
FABLE_STATIC_ASSERT_AT(2020, offsetof(CPlayerGuiDef, MoneyWidth) == 0x4bc);
FABLE_STATIC_ASSERT_AT(2021, offsetof(CPlayerGuiDef, MoneyTextColour) == 0x4c0);
FABLE_STATIC_ASSERT_AT(2022, offsetof(CPlayerGuiDef, MoneyIncreaseTextColour) == 0x4c4);
FABLE_STATIC_ASSERT_AT(2023, offsetof(CPlayerGuiDef, MoneyDecreaseTextColour) == 0x4c8);
FABLE_STATIC_ASSERT_AT(2024, offsetof(CPlayerGuiDef, MoneyChangeStartOffset_X) == 0x4cc);
FABLE_STATIC_ASSERT_AT(2025, offsetof(CPlayerGuiDef, MoneyChangeStartOffset_Y) == 0x4d0);
FABLE_STATIC_ASSERT_AT(2026, offsetof(CPlayerGuiDef, MoneyChangeEndOffset_X) == 0x4d4);
FABLE_STATIC_ASSERT_AT(2027, offsetof(CPlayerGuiDef, MoneyChangeEndOffset_Y) == 0x4d8);
FABLE_STATIC_ASSERT_AT(2028, offsetof(CPlayerGuiDef, MoneyChangeTextSpeed) == 0x4dc);
FABLE_STATIC_ASSERT_AT(2029, offsetof(CPlayerGuiDef, StatBarsFontName_PStringData) == 0x4e0);
FABLE_STATIC_ASSERT_AT(2030, offsetof(CPlayerGuiDef, SecondsForStatsBarsToAppear) == 0x4e4);
FABLE_STATIC_ASSERT_AT(2031, offsetof(CPlayerGuiDef, SecondsBeforeStatsBackBarMoves) == 0x4e8);
FABLE_STATIC_ASSERT_AT(2032, offsetof(CPlayerGuiDef, SecondsToShowStatsBars) == 0x4ec);
FABLE_STATIC_ASSERT_AT(2033, offsetof(CPlayerGuiDef, SecondsForStatsBarsToDisappear) == 0x4f0);
FABLE_STATIC_ASSERT_AT(2034, offsetof(CPlayerGuiDef, StatUpdatePos_X) == 0x4f4);
FABLE_STATIC_ASSERT_AT(2035, offsetof(CPlayerGuiDef, StatUpdatePos_Y) == 0x4f8);
FABLE_STATIC_ASSERT_AT(2036, offsetof(CPlayerGuiDef, StatUpdateMoralityGoodPos_X) == 0x4fc);
FABLE_STATIC_ASSERT_AT(2037, offsetof(CPlayerGuiDef, StatUpdateMoralityGoodPos_Y) == 0x500);
FABLE_STATIC_ASSERT_AT(2038, offsetof(CPlayerGuiDef, StatUpdateMoralityEvilPos_X) == 0x504);
FABLE_STATIC_ASSERT_AT(2039, offsetof(CPlayerGuiDef, StatUpdateMoralityEvilPos_Y) == 0x508);
FABLE_STATIC_ASSERT_AT(2040, offsetof(CPlayerGuiDef, StatUpdateRenownPos_X) == 0x50c);
FABLE_STATIC_ASSERT_AT(2041, offsetof(CPlayerGuiDef, StatUpdateRenownPos_Y) == 0x510);
FABLE_STATIC_ASSERT_AT(2042, offsetof(CPlayerGuiDef, StatUpdateTextOffset_X) == 0x514);
FABLE_STATIC_ASSERT_AT(2043, offsetof(CPlayerGuiDef, StatUpdateTextOffset_Y) == 0x518);
FABLE_STATIC_ASSERT_AT(2044, offsetof(CPlayerGuiDef, StatUpdateTextColour) == 0x51c);
FABLE_STATIC_ASSERT_AT(2045, offsetof(CPlayerGuiDef, StatUpdateDisplayDuration) == 0x520);
FABLE_STATIC_ASSERT_AT(2046, offsetof(CPlayerGuiDef, StatUpdateWaitingDuration) == 0x524);
FABLE_STATIC_ASSERT_AT(2047, offsetof(CPlayerGuiDef, StatUpdateEffectOffset_X) == 0x528);
FABLE_STATIC_ASSERT_AT(2048, offsetof(CPlayerGuiDef, StatUpdateEffectOffset_Y) == 0x52c);
FABLE_STATIC_ASSERT_AT(2049, offsetof(CPlayerGuiDef, StatUpdateMoralityGoodGraphic) == 0x530);
FABLE_STATIC_ASSERT_AT(2050, offsetof(CPlayerGuiDef, StatUpdateMoralityEvilGraphic) == 0x534);
FABLE_STATIC_ASSERT_AT(2051, offsetof(CPlayerGuiDef, StatUpdateMoralityGoodEffect) == 0x538);
FABLE_STATIC_ASSERT_AT(2052, offsetof(CPlayerGuiDef, StatUpdateMoralityEvilEffect) == 0x53c);
FABLE_STATIC_ASSERT_AT(2053, offsetof(CPlayerGuiDef, StatUpdateColours) == 0x540);
FABLE_STATIC_ASSERT_AT(2054, offsetof(CPlayerGuiDef, StatUpdateGraphics) == 0x54c);
FABLE_STATIC_ASSERT_AT(2055, offsetof(CPlayerGuiDef, StatUpdateEffects) == 0x558);
FABLE_STATIC_ASSERT_AT(2056, offsetof(CPlayerGuiDef, AutoPickupPos_X) == 0x564);
FABLE_STATIC_ASSERT_AT(2057, offsetof(CPlayerGuiDef, AutoPickupPos_Y) == 0x568);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_QUESTINFO
FABLE_STATIC_ASSERT_AT(2059, offsetof(CPlayerGuiDef, QuestInfoPos) == 0x56c);
#else
FABLE_STATIC_ASSERT_AT(2061, offsetof(CPlayerGuiDef, QuestInfoPos_X) == 0x56c);
FABLE_STATIC_ASSERT_AT(2062, offsetof(CPlayerGuiDef, QuestInfoPos_Y) == 0x570);
#endif
FABLE_STATIC_ASSERT_AT(2064, offsetof(CPlayerGuiDef, QuestInfoBarOffsetX) == 0x574);
FABLE_STATIC_ASSERT_AT(2065, offsetof(CPlayerGuiDef, QuestInfoGraphicWidth) == 0x578);
FABLE_STATIC_ASSERT_AT(2066, offsetof(CPlayerGuiDef, QuestInfoGraphicHeight) == 0x57c);
FABLE_STATIC_ASSERT_AT(2067, offsetof(CPlayerGuiDef, QuestInfoGraphicMinHeight) == 0x580);
FABLE_STATIC_ASSERT_AT(2068, offsetof(CPlayerGuiDef, QuestInfoSecondsToScroll) == 0x584);
FABLE_STATIC_ASSERT_AT(2069, offsetof(CPlayerGuiDef, QuestInfoSecondsToAppear) == 0x588);
FABLE_STATIC_ASSERT_AT(2070, offsetof(CPlayerGuiDef, QuestInfoTurncoatColour) == 0x58c);
FABLE_STATIC_ASSERT_AT(2071, offsetof(CPlayerGuiDef, QuestInfoTickGraphic) == 0x590);
FABLE_STATIC_ASSERT_AT(2072, offsetof(CPlayerGuiDef, OracleSymbolPos_X) == 0x594);
FABLE_STATIC_ASSERT_AT(2073, offsetof(CPlayerGuiDef, OracleSymbolPos_Y) == 0x598);
FABLE_STATIC_ASSERT_AT(2074, offsetof(CPlayerGuiDef, OracleSymbolOffset_X) == 0x59c);
FABLE_STATIC_ASSERT_AT(2075, offsetof(CPlayerGuiDef, OracleSymbolOffset_Y) == 0x5a0);
FABLE_STATIC_ASSERT_AT(2076, offsetof(CPlayerGuiDef, TextBoxTextAreaTLPos_X) == 0x5a4);
FABLE_STATIC_ASSERT_AT(2077, offsetof(CPlayerGuiDef, TextBoxTextAreaTLPos_Y) == 0x5a8);
FABLE_STATIC_ASSERT_AT(2078, offsetof(CPlayerGuiDef, TextBoxTextAreaBRPos_X) == 0x5ac);
FABLE_STATIC_ASSERT_AT(2079, offsetof(CPlayerGuiDef, TextBoxTextAreaBRPos_Y) == 0x5b0);
FABLE_STATIC_ASSERT_AT(2080, offsetof(CPlayerGuiDef, TextBoxTextColour) == 0x5b4);
FABLE_STATIC_ASSERT_AT(2081, offsetof(CPlayerGuiDef, TextBoxTextGameInfoColour) == 0x5b8);
FABLE_STATIC_ASSERT_AT(2082, offsetof(CPlayerGuiDef, TextBoxTextGameActionColour) == 0x5bc);
FABLE_STATIC_ASSERT_AT(2083, offsetof(CPlayerGuiDef, TextBoxButtonGraphicOffset_X) == 0x5c0);
FABLE_STATIC_ASSERT_AT(2084, offsetof(CPlayerGuiDef, TextBoxButtonGraphicOffset_Y) == 0x5c4);
FABLE_STATIC_ASSERT_AT(2085, offsetof(CPlayerGuiDef, TextBoxButtonOffsetY) == 0x5c8);
FABLE_STATIC_ASSERT_AT(2086, offsetof(CPlayerGuiDef, TextBoxButtonInBoxOffsetY) == 0x5cc);
FABLE_STATIC_ASSERT_AT(2087, offsetof(CPlayerGuiDef, TextBoxButtonGapWidth) == 0x5d0);
FABLE_STATIC_ASSERT_AT(2088, offsetof(CPlayerGuiDef, TextBoxButtonTextFontName_PStringData) == 0x5d4);
FABLE_STATIC_ASSERT_AT(2089, offsetof(CPlayerGuiDef, TextBoxConfirmGraphic) == 0x5d8);
FABLE_STATIC_ASSERT_AT(2090, offsetof(CPlayerGuiDef, TextBoxCancelGraphic) == 0x5dc);
FABLE_STATIC_ASSERT_AT(2091, offsetof(CPlayerGuiDef, TextBoxThirdGraphic) == 0x5e0);
FABLE_STATIC_ASSERT_AT(2092, offsetof(CPlayerGuiDef, TextBoxSkipCutsceneGraphic) == 0x5e4);
FABLE_STATIC_ASSERT_AT(2093, offsetof(CPlayerGuiDef, TextBoxButtonASoundCriteria_PStringData) == 0x5e8);
FABLE_STATIC_ASSERT_AT(2094, offsetof(CPlayerGuiDef, TextBoxButtonBSoundCriteria_PStringData) == 0x5ec);
FABLE_STATIC_ASSERT_AT(2095, offsetof(CPlayerGuiDef, TextBoxHugeButtonGraphic) == 0x5f0);
FABLE_STATIC_ASSERT_AT(2096, offsetof(CPlayerGuiDef, TextBoxHugeMouseButtonGraphic) == 0x5f4);
FABLE_STATIC_ASSERT_AT(2097, offsetof(CPlayerGuiDef, TextBoxHugeMouseButtonLeftGraphic) == 0x5f8);
FABLE_STATIC_ASSERT_AT(2098, offsetof(CPlayerGuiDef, TextBoxHugeButtonOffset_X) == 0x5fc);
FABLE_STATIC_ASSERT_AT(2099, offsetof(CPlayerGuiDef, TextBoxHugeButtonOffset_Y) == 0x600);
FABLE_STATIC_ASSERT_AT(2100, offsetof(CPlayerGuiDef, TextBoxHugeButtonLeftOffset_X) == 0x604);
FABLE_STATIC_ASSERT_AT(2101, offsetof(CPlayerGuiDef, TextBoxHugeButtonLeftOffset_Y) == 0x608);
FABLE_STATIC_ASSERT_AT(2102, offsetof(CPlayerGuiDef, TextBoxFishingReelTextPos_X) == 0x60c);
FABLE_STATIC_ASSERT_AT(2103, offsetof(CPlayerGuiDef, TextBoxFishingReelTextPos_Y) == 0x610);
FABLE_STATIC_ASSERT_AT(2104, offsetof(CPlayerGuiDef, TextBoxFishingReelGraphicOffset_X) == 0x614);
FABLE_STATIC_ASSERT_AT(2105, offsetof(CPlayerGuiDef, TextBoxFishingReelGraphicOffset_Y) == 0x618);
FABLE_STATIC_ASSERT_AT(2106, offsetof(CPlayerGuiDef, TextBoxBettingGraphicPos_X) == 0x61c);
FABLE_STATIC_ASSERT_AT(2107, offsetof(CPlayerGuiDef, TextBoxBettingGraphicPos_Y) == 0x620);
FABLE_STATIC_ASSERT_AT(2108, offsetof(CPlayerGuiDef, TextBoxBettingUpOffset_X) == 0x624);
FABLE_STATIC_ASSERT_AT(2109, offsetof(CPlayerGuiDef, TextBoxBettingUpOffset_Y) == 0x628);
FABLE_STATIC_ASSERT_AT(2110, offsetof(CPlayerGuiDef, TextBoxBettingDownOffset_X) == 0x62c);
FABLE_STATIC_ASSERT_AT(2111, offsetof(CPlayerGuiDef, TextBoxBettingDownOffset_Y) == 0x630);
FABLE_STATIC_ASSERT_AT(2112, offsetof(CPlayerGuiDef, TextBoxBettingLeftOffset_X) == 0x634);
FABLE_STATIC_ASSERT_AT(2113, offsetof(CPlayerGuiDef, TextBoxBettingLeftOffset_Y) == 0x638);
FABLE_STATIC_ASSERT_AT(2114, offsetof(CPlayerGuiDef, TextBoxBettingRightOffset_X) == 0x63c);
FABLE_STATIC_ASSERT_AT(2115, offsetof(CPlayerGuiDef, TextBoxBettingRightOffset_Y) == 0x640);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CONTAINERITEM
FABLE_STATIC_ASSERT_AT(2117, offsetof(CPlayerGuiDef, ReceiveItemsSoundCriteria) == 0x644);
#else
FABLE_STATIC_ASSERT_AT(2119, offsetof(CPlayerGuiDef, ReceiveItemsSoundCriteria_PStringData) == 0x644);
#endif
FABLE_STATIC_ASSERT_AT(2121, offsetof(CPlayerGuiDef, ControllerAGraphic) == 0x648);
FABLE_STATIC_ASSERT_AT(2122, offsetof(CPlayerGuiDef, ControllerBGraphic) == 0x64c);
FABLE_STATIC_ASSERT_AT(2123, offsetof(CPlayerGuiDef, ControllerXGraphic) == 0x650);
FABLE_STATIC_ASSERT_AT(2124, offsetof(CPlayerGuiDef, ControllerYGraphic) == 0x654);
FABLE_STATIC_ASSERT_AT(2125, offsetof(CPlayerGuiDef, ControllerDPadGraphic) == 0x658);
FABLE_STATIC_ASSERT_AT(2126, offsetof(CPlayerGuiDef, ControllerDPadDownGraphic) == 0x65c);
FABLE_STATIC_ASSERT_AT(2127, offsetof(CPlayerGuiDef, ControllerDPadLeftGraphic) == 0x660);
FABLE_STATIC_ASSERT_AT(2128, offsetof(CPlayerGuiDef, ControllerDPadRightGraphic) == 0x664);
FABLE_STATIC_ASSERT_AT(2129, offsetof(CPlayerGuiDef, ControllerDPadUpGraphic) == 0x668);
FABLE_STATIC_ASSERT_AT(2130, offsetof(CPlayerGuiDef, ControllerThumbLeftGraphic) == 0x66c);
FABLE_STATIC_ASSERT_AT(2131, offsetof(CPlayerGuiDef, ControllerThumbRightGraphic) == 0x670);
FABLE_STATIC_ASSERT_AT(2132, offsetof(CPlayerGuiDef, ControllerThumbClickLeftGraphic) == 0x674);
FABLE_STATIC_ASSERT_AT(2133, offsetof(CPlayerGuiDef, ControllerThumbClickRightGraphic) == 0x678);
FABLE_STATIC_ASSERT_AT(2134, offsetof(CPlayerGuiDef, ControllerBackGraphic) == 0x67c);
FABLE_STATIC_ASSERT_AT(2135, offsetof(CPlayerGuiDef, ControllerStartGraphic) == 0x680);
FABLE_STATIC_ASSERT_AT(2136, offsetof(CPlayerGuiDef, ControllerTriggerLeftGraphic) == 0x684);
FABLE_STATIC_ASSERT_AT(2137, offsetof(CPlayerGuiDef, ControllerTriggerRightGraphic) == 0x688);
FABLE_STATIC_ASSERT_AT(2138, offsetof(CPlayerGuiDef, ControllerTriggerBlackGraphic) == 0x68c);
FABLE_STATIC_ASSERT_AT(2139, offsetof(CPlayerGuiDef, ControllerTriggerWhiteGraphic) == 0x690);
FABLE_STATIC_ASSERT_AT(2140, offsetof(CPlayerGuiDef, ControllerGraphicOffset_X) == 0x694);
FABLE_STATIC_ASSERT_AT(2141, offsetof(CPlayerGuiDef, ControllerGraphicOffset_Y) == 0x698);
FABLE_STATIC_ASSERT_AT(2142, offsetof(CPlayerGuiDef, ControllerGraphicTextOffset_X) == 0x69c);
FABLE_STATIC_ASSERT_AT(2143, offsetof(CPlayerGuiDef, ControllerGraphicTextOffset_Y) == 0x6a0);
FABLE_STATIC_ASSERT_AT(2144, offsetof(CPlayerGuiDef, ControllerClickGraphicTextOffset_X) == 0x6a4);
FABLE_STATIC_ASSERT_AT(2145, offsetof(CPlayerGuiDef, ControllerClickGraphicTextOffset_Y) == 0x6a8);
FABLE_STATIC_ASSERT_AT(2146, offsetof(CPlayerGuiDef, ControllerTriggerGraphicTextOffset_X) == 0x6ac);
FABLE_STATIC_ASSERT_AT(2147, offsetof(CPlayerGuiDef, ControllerTriggerGraphicTextOffset_Y) == 0x6b0);
FABLE_STATIC_ASSERT_AT(2148, offsetof(CPlayerGuiDef, MenuConfirmPos_X) == 0x6b4);
FABLE_STATIC_ASSERT_AT(2149, offsetof(CPlayerGuiDef, MenuConfirmPos_Y) == 0x6b8);
FABLE_STATIC_ASSERT_AT(2150, offsetof(CPlayerGuiDef, MenuConfirmTextPos_X) == 0x6bc);
FABLE_STATIC_ASSERT_AT(2151, offsetof(CPlayerGuiDef, MenuConfirmTextPos_Y) == 0x6c0);
FABLE_STATIC_ASSERT_AT(2152, offsetof(CPlayerGuiDef, MenuConfirmGraphic) == 0x6c4);
FABLE_STATIC_ASSERT_AT(2153, offsetof(CPlayerGuiDef, MenuCancelPos_X) == 0x6c8);
FABLE_STATIC_ASSERT_AT(2154, offsetof(CPlayerGuiDef, MenuCancelPos_Y) == 0x6cc);
FABLE_STATIC_ASSERT_AT(2155, offsetof(CPlayerGuiDef, MenuCancelTextPos_X) == 0x6d0);
FABLE_STATIC_ASSERT_AT(2156, offsetof(CPlayerGuiDef, MenuCancelTextPos_Y) == 0x6d4);
FABLE_STATIC_ASSERT_AT(2157, offsetof(CPlayerGuiDef, MenuCancelGraphic) == 0x6d8);
FABLE_STATIC_ASSERT_AT(2158, offsetof(CPlayerGuiDef, QuickAccessDPadGraphic) == 0x6dc);
FABLE_STATIC_ASSERT_AT(2159, offsetof(CPlayerGuiDef, QuickAccessMenuGraphic) == 0x6e0);
FABLE_STATIC_ASSERT_AT(2160, offsetof(CPlayerGuiDef, QuickAccessLampEffect) == 0x6e4);
FABLE_STATIC_ASSERT_AT(2161, offsetof(CPlayerGuiDef, QuickAccessGuildSealEffect) == 0x6e8);
FABLE_STATIC_ASSERT_AT(2162, offsetof(CPlayerGuiDef, QuickAccessMainGuildSealEffect) == 0x6ec);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_QUICKACCESSEFFECTOFFSET
FABLE_STATIC_ASSERT_AT(2164, offsetof(CPlayerGuiDef, QuickAccessEffectOffset) == 0x6f0);
#else
FABLE_STATIC_ASSERT_AT(2166, offsetof(CPlayerGuiDef, QuickAccessEffectOffset_X) == 0x6f0);
FABLE_STATIC_ASSERT_AT(2167, offsetof(CPlayerGuiDef, QuickAccessEffectOffset_Y) == 0x6f4);
#endif
FABLE_STATIC_ASSERT_AT(2169, offsetof(CPlayerGuiDef, QuickAccessAbilityCrossOffset_X) == 0x6f8);
FABLE_STATIC_ASSERT_AT(2170, offsetof(CPlayerGuiDef, QuickAccessAbilityCrossOffset_Y) == 0x6fc);
FABLE_STATIC_ASSERT_AT(2171, offsetof(CPlayerGuiDef, HotBarSingleGraphic) == 0x700);
FABLE_STATIC_ASSERT_AT(2172, offsetof(CPlayerGuiDef, HotBarMainGraphic) == 0x704);
FABLE_STATIC_ASSERT_AT(2173, offsetof(CPlayerGuiDef, HotBarEndGraphics) == 0x708);
FABLE_STATIC_ASSERT_AT(2174, offsetof(CPlayerGuiDef, HotBarOffset_X) == 0x714);
FABLE_STATIC_ASSERT_AT(2175, offsetof(CPlayerGuiDef, HotBarOffset_Y) == 0x718);
FABLE_STATIC_ASSERT_AT(2176, offsetof(CPlayerGuiDef, HotBarEndOffset_X) == 0x71c);
FABLE_STATIC_ASSERT_AT(2177, offsetof(CPlayerGuiDef, HotBarEndOffset_Y) == 0x720);
FABLE_STATIC_ASSERT_AT(2178, offsetof(CPlayerGuiDef, HotBarItemWidth) == 0x724);
FABLE_STATIC_ASSERT_AT(2179, offsetof(CPlayerGuiDef, QuickAccessItemButtons) == 0x728);
FABLE_STATIC_ASSERT_AT(2180, offsetof(CPlayerGuiDef, ContextSensitiveItemButtons) == 0x734);
FABLE_STATIC_ASSERT_AT(2181, offsetof(CPlayerGuiDef, TargetingCursorSectionEnemyEmptyGraphic) == 0x740);
FABLE_STATIC_ASSERT_AT(2182, offsetof(CPlayerGuiDef, CompassGraphic) == 0x744);
FABLE_STATIC_ASSERT_AT(2183, offsetof(CPlayerGuiDef, CompassPos_X) == 0x748);
FABLE_STATIC_ASSERT_AT(2184, offsetof(CPlayerGuiDef, CompassPos_Y) == 0x74c);
FABLE_STATIC_ASSERT_AT(2185, offsetof(CPlayerGuiDef, CompassShadowGraphic) == 0x750);
FABLE_STATIC_ASSERT_AT(2186, offsetof(CPlayerGuiDef, CompassShadowOffset_X) == 0x754);
FABLE_STATIC_ASSERT_AT(2187, offsetof(CPlayerGuiDef, CompassShadowOffset_Y) == 0x758);
FABLE_STATIC_ASSERT_AT(2188, offsetof(CPlayerGuiDef, AbilityButtonTalkGraphic) == 0x75c);
FABLE_STATIC_ASSERT_AT(2189, offsetof(CPlayerGuiDef, AbilityButtonActivateGraphic) == 0x760);
FABLE_STATIC_ASSERT_AT(2190, offsetof(CPlayerGuiDef, AbilityButtonBlockGraphic) == 0x764);
FABLE_STATIC_ASSERT_AT(2191, offsetof(CPlayerGuiDef, AbilityButtonUnarmedGraphic) == 0x768);
FABLE_STATIC_ASSERT_AT(2192, offsetof(CPlayerGuiDef, AbilityButtonMeleeGraphic) == 0x76c);
FABLE_STATIC_ASSERT_AT(2193, offsetof(CPlayerGuiDef, AbilityButtonRangedGraphic) == 0x770);
FABLE_STATIC_ASSERT_AT(2194, offsetof(CPlayerGuiDef, AbilityButtonSheatheAxeGraphic) == 0x774);
FABLE_STATIC_ASSERT_AT(2195, offsetof(CPlayerGuiDef, AbilityButtonSheatheBowGraphic) == 0x778);
FABLE_STATIC_ASSERT_AT(2196, offsetof(CPlayerGuiDef, AbilityButtonSheatheMaceGraphic) == 0x77c);
FABLE_STATIC_ASSERT_AT(2197, offsetof(CPlayerGuiDef, AbilityButtonSheatheStickGraphic) == 0x780);
FABLE_STATIC_ASSERT_AT(2198, offsetof(CPlayerGuiDef, AbilityButtonSheatheSwordGraphic) == 0x784);
#ifndef FABLE_RETAIL_CPLAYERGUIDEF_FLOURISH
FABLE_STATIC_ASSERT_AT(2200, offsetof(CPlayerGuiDef, AbilityButtonFlourishEffectPos_X) == 0x788);
#endif
#ifndef FABLE_RETAIL_CPLAYERGUIDEF_FLOURISH
FABLE_STATIC_ASSERT_AT(2203, offsetof(CPlayerGuiDef, AbilityButtonFlourishEffectPos_Y) == 0x78c);
#endif
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_FLOURISH
FABLE_STATIC_ASSERT_AT(2206, offsetof(CPlayerGuiDef, AbilityButtonFlourishEffectPos) == 0x788);
FABLE_STATIC_ASSERT_AT(2207, offsetof(CPlayerGuiDef, AbilityButtonFlourishGraphicOffset) == 0x794);
#endif
FABLE_STATIC_ASSERT_AT(2209, offsetof(CPlayerGuiDef, AbilityButtonFlourishGraphic) == 0x790);
#ifndef FABLE_RETAIL_CPLAYERGUIDEF_FLOURISH
FABLE_STATIC_ASSERT_AT(2211, offsetof(CPlayerGuiDef, AbilityButtonFlourishGraphicOffset_X) == 0x794);
#endif
#ifndef FABLE_RETAIL_CPLAYERGUIDEF_FLOURISH
FABLE_STATIC_ASSERT_AT(2214, offsetof(CPlayerGuiDef, AbilityButtonFlourishGraphicOffset_Y) == 0x798);
#endif
FABLE_STATIC_ASSERT_AT(2216, offsetof(CPlayerGuiDef, ABXYButtonMiddleGraphic) == 0x79c);
FABLE_STATIC_ASSERT_AT(2217, offsetof(CPlayerGuiDef, ABXYAbilityLevelInitialOffset_X) == 0x7a0);
FABLE_STATIC_ASSERT_AT(2218, offsetof(CPlayerGuiDef, ABXYAbilityLevelInitialOffset_Y) == 0x7a4);
FABLE_STATIC_ASSERT_AT(2219, offsetof(CPlayerGuiDef, ABXYAbilityLevelOffset_X) == 0x7a8);
FABLE_STATIC_ASSERT_AT(2220, offsetof(CPlayerGuiDef, ABXYAbilityLevelOffset_Y) == 0x7ac);
FABLE_STATIC_ASSERT_AT(2221, offsetof(CPlayerGuiDef, ABXYAbilityUnavailableGraphic) == 0x7b0);
FABLE_STATIC_ASSERT_AT(2222, offsetof(CPlayerGuiDef, ABXYAbilityUncastableGraphic) == 0x7b4);
FABLE_STATIC_ASSERT_AT(2223, offsetof(CPlayerGuiDef, ABXYAbilitySwitchGraphic) == 0x7b8);
FABLE_STATIC_ASSERT_AT(2224, offsetof(CPlayerGuiDef, ABXYAbilityShieldOffGraphic) == 0x7bc);
FABLE_STATIC_ASSERT_AT(2225, offsetof(CPlayerGuiDef, ABXYRunGraphic) == 0x7c0);
FABLE_STATIC_ASSERT_AT(2226, offsetof(CPlayerGuiDef, ABXYTargetingEnterGraphic) == 0x7c4);
FABLE_STATIC_ASSERT_AT(2227, offsetof(CPlayerGuiDef, ABXYTargetingCancelGraphic) == 0x7c8);
FABLE_STATIC_ASSERT_AT(2228, offsetof(CPlayerGuiDef, ABXYButtonFadeDurationSeconds) == 0x7cc);
FABLE_STATIC_ASSERT_AT(2229, offsetof(CPlayerGuiDef, TargetingBorderLeftGraphic) == 0x7d0);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_TARGETING
FABLE_STATIC_ASSERT_AT(2231, offsetof(CPlayerGuiDef, TargetingBorderLeftPos) == 0x7d4);
FABLE_STATIC_ASSERT_AT(2232, offsetof(CPlayerGuiDef, TargetingBorderRightGraphic) == 0x7dc);
FABLE_STATIC_ASSERT_AT(2233, offsetof(CPlayerGuiDef, TargetingBorderRightPos) == 0x7e0);
#else
FABLE_STATIC_ASSERT_AT(2235, offsetof(CPlayerGuiDef, TargetingBorderLeftPos_X) == 0x7d4);
FABLE_STATIC_ASSERT_AT(2236, offsetof(CPlayerGuiDef, TargetingBorderLeftPos_Y) == 0x7d8);
FABLE_STATIC_ASSERT_AT(2237, offsetof(CPlayerGuiDef, TargetingBorderRightGraphic) == 0x7dc);
FABLE_STATIC_ASSERT_AT(2238, offsetof(CPlayerGuiDef, TargetingBorderRightPos_X) == 0x7e0);
FABLE_STATIC_ASSERT_AT(2239, offsetof(CPlayerGuiDef, TargetingBorderRightPos_Y) == 0x7e4);
#endif
FABLE_STATIC_ASSERT_AT(2241, offsetof(CPlayerGuiDef, InteractButtonBorderGraphic) == 0x7e8);
FABLE_STATIC_ASSERT_AT(2242, offsetof(CPlayerGuiDef, InteractButtonBorderOffset_X) == 0x7ec);
FABLE_STATIC_ASSERT_AT(2243, offsetof(CPlayerGuiDef, InteractButtonBorderOffset_Y) == 0x7f0);
FABLE_STATIC_ASSERT_AT(2244, offsetof(CPlayerGuiDef, InteractButtonTooltipOffset_X) == 0x7f4);
FABLE_STATIC_ASSERT_AT(2245, offsetof(CPlayerGuiDef, InteractButtonTooltipOffset_Y) == 0x7f8);
FABLE_STATIC_ASSERT_AT(2246, offsetof(CPlayerGuiDef, AbilityButtons) == 0x7fc);
FABLE_STATIC_ASSERT_AT(2247, offsetof(CPlayerGuiDef, SpecialAbilityButtons) == 0x808);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_DAMAGE
FABLE_STATIC_ASSERT_AT(2249, offsetof(CPlayerGuiDef, DigitPos) == 0x814);
FABLE_STATIC_ASSERT_AT(2250, offsetof(CPlayerGuiDef, DigitHeroPos) == 0x81c);
FABLE_STATIC_ASSERT_AT(2251, offsetof(CPlayerGuiDef, DigitHeroOffset) == 0x824);
#else
FABLE_STATIC_ASSERT_AT(2253, offsetof(CPlayerGuiDef, DigitPos_X) == 0x814);
FABLE_STATIC_ASSERT_AT(2254, offsetof(CPlayerGuiDef, DigitPos_Y) == 0x818);
FABLE_STATIC_ASSERT_AT(2255, offsetof(CPlayerGuiDef, DigitHeroPos_X) == 0x81c);
FABLE_STATIC_ASSERT_AT(2256, offsetof(CPlayerGuiDef, DigitHeroPos_Y) == 0x820);
FABLE_STATIC_ASSERT_AT(2257, offsetof(CPlayerGuiDef, DigitHeroOffset_X) == 0x824);
FABLE_STATIC_ASSERT_AT(2258, offsetof(CPlayerGuiDef, DigitHeroOffset_Y) == 0x828);
#endif
FABLE_STATIC_ASSERT_AT(2260, offsetof(CPlayerGuiDef, DigitGraphics) == 0x82c);
FABLE_STATIC_ASSERT_AT(2261, offsetof(CPlayerGuiDef, RegionDisplayPos_X) == 0x838);
FABLE_STATIC_ASSERT_AT(2262, offsetof(CPlayerGuiDef, RegionDisplayPos_Y) == 0x83c);
FABLE_STATIC_ASSERT_AT(2263, offsetof(CPlayerGuiDef, InfoDisplayPos_X) == 0x840);
FABLE_STATIC_ASSERT_AT(2264, offsetof(CPlayerGuiDef, InfoDisplayPos_Y) == 0x844);
FABLE_STATIC_ASSERT_AT(2265, offsetof(CPlayerGuiDef, HeroSprintBarLeftGraphic) == 0x848);
FABLE_STATIC_ASSERT_AT(2266, offsetof(CPlayerGuiDef, HeroSprintBarLeftGlowGraphic) == 0x84c);
FABLE_STATIC_ASSERT_AT(2267, offsetof(CPlayerGuiDef, HeroSprintBarMiddleGraphic) == 0x850);
FABLE_STATIC_ASSERT_AT(2268, offsetof(CPlayerGuiDef, HeroSprintBarMiddleGlowGraphic) == 0x854);
FABLE_STATIC_ASSERT_AT(2269, offsetof(CPlayerGuiDef, HeroSprintBarRightGraphic) == 0x858);
FABLE_STATIC_ASSERT_AT(2270, offsetof(CPlayerGuiDef, HeroSprintBarRightGlowGraphic) == 0x85c);
FABLE_STATIC_ASSERT_AT(2271, offsetof(CPlayerGuiDef, HeroSprintBarInnerGraphic) == 0x860);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_MINIGAME_OFFSET
FABLE_STATIC_ASSERT_AT(2273, offsetof(CPlayerGuiDef, HeroSprintBarInnerGraphicOffset) == 0x864);
#else
FABLE_STATIC_ASSERT_AT(2275, offsetof(CPlayerGuiDef, HeroSprintBarInnerGraphicOffset_X) == 0x864);
FABLE_STATIC_ASSERT_AT(2276, offsetof(CPlayerGuiDef, HeroSprintBarInnerGraphicOffset_Y) == 0x868);
#endif
FABLE_STATIC_ASSERT_AT(2278, offsetof(CPlayerGuiDef, HighlightStartColour) == 0x86c);
FABLE_STATIC_ASSERT_AT(2279, offsetof(CPlayerGuiDef, HighlightEndColour) == 0x878);
FABLE_STATIC_ASSERT_AT(2280, offsetof(CPlayerGuiDef, HighlightStartWidthWorldSpace) == 0x884);
FABLE_STATIC_ASSERT_AT(2281, offsetof(CPlayerGuiDef, HighlightEndWidthWorldSpace) == 0x890);
FABLE_STATIC_ASSERT_AT(2282, offsetof(CPlayerGuiDef, HighlightStartWidthScreenSpace) == 0x89c);
FABLE_STATIC_ASSERT_AT(2283, offsetof(CPlayerGuiDef, HighlightEndWidthScreenSpace) == 0x8a8);
FABLE_STATIC_ASSERT_AT(2284, offsetof(CPlayerGuiDef, HighlightFadeSteps) == 0x8b4);
FABLE_STATIC_ASSERT_AT(2285, offsetof(CPlayerGuiDef, NumberOfSecondsForContainerItemToReachFullSize) == 0x8c0);
#ifdef FABLE_RETAIL_CPLAYERGUIDEF_CONTAINERITEM
FABLE_STATIC_ASSERT_AT(2287, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaTLPos) == 0x8c4);
FABLE_STATIC_ASSERT_AT(2288, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaBRPos) == 0x8cc);
#else
FABLE_STATIC_ASSERT_AT(2290, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaTLPos_X) == 0x8c4);
FABLE_STATIC_ASSERT_AT(2291, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaTLPos_Y) == 0x8c8);
FABLE_STATIC_ASSERT_AT(2292, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaBRPos_X) == 0x8cc);
FABLE_STATIC_ASSERT_AT(2293, offsetof(CPlayerGuiDef, ContainerItemDisplayAreaBRPos_Y) == 0x8d0);
#endif
FABLE_STATIC_ASSERT_AT(2295, offsetof(CPlayerGuiDef, NumberOfSecondsForContainerItemToRotate) == 0x8d4);
FABLE_STATIC_ASSERT_AT(2296, offsetof(CPlayerGuiDef, NumberOfSecondsForContainerItemToStayAtFullSize) == 0x8d8);
FABLE_STATIC_ASSERT_AT(2297, offsetof(CPlayerGuiDef, ContainerItemDisplayBackgroundColour) == 0x8dc);
FABLE_STATIC_ASSERT_AT(2298, offsetof(CPlayerGuiDef, ScreenMessageTextPos_X) == 0x8e0);
FABLE_STATIC_ASSERT_AT(2299, offsetof(CPlayerGuiDef, ScreenMessageTextPos_Y) == 0x8e4);
FABLE_STATIC_ASSERT_AT(2300, offsetof(CPlayerGuiDef, ScreenMessageTextColour) == 0x8e8);
FABLE_STATIC_ASSERT_AT(2301, offsetof(CPlayerGuiDef, ScreenMessageTextDropShadowOffset_X) == 0x8ec);
FABLE_STATIC_ASSERT_AT(2302, offsetof(CPlayerGuiDef, ScreenMessageTextDropShadowOffset_Y) == 0x8f0);
FABLE_STATIC_ASSERT_AT(2303, offsetof(CPlayerGuiDef, ScreenMessageTextDropShadowColour) == 0x8f4);
FABLE_STATIC_ASSERT_AT(2304, offsetof(CPlayerGuiDef, ScreenMessageFont_PStringData) == 0x8f8);
FABLE_STATIC_ASSERT_AT(2305, offsetof(CPlayerGuiDef, ScreenMessageNextMessageTextOffset_X) == 0x8fc);
FABLE_STATIC_ASSERT_AT(2306, offsetof(CPlayerGuiDef, ScreenMessageNextMessageTextOffset_Y) == 0x900);
FABLE_STATIC_ASSERT_AT(2307, offsetof(CPlayerGuiDef, MaximumNumberOfScreenMessages) == 0x904);
FABLE_STATIC_ASSERT_AT(2308, offsetof(CPlayerGuiDef, NumberOfSecondsScreenMessageStaysOnScreen) == 0x908);
FABLE_STATIC_ASSERT_AT(2309, offsetof(CPlayerGuiDef, NumberOfCharactersScreenMessageAddsPerFrame) == 0x90c);
FABLE_STATIC_ASSERT_AT(2310, offsetof(CPlayerGuiDef, TutorialText) == 0x910);
FABLE_STATIC_ASSERT_AT(2311, offsetof(CPlayerGuiDef, TutorialLogBookText) == 0x91c);
FABLE_STATIC_ASSERT_AT(2312, offsetof(CPlayerGuiDef, TutorialGuildSealGraphics) == 0x928);
FABLE_STATIC_ASSERT_AT(2313, offsetof(CPlayerGuiDef, ScriptSprites) == 0x934);
FABLE_STATIC_ASSERT_AT(2314, offsetof(CPlayerGuiDef, GameActionValues) == 0x940);
FABLE_STATIC_ASSERT_AT(2315, offsetof(CPlayerGuiDef, MiniMapGraphics) == 0x94c);
FABLE_STATIC_ASSERT_AT(2316, offsetof(CPlayerGuiDef, MiniMapMarkerGraphics) == 0x958);
FABLE_STATIC_ASSERT_AT(2317, offsetof(CPlayerGuiDef, MiniMapScreenOrigin_X) == 0x964);
FABLE_STATIC_ASSERT_AT(2318, offsetof(CPlayerGuiDef, MiniMapScreenOrigin_Y) == 0x968);
FABLE_STATIC_ASSERT_AT(2319, offsetof(CPlayerGuiDef, MiniMapScreenSize_X) == 0x96c);
FABLE_STATIC_ASSERT_AT(2320, offsetof(CPlayerGuiDef, MiniMapScreenSize_Y) == 0x970);
FABLE_STATIC_ASSERT_AT(2321, offsetof(CPlayerGuiDef, MiniMapScreenRadius) == 0x974);
FABLE_STATIC_ASSERT_AT(2322, offsetof(CPlayerGuiDef, MiniMapTextureWidth) == 0x978);
FABLE_STATIC_ASSERT_AT(2323, offsetof(CPlayerGuiDef, MiniMapMarkerTextureWidth) == 0x97c);
FABLE_STATIC_ASSERT_AT(2324, offsetof(CPlayerGuiDef, MiniMapWorldResolution) == 0x980);
FABLE_STATIC_ASSERT_AT(2325, offsetof(CPlayerGuiDef, MiniMapPassableColour) == 0x984);
FABLE_STATIC_ASSERT_AT(2326, offsetof(CPlayerGuiDef, MiniMapImpassableColour) == 0x988);
FABLE_STATIC_ASSERT_AT(2327, offsetof(CPlayerGuiDef, MiniMapWaterColour) == 0x98c);
FABLE_STATIC_ASSERT_AT(2328, offsetof(CPlayerGuiDef, MiniMapMaplessColour) == 0x990);
FABLE_STATIC_ASSERT_AT(2329, offsetof(CPlayerGuiDef, MiniMapImpassableWaterColour) == 0x994);
FABLE_STATIC_ASSERT_AT(2330, offsetof(CPlayerGuiDef, MaxMinimapZoneColours) == 0x998);
FABLE_STATIC_ASSERT_AT(2331, offsetof(CPlayerGuiDef, MaxMinimapThemeColours) == 0x99c);
FABLE_STATIC_ASSERT_AT(2332, offsetof(CPlayerGuiDef, MinimapZoneColours) == 0x9a0);
FABLE_STATIC_ASSERT_AT(2333, offsetof(CPlayerGuiDef, MinimapThemeColours) == 0x9ac);
FABLE_STATIC_ASSERT_AT(2334, offsetof(CPlayerGuiDef, RegionChangeTLOffset_X) == 0x9b8);
FABLE_STATIC_ASSERT_AT(2335, offsetof(CPlayerGuiDef, RegionChangeTLOffset_Y) == 0x9bc);
FABLE_STATIC_ASSERT_AT(2336, offsetof(CPlayerGuiDef, RegionChangeTMOffset_X) == 0x9c0);
FABLE_STATIC_ASSERT_AT(2337, offsetof(CPlayerGuiDef, RegionChangeTMOffset_Y) == 0x9c4);
FABLE_STATIC_ASSERT_AT(2338, offsetof(CPlayerGuiDef, RegionChangeTROffset_X) == 0x9c8);
FABLE_STATIC_ASSERT_AT(2339, offsetof(CPlayerGuiDef, RegionChangeTROffset_Y) == 0x9cc);
FABLE_STATIC_ASSERT_AT(2340, offsetof(CPlayerGuiDef, RegionChangeBLOffset_X) == 0x9d0);
FABLE_STATIC_ASSERT_AT(2341, offsetof(CPlayerGuiDef, RegionChangeBLOffset_Y) == 0x9d4);
FABLE_STATIC_ASSERT_AT(2342, offsetof(CPlayerGuiDef, RegionChangeBMOffset_X) == 0x9d8);
FABLE_STATIC_ASSERT_AT(2343, offsetof(CPlayerGuiDef, RegionChangeBMOffset_Y) == 0x9dc);
FABLE_STATIC_ASSERT_AT(2344, offsetof(CPlayerGuiDef, RegionChangeBROffset_X) == 0x9e0);
FABLE_STATIC_ASSERT_AT(2345, offsetof(CPlayerGuiDef, RegionChangeBROffset_Y) == 0x9e4);
FABLE_STATIC_ASSERT_AT(2346, offsetof(CPlayerGuiDef, RegionChangeTLGraphic) == 0x9e8);
FABLE_STATIC_ASSERT_AT(2347, offsetof(CPlayerGuiDef, RegionChangeTMGraphic) == 0x9ec);
FABLE_STATIC_ASSERT_AT(2348, offsetof(CPlayerGuiDef, RegionChangeTRGraphic) == 0x9f0);
FABLE_STATIC_ASSERT_AT(2349, offsetof(CPlayerGuiDef, RegionChangeBLGraphic) == 0x9f4);
FABLE_STATIC_ASSERT_AT(2350, offsetof(CPlayerGuiDef, RegionChangeBMGraphic) == 0x9f8);
FABLE_STATIC_ASSERT_AT(2351, offsetof(CPlayerGuiDef, RegionChangeBRGraphic) == 0x9fc);
FABLE_STATIC_ASSERT_AT(2352, offsetof(CPlayerGuiDef, RegionChangeBorderLeftOffset_X) == 0xa00);
FABLE_STATIC_ASSERT_AT(2353, offsetof(CPlayerGuiDef, RegionChangeBorderLeftOffset_Y) == 0xa04);
FABLE_STATIC_ASSERT_AT(2354, offsetof(CPlayerGuiDef, RegionChangeBorderRightOffset_X) == 0xa08);
FABLE_STATIC_ASSERT_AT(2355, offsetof(CPlayerGuiDef, RegionChangeBorderRightOffset_Y) == 0xa0c);
FABLE_STATIC_ASSERT_AT(2356, offsetof(CPlayerGuiDef, RegionChangeBorderLeftGraphic) == 0xa10);
FABLE_STATIC_ASSERT_AT(2357, offsetof(CPlayerGuiDef, RegionChangeBorderRightGraphic) == 0xa14);
FABLE_STATIC_ASSERT_AT(2358, offsetof(CPlayerGuiDef, RegionChangeGuildSealBorderGraphic) == 0xa18);
FABLE_STATIC_ASSERT_AT(2359, offsetof(CPlayerGuiDef, RegionChangeGuildSealBorderOffset_X) == 0xa1c);
FABLE_STATIC_ASSERT_AT(2360, offsetof(CPlayerGuiDef, RegionChangeGuildSealBorderOffset_Y) == 0xa20);
FABLE_STATIC_ASSERT_AT(2361, offsetof(CPlayerGuiDef, RegionChangeGuildSealGraphics) == 0xa24);
FABLE_STATIC_ASSERT_AT(2362, offsetof(CPlayerGuiDef, LoadProgressBarLeftGraphic) == 0xa30);
FABLE_STATIC_ASSERT_AT(2363, offsetof(CPlayerGuiDef, LoadProgressBarMidGraphic) == 0xa34);
FABLE_STATIC_ASSERT_AT(2364, offsetof(CPlayerGuiDef, LoadProgressBarRightGraphic) == 0xa38);
FABLE_STATIC_ASSERT_AT(2365, offsetof(CPlayerGuiDef, LoadProgressBarInnerGraphic) == 0xa3c);
FABLE_STATIC_ASSERT_AT(2366, offsetof(CPlayerGuiDef, LoadProgressBackdropGraphics) == 0xa40);
FABLE_STATIC_ASSERT_AT(2367, offsetof(CPlayerGuiDef, TavernGameBlockTLOffset_X) == 0xa4c);
FABLE_STATIC_ASSERT_AT(2368, offsetof(CPlayerGuiDef, TavernGameBlockTLOffset_Y) == 0xa50);
FABLE_STATIC_ASSERT_AT(2369, offsetof(CPlayerGuiDef, TavernGameBlockTMOffset_X) == 0xa54);
FABLE_STATIC_ASSERT_AT(2370, offsetof(CPlayerGuiDef, TavernGameBlockTMOffset_Y) == 0xa58);
FABLE_STATIC_ASSERT_AT(2371, offsetof(CPlayerGuiDef, TavernGameBlockTROffset_X) == 0xa5c);
FABLE_STATIC_ASSERT_AT(2372, offsetof(CPlayerGuiDef, TavernGameBlockTROffset_Y) == 0xa60);
FABLE_STATIC_ASSERT_AT(2373, offsetof(CPlayerGuiDef, TavernGameBlockBLOffset_X) == 0xa64);
FABLE_STATIC_ASSERT_AT(2374, offsetof(CPlayerGuiDef, TavernGameBlockBLOffset_Y) == 0xa68);
FABLE_STATIC_ASSERT_AT(2375, offsetof(CPlayerGuiDef, TavernGameBlockBMOffset_X) == 0xa6c);
FABLE_STATIC_ASSERT_AT(2376, offsetof(CPlayerGuiDef, TavernGameBlockBMOffset_Y) == 0xa70);
FABLE_STATIC_ASSERT_AT(2377, offsetof(CPlayerGuiDef, TavernGameBlockBROffset_X) == 0xa74);
FABLE_STATIC_ASSERT_AT(2378, offsetof(CPlayerGuiDef, TavernGameBlockBROffset_Y) == 0xa78);
FABLE_STATIC_ASSERT_AT(2379, offsetof(CPlayerGuiDef, TavernGameBlockTLGraphic) == 0xa7c);
FABLE_STATIC_ASSERT_AT(2380, offsetof(CPlayerGuiDef, TavernGameBlockTMGraphic) == 0xa80);
FABLE_STATIC_ASSERT_AT(2381, offsetof(CPlayerGuiDef, TavernGameBlockTRGraphic) == 0xa84);
FABLE_STATIC_ASSERT_AT(2382, offsetof(CPlayerGuiDef, TavernGameBlockBLGraphic) == 0xa88);
FABLE_STATIC_ASSERT_AT(2383, offsetof(CPlayerGuiDef, TavernGameBlockBMGraphic) == 0xa8c);
FABLE_STATIC_ASSERT_AT(2384, offsetof(CPlayerGuiDef, TavernGameBlockBRGraphic) == 0xa90);
FABLE_STATIC_ASSERT_AT(2385, offsetof(CPlayerGuiDef, RegionGraphFileName_PStringData) == 0xa94);
FABLE_STATIC_ASSERT_AT(2386, offsetof(CPlayerGuiDef, MouseCursorScaleX) == 0xa98);
FABLE_STATIC_ASSERT_AT(2387, offsetof(CPlayerGuiDef, MouseCursorScaleY) == 0xa9c);
FABLE_STATIC_ASSERT_AT(2388, offsetof(CPlayerGuiDef, MouseCursorGraphic) == 0xaa0);
FABLE_STATIC_ASSERT_AT(2389, offsetof(CPlayerGuiDef, MouseLMBGraphic) == 0xaa4);
FABLE_STATIC_ASSERT_AT(2390, offsetof(CPlayerGuiDef, MouseMMBGraphic) == 0xaa8);
FABLE_STATIC_ASSERT_AT(2391, offsetof(CPlayerGuiDef, MouseRMBGraphic) == 0xaac);
FABLE_STATIC_ASSERT_AT(2392, offsetof(CPlayerGuiDef, MouseOverlayGraphic) == 0xab0);

#endif // FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#endif // FABLE_ENGINE_CPLAYERGUIDEF_H
