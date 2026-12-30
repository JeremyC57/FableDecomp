// Leaf: ?IsAllowedToSetText@CSubtitleRenderer@@QBE_N_N@Z
// CSubtitleRenderer::IsAllowedToSetText(bool force) -- subtitles may be set only while the game is running, not over a blocking front-end state (unless forced), not while the world loads a region, with no hero-information screen up, and while the living hero has neither of two components (0xFC, 0xC6) in their active state
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_HASRENDERED
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
#define FABLE_RETAIL_CWORLD_SCREENFADE_CALLEES
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_ISALLOWEDTOSETTEXT
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_ISOPEN
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_ISOPEN
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CWorld.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTCInGameMenu.h"
#include "engine/CTCQuestCompletionUI.h"

bool CSubtitleRenderer::IsAllowedToSetText(bool force) const
{
    const CMainGameComponent* game = CMainGameComponent::Get();
    if (game->HasRendered() && (!game->PeekDisplayEngine().IsScreenFadeOut() || force)) {
        const CWorld& world = game->PeekWorld();
        if (!world.IsPerformingRegionLoad() && !CPlayerGui::Get().GetPHeroInfoScreensManager()->IsOpen()) {
            const CThingPlayerCreature* hero = world.PeekMyPlayer()->PeekPControlledCreature();
            if (IS_THING_ALIVE(hero)) {
                const CTCQuestCompletionUI* quest_ui;
                const CTCInGameMenu* menu;
                if (!(hero->PeekTC(TCI_QUEST_COMPLETION_UI, &quest_ui) && quest_ui && quest_ui->IsOpen()) &&
                    !(hero->PeekTC(TCI_IN_GAME_MENU, &menu) && menu && menu->IsOpen()))
                    return true;
            }
        }
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)     // the template copies of this unit are speed code in Fable.exe; VC7.1 gives them the mode at the end of the file
#endif
