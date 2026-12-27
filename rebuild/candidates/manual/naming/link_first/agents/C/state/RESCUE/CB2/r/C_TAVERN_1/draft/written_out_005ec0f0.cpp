// CTCTavernGame::EnterGame() -- start playing: enter (or leave on a pending quit) the game state, hide the hero in limbo, bind the hero's game player, close the hero's menu and the player GUI, and seed the bets and money from the hero's purse and the def's minimum bet
// Leaf: ?EnterGame@CTCTavernGame@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EC0F0, 373 bytes (plain `ret`); slot 29 of the vtable 0x012560BC (Ego_r, Ego_d, FableWin: public virtual).
// Account C (2026-12-27): the local CThing, CTCTavernGame, CTCGamePlayer, CTCHeroStats, CPlayer, CMainGameComponent and CPlayerGui are gone; every class comes from
//   its shared header. The call of 0x00437FF0 at 0x005EC214 is CPlayerGui::ClearTargetingHighlight (Ego_r.pdb, FableWin.pdb); it was called OpenGameUI here, a
//   name no PDB has. The earlier local names SetVisible (slot 28) and OpenGameUI are SetAsDrawable and ClearTargetingHighlight.
// Callees: CPlayerManager::GetMainPlayer 0x00449970; CPlayer::GetPControlledCreature 0x00487DC0; the hero's virtual SetAsDrawable (slot 28, +0x70);
//          CThing::SetInLimbo(bool) 0x004C8CF0; CDefClassBase::GetSubDef<CTavernGameDef> 0x005ED4A0 (GetDef expanded);
//          CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (GetTC expanded: TCI_GAME_PLAYER 0xD0, TCI_QUICK_ACCESS_MENU 0xF6);
//          CTCGamePlayer::SetGame 0x005EDC00; CTCQuickAccessMenu::Deactivate 0x00625920; CPlayerGui::Close(bool) 0x00438400 and
//          ClearTargetingHighlight 0x00437FF0; CTCTavernGame::GetHeroStats 0x005EB4B0; the def's slot 1; the virtual LeaveGame (slot 30).
// Globals: CTCAIScratchpad::QuitTavernGame 0x013BAE1C, CMainGameComponent::PMainGameComponent 0x013B86A0, CPlayerGui's PClass 0x013B8790.
// Shape: the two GetTC calls sit in their own `{}` blocks with the stats pointer (one shared frame word); the GetSubDef body is visible and kept out of line.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_GETMONEY
#define FABLE_RETAIL_CTCQUICKACCESSMENU_DEACTIVATE
#define FABLE_RETAIL_CDRAWBETTINGHUD_PASS30
#define FABLE_RETAIL_CTCGAMEPLAYER_SETGAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_SETFORCEALLOWSUBTITLE
#define FABLE_RETAIL_CPLAYERGUI_CLOSE
#define FABLE_RETAIL_CPLAYERGUI_LF5_FORWARDS
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#include "stlport/fable_containers.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCGamePlayer.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/CTCHeroStats.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CThingPlayerCreature.h"
#include "fable_game.h"

void CTCTavernGame::EnterGame()
{
    IsBeingPlayed = true;
    // Retail expands SetState(ETGS_GREETING) 0x005E9B20 here (the same source file). Its body is written out with the constant state: a visible
    // SetState would put a second copy beside its strong home, which the link refuses.
    if (CTCAIScratchpad::QuitTavernGame) {
        CTCAIScratchpad::QuitTavernGame = false;
        LeaveGame();
    } else {
        PreviousTavernGameState = TavernGameState;
        TavernGameState = ETGS_GREETING;
    }
    GamePlayed = false;
    GameFinished = false;
    GameWon = false;
    CThing* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    hero->SetAsDrawable(false);
    hero->SetInLimbo(true);
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    {
        CTCGamePlayer* gamePlayer;
        hero->GetTC(&gamePlayer);
        gamePlayer->SetGame(this);
    }
    {
        CTCQuickAccessMenu* menu;
        hero->GetTC(&menu);
        menu->Deactivate();
    }
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().Close(false);
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().SetForceAllowSubtitleToRender(true);
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().ClearTargetingHighlight();
    TotalWinnings = 0;
    {
        CTCHeroStats* stats;
        GetHeroStats(&stats);
        if (BaseBet > stats->GetMoney())
            BaseBet = stats->GetMoney();
        LastBet = def->MinBet;
        CurrentMoney = stats->GetMoney();
        NumConsecutiveRoundsWon = 0;
    }
}