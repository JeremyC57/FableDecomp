// Leaf: ?FinishFishing@CTCFishing@@IAEX_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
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
#include "engine/C3DVector.h"
#include "engine/CMessageEventManager.h"
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroOnlineScoreboard.h"

void CTCFishing::FinishFishing(bool caught)
{
    CThing* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (!hero || hero->IsDead())
        return;
    CTCSoundPlayer* sound;
    if (ReelingInSoundID && hero->GetTC(&sound)) {
        sound->StopAttachedSound(ReelingInSoundID);
        ReelingInSoundID = 0;
    }
    if (FishEscapingSoundID && hero->GetTC(&sound)) {
        sound->StopAttachedSound(FishEscapingSoundID);
        FishEscapingSoundID = 0;
    }
    CPlayerGui::Get().GetQuestInfo().DisplayMiniGameInfo(false, MINIGAME_FISHING, 0);
    CPlayerGui::Get().GetSubtitleRenderer().SetButton2OverrideText("");
    CPlayerGui::Get().GetSubtitleRenderer().SetCutsceneAsSkippable(false);
    CThing* fish = 0;
    if (caught) {
        fish = PFish.Get();
        CTCHeroOnlineScoreboard* scoreboard;
        hero->GetTC(&scoreboard);
        CTCFish* fishTC = 0;
        PFish.Get()->GetTC(&fishTC);
        scoreboard->UpdateScoreForActivity(CTCHeroOnlineScoreboard::OSA_BIGGEST_FISH, fishTC->GetWeight(), false);
    }
    C3DVector zero(0.0f, 0.0f, 0.0f);
    CWorld* world = &GetWorld();
    world->GetMessageEventManager().AddMessage(MESSAGE_EVENT_FISHING_GAME_FINISHED, CMainGameComponent::GetConstantFPS(), zero, 0, 0, 0.0f, 0.0f, (long)fish);
    if (Stage != STAGE_NONE) {
        Stage = STAGE_NONE;
        StageInitialised = false;
    }
    hero->GetPlayer().RemoveMode(PLAYER_MODE_FISHING);
    CPlayerGui::Get().GetSubtitleRenderer().SetButton1OverrideText("");
}
