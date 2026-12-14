// CTCFishing::FrameUpdate() -- the fishing mini-game state machine: instructions (tutorial once), waiting for a bite (the
//   "stop" prompt and a random wait), hooking (a press count and a rumble window), reeling (alternating pull / rest periods
//   with the escape / reel sounds, the line distance and strain, the escape / snap / caught checks and the hint texts) and
//   the caught stage; the per-frame press flag is cleared after every stage
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B0CD0, 3416 bytes, plain `ret`; five-entry stage switch table at 0x007B1A14.
// Callees: CTCBase::GetPlayerManager 0x00686D40 / GetWorld 0x00686A70, CPlayerManager::GetMainPlayer 0x00449970,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50 (the inline FableWin CPlayer::GetPPlayerCharacter, +0x34),
//   CVectorMap::LowerBound 0x0040F020 / const 0x004365B0, CTCHero::GiveTutorialForCategory 0x006C9FA0,
//   CWorld::GetWorldSeed 0x0049D810, GFRandom 0x004CDAE0, GFROR13 0x00497890, CWorld::GetFrame 0x0049D870,
//   CCharString 0x0099EBF0 / ~ 0x0099EAE0 / operator= 0x0099EFE0, 0x0099EFB0 / operator!= 0x0099E960, 0x0099E900,
//   CSubtitleRenderer::SetButton1OverrideText 0x0048F7C0 / SetButton2OverrideText 0x0048F881,
//   CDrawQuestInfo::DisplayMiniGameInfo 0x00654593, CThing::GetJoystickDeviceNumber 0x004C7CA0, CJoystick::AddRumble (slot 17),
//   CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00 / StopAttachedSound 0x0066ADD0, CTCFishing::GetPFishingRodDef 0x007B0880,
//   NGameText::CDataBank::GetTextBySymbol 0x009C95E0, CTCRegionDisplay::SetCurrentAreaName(const CWideString&, ..) 0x00639A90,
//   ~CWideString 0x0099B510, CTCFishing::FinishFishing 0x007B0950.
// Layout = Ego_r.pdb CTCFishing (no containers, = retail); retail CFishingDef (-4 after the FishTypes vector): PointsPerFishingLevel
//   +0x44, Slow/Normal/Fast/FastestFishingSpeed +0x48..+0x54, BaseWaitPeriodSeconds +0x64, MaxRandomWaitPeriodSeconds +0x68,
//   HookWindowSeconds +0x6C, BaseHookPresses +0x70, MaxRandomHookPresses +0x74; CFishingRodDef StrainReductionPerSecond +0x28,
//   MaxStrain +0x34, MaxLengthMetres +0x38; CTCFish PDef +0x0C, Speed +0x18; CFishDef Base/MaxRandomPullSeconds +0x40/+0x44,
//   Base/MaxRandomPullWaitSeconds +0x48/+0x4C; CTCHeroExperience FishingLevel +0x0C; CPlayerGui SubtitleRenderer +0x18
//   (Button1Alpha +0x78, DisplayingText +0xE5).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007b0cd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?FrameUpdate@CTCFishing@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_FISHING_STAGES_PASS33
#define FABLE_RETAIL_FISHING_UPDATE_PASS33
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCFISHING_DRAW_GETTERS
#define FABLE_RETAIL_CREATEFISH_PASS29
#define FABLE_RETAIL_CFISHDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CINPUTMANAGER_JOYSTICKS
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CJOYSTICK_INITRUMBLE_BODY_PASS26
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCFISHING_PASS22
#define FABLE_RETAIL_CTCFISHING_CANCELBUTTONPRESSED
#define FABLE_RETAIL_CFISHINGDEF_PASS22
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CUTSCENE
#define FABLE_RETAIL_CSUBTITLERENDERER_BUTTONOVERRIDE
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCFishing.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCFish.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CPlayerGui.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CFishDef.h"
#include "engine/CInputManager.h"
extern CInputManager* GPInputManager;
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#include "engine/GFRandom.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#define FABLE_RETAIL_CTCHERO_TUTORIAL
#define FABLE_RETAIL_CTCREGIONDISPLAY
#include "engine/ETutorialCategory.h"
#include "engine/CTCHero.h"
#include "engine/CTCRegionDisplay.h"
#include "engine/NGameText_CDataBank.h"

// The generated header is quarantined. RTTI gives CSubDefClassBase
// and the Ego_r fields start at +40 after natural float alignment.
class CFishingRodDef : public CSubDefClassBase {
public:
    float StrainReductionPerSecond;
    float DistanceDecreasePerPress;
    float PullingDistanceDecreasePerPress;
    float MaxStrain;
    float MaxLengthMetres;
};
FABLE_STATIC_ASSERT_AT(88, sizeof(CFishingRodDef) == 0x3c);

void CTCFishing::FrameUpdate()
{
    CSubtitleRenderer& subtitles = CPlayerGui::Get().GetSubtitleRenderer();
    if (Stage == STAGE_NONE)
        return;
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPPlayerCharacter();
    switch (Stage) {
    case STAGE_INSTRUCTIONS:
        if (!StageInitialised) {
            if (!InstructionsShown) {
                CTCHero* heroTC;
                if (GetParentThing().GetTC(TCI_HERO, &heroTC))
                    heroTC->GiveTutorialForCategory(TUTORIAL_CATEGORY_FISHING_GAME, false);
                InstructionsShown = true;
            }
            StageInitialised = true;
        } else if (!subtitles.IsDisplayingText())
            SetStage(STAGE_START);
        break;
    case STAGE_START:
        if (!StageInitialised) {
            const CFishingDef* def = PDef.Get();
            float seconds = def->BaseWaitPeriodSeconds + GFRandom((unsigned long)def->MaxRandomWaitPeriodSeconds, GetWorld().GetWorldSeed())
                - def->HookWindowSeconds * 0.5f;
            long fps = CMainGameComponent::GetConstantFPS();
            FrameStageFinishes = (long)(CWorld::GetFrame() + fps * seconds);
            StageInitialised = true;
            Strain = 0.0f;
            CPlayerGui::Get().GetSubtitleRenderer().SetButton2OverrideText("TEXT_GUI_FISHING_STOP");
            CPlayerGui::Get().GetQuestInfo().DisplayMiniGameInfo(true, MINIGAME_FISHING, 0);
        } else if (FrameStageFinishes <= CWorld::GetFrame())
            SetStage(STAGE_HOOK);
        break;
    case STAGE_HOOK:
        if (!StageInitialised) {
            const CFishingDef* def = PDef.Get();
            HookPresses = GFRandom(def->MaxRandomHookPresses, GetWorld().GetWorldSeed()) + def->BaseHookPresses;
            float hookWindow = PDef->HookWindowSeconds;
            long fps = CMainGameComponent::GetConstantFPS();
            FrameStageFinishes = (long)(CWorld::GetFrame() + fps * hookWindow);
            GPInputManager->GetJoystick(GetParentThing().GetJoystickDeviceNumber()).AddRumble(4,
                CJoystick::CInitRumble(0.35f, 0.75f, 0.0f, hookWindow, false), false);
            StageInitialised = true;
            CPlayerGui::Get().GetSubtitleRenderer().SetButton1OverrideText("TEXT_GUI_FISHING_PRESS");
            CPlayerGui::Get().GetSubtitleRenderer().SetButton1Alpha(0xff);
            CTCSoundPlayer* sound;
            if (hero->GetTC(TCI_SOUND_PLAYER, &sound))
                sound->PlayAttachedCriteria("FISHING_FISH_HOOKED", false, false, false, -1);
        } else if (CWorld::GetFrame() >= FrameStageFinishes || HookPresses == 0) {
            if (HookPresses == 0) {
                FrameStarted = CWorld::GetFrame();
                SetStage(STAGE_REEL);
            } else {
                SetStage(STAGE_START);
                CPlayerGui::Get().GetSubtitleRenderer().SetButton1Alpha(0x80);
            }
        }
        break;
    case STAGE_REEL:
        if (!StageInitialised) {
            unsigned long* seed = GetWorld().GetWorldSeed();
            *seed = *seed * 0x24a1 + 0x24df;
            *seed = GFROR13(*seed);
            MaxDistance = Distance = *seed % 5 + 5.0f;
            FrameReelFinishes = CWorld::GetFrame();
            Pulling = false;
            ReelingInSoundID = 0;
            FishEscapingSoundID = 0;
            StageInitialised = true;
        } else {
            const CTCFish* fish = 0;
            PFish.Get()->PeekTC(TCI_FISH, &fish);
            CDefPointer<const CFishDef> fishDef = fish->GetPDef();
            const CFishingRodDef* rod = GetPFishingRodDef();
            if (CWorld::GetFrame() > FrameReelFinishes) {
                Pulling = !Pulling;
                if (Pulling) {
                    float seconds = fishDef->BasePullSeconds + GFRandom((unsigned long)fishDef->MaxRandomPullSeconds, GetWorld().GetWorldSeed());
                    FrameReelFinishes += CMainGameComponent::GetConstantFPS() * seconds;
                    CTCSoundPlayer* sound;
                    if (!FishEscapingSoundID && hero->GetTC(TCI_SOUND_PLAYER, &sound))
                        FishEscapingSoundID = sound->PlayAttachedCriteria("FISHING_FISH_ESCAPING", false, false, false, -1);
                    unsigned long reelingInSoundID = ReelingInSoundID;
                    if (reelingInSoundID && hero->HasTC(TCI_SOUND_PLAYER)) {
                        static_cast<CTCSoundPlayer&>(hero->GetTC(TCI_SOUND_PLAYER)).StopAttachedSound(reelingInSoundID);
                        ReelingInSoundID = 0;
                    }
                } else {
                    float seconds = fishDef->BasePullWaitSeconds + GFRandom((unsigned long)fishDef->MaxRandomPullWaitSeconds, GetWorld().GetWorldSeed());
                    FrameReelFinishes += CMainGameComponent::GetConstantFPS() * seconds;
                    unsigned long fishEscapingSoundID = FishEscapingSoundID;
                    if (fishEscapingSoundID && hero->HasTC(TCI_SOUND_PLAYER)) {
                        static_cast<CTCSoundPlayer&>(hero->GetTC(TCI_SOUND_PLAYER)).StopAttachedSound(fishEscapingSoundID);
                        FishEscapingSoundID = 0;
                    }
                }
            }
            if (PressedThisFrame) {
                CTCSoundPlayer* sound;
                if (!ReelingInSoundID && !FishEscapingSoundID && hero->GetTC(TCI_SOUND_PLAYER, &sound))
                    ReelingInSoundID = sound->PlayAttachedCriteria("FISHING_REEL_IN", false, false, false, -1);
            } else {
                if (Pulling) {
                    CPlayerGui::Get().GetSubtitleRenderer().SetButton1Alpha(0x80);
                    Distance += fish->GetSpeed() / CMainGameComponent::GetConstantFPS();
                    GPInputManager->GetJoystick(GetParentThing().GetJoystickDeviceNumber()).AddRumble(4,
                        CJoystick::CInitRumble(0.75f, 0.25f, 0.1f, 0.1f, false), false);
                } else {
                    CPlayerGui::Get().GetSubtitleRenderer().SetButton1Alpha(0xff);
                    if (Strain > 0.0f) {
                        float reduction = 0.0f;
                        if (rod)
                            reduction = rod->StrainReductionPerSecond;
                        Strain -= reduction;
                        if (Strain < 0.0f)
                            Strain = 0.0f;
                    }
                }
                if (CWorld::GetFrame() - LastFramePressed > 10) {
                    unsigned long reelingInSoundID = ReelingInSoundID;
                    if (reelingInSoundID && hero->HasTC(TCI_SOUND_PLAYER)) {
                        static_cast<CTCSoundPlayer&>(hero->GetTC(TCI_SOUND_PLAYER)).StopAttachedSound(reelingInSoundID);
                        ReelingInSoundID = 0;
                    }
                }
            }
            float maxLength = 0.0f;
            if (rod)
                maxLength = rod->MaxLengthMetres;
            float maxStrain = 0.0f;
            if (rod)
                maxStrain = rod->MaxStrain;
            if (Distance >= maxLength) {
                const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
                CTCRegionDisplay* region = 0;
                hero->GetTC(TCI_REGION_DISPLAY, &region);
                region->SetCurrentAreaName(bank.GetTextBySymbol("TEXT_GUI_FISHING_GOT_AWAY"), -1.0f, false, false, true);
                CTCSoundPlayer* sound;
                if (hero->GetTC(TCI_SOUND_PLAYER, &sound))
                    sound->PlayAttachedCriteria("FISHING_FISH_ESCAPED", false, false, false, -1);
                FinishFishing(false);
            } else if (Strain >= maxStrain) {
                const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
                CTCRegionDisplay* region = 0;
                hero->GetTC(TCI_REGION_DISPLAY, &region);
                region->SetCurrentAreaName(bank.GetTextBySymbol("TEXT_GUI_FISHING_STRAIN_HIGH"), -1.0f, false, false, true);
                CTCSoundPlayer* sound;
                if (hero->GetTC(TCI_SOUND_PLAYER, &sound))
                    sound->PlayAttachedCriteria("FISHING_LINE_SNAPPED", false, false, false, -1);
                FinishFishing(false);
            } else if (Distance <= 0.0f) {
                long fps = CMainGameComponent::GetConstantFPS();
                float seconds = (float)(CWorld::GetFrame() - FrameStarted) / fps;
                if (seconds <= PDef->FastestFishingSpeed)
                    Score += 5;
                else if (seconds <= PDef->FastFishingSpeed)
                    Score += 4;
                else if (seconds <= PDef->NormalFishingSpeed)
                    Score += 3;
                else if (seconds <= PDef->SlowFishingSpeed)
                    Score += 2;
                else
                    Score += 1;
                CTCHeroExperience* experience;
                if (GetParentThing().GetTC(TCI_HERO_EXPERIENCE, &experience) && Score >= PDef->PointsPerFishingLevel) {
                    experience->SetFishingLevel(experience->GetFishingLevel() + 1);
                    Score -= PDef->PointsPerFishingLevel;
                }
                SetStage(STAGE_FINISH);
            } else {
                CTCRegionDisplay* region;
                if (hero->GetTC(TCI_REGION_DISPLAY, &region) && region && TextTimer == 0) {
                    CCharString text("");
                    if (Strain >= maxStrain * 0.8f)
                        text = "TEXT_GUI_FISHING_LINE_STRAIN";
                    else if (Distance > maxLength * 0.8f)
                        text = "TEXT_GUI_FISHING_GET_AWAY";
                    else if (Distance < maxLength * 0.2f)
                        text = "TEXT_GUI_FISHING_NEARLY_THERE";
                    if (text != "")
                        TextTimer = (long)(CMainGameComponent::GetConstantFPS() * 0.5f);
                    if (Text != text) {
                        Text = text;
                        const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
                        region->SetCurrentAreaName(bank.GetTextBySymbol(Text), -1.0f, false, false, true);
                    }
                } else
                    --TextTimer;
            }
        }
        break;
    case STAGE_FINISH: {
        CTCSoundPlayer* sound;
        if (hero->GetTC(TCI_SOUND_PLAYER, &sound))
            sound->PlayAttachedCriteria("FISHING_FISH_CAUGHT", false, false, false, -1);
        CTCRegionDisplay* region = 0;
        hero->GetTC(TCI_REGION_DISPLAY, &region);
        const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
        region->SetCurrentAreaName(bank.GetTextBySymbol("TEXT_GUI_FISHING_CAUGHT"), -1.0f, false, false, true);
        FinishFishing(true);
        break;
    }
    }
    PressedThisFrame = false;
}
