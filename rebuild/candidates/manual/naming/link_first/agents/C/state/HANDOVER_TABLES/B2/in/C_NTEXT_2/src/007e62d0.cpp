// CTCOracleMinigame::Quit() -- ends the game of the oracle: the controls and the symbols go, the last text comes and the score is sent
// Leaf: ?Quit@CTCOracleMinigame@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E62D0.
// Callees: CTCBase::GetPlayerManager 0x00686D40, CPlayerManager::GetMainPlayer 0x00449970 and const 0x00449960, CPlayer::GetCurrentMode 0x00633BE0 and RemoveMode 0x00634190,
//   CWorld::GetFrame 0x0049D870, NPlayerGui::CDrawQuestInfo::DisplayMiniGameInfo 0x00654593, CSubtitleRenderer::SetButton2OverrideText 0x0048F881,
//   SetText 0x007E6230, CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the interface map 0x0040F020 (GetTC is expanded),
//   CTCHeroOnlineScoreboard::UpdateScoreForActivity 0x0055F3B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CTCORACLEMINIGAME_CLASS
#define FABLE_RETAIL_CTCORACLEMINIGAME_STAGES
#define FABLE_RETAIL_CORACLEMINIGAMEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_BUTTONOVERRIDE
#define FABLE_RETAIL_CSUBTITLERENDERER_CUTSCENE
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ORACLE_SCORE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/EPlayerMode.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCOracleMinigame.h"
#include "engine/COracleMinigameDef.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CPlayerGui.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroOnlineScoreboard.h"
#include "engine/CWorld.h"

void CTCOracleMinigame::Quit()
{
    Stage = ORACLE_STAGE_FINISH;
    CPlayer& player = GetPlayerManager().GetMainPlayer();
    if (player.GetCurrentMode() == PLAYER_MODE_ORACLE_MINIGAME)
        player.RemoveMode(PLAYER_MODE_ORACLE_MINIGAME);
    InputsPending.clear();
    const COracleMinigameDef* def = PDef;
    WaitTime = (long)(CWorld::GetFrame() + CMainGameComponent::GetConstantFPS() * def->WaitBetweenRoundsSeconds);
    CPlayerGui::Get().GetQuestInfo().DisplayMiniGameInfo(false, MINIGAME_ORACLE, 0);
    CPlayerGui::Get().GetSubtitleRenderer().SetButton2OverrideText("");
    CPlayerGui::Get().GetSubtitleRenderer().SetCutsceneAsSkippable(false);
    if (Success)
        SetText(PDef->TextWin);
    else
        SetText(PDef->TextLose);
    CTCHeroOnlineScoreboard* scoreboard;
    CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature()->GetTC(TCI_HERO_ONLINE_SCOREBOARD, &scoreboard);
    scoreboard->UpdateScoreForActivity(CTCHeroOnlineScoreboard::OSA_HIGH_SCORE_ORACLE_MINIGAME, (float)Level, false);
}
