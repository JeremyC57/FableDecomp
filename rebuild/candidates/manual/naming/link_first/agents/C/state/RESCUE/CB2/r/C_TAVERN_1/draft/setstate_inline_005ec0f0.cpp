// CTCTavernGame::EnterGame() -- start playing: enter (or leave on a pending quit) the game state, hide the hero in limbo, bind the hero's game player, close the hero's menu and the player GUI, and seed the bets and money from the hero's purse and the def's minimum bet
// Leaf: ?EnterGame@CTCTavernGame@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EC0F0, 373 bytes (plain `ret`).
// Callees: CPlayerManager::GetMainPlayer 0x00449970; CPlayer::GetPControlledCreature 0x00487DC0; the hero's virtual slot 28 (+0x70);
//          CThing::SetInLimbo(bool) 0x004C8CF0; CDefClassBase::GetSubDef<CTavernGameDef>(CDefPointer*) 0x005ED4A0 (the
//          inline GetDef, as the landed GetTotalWinnings 0x005EA310); CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
//          0x0040F020 (interfaces 0xD0 = word 6 bit 16 and 0xF6 = word 7 bit 22); CTCGamePlayer::SetGame(CTCTavernGame*)
//          0x005EDC00; the menu component's RequestClose() 0x00625920; CPlayerGui::Close(bool) 0x00438400 and
//          CPlayerGui::ClearTargetingHighlight 0x00437FF0; CTCTavernGame::GetHeroStats 0x005EB4B0; the def's
//          slot 1; the virtual LeaveGame (slot 30) through the inline SetState.
// Globals: quit request 0x013BAE1C, CMainGameComponent::Get() 0x013B86A0, (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790.
// Layout (retail CTCTavernGame, Ego_r.pdb - 8 to CurrentMoney, - 0x1c from the state block): ParentThing +0x04,
//          IsBeingPlayed +0x20, GameWon +0x21, GameFinished +0x28, BaseBet +0x34, LastBet +0x38, TotalWinnings +0x3c,
//          CurrentMoney +0x40, NumConsecutiveRoundsWon +0xa4, TavernGameState +0xc0, PreviousTavernGameState +0xc4,
//          GamePlayed +0xd8; CThing PDef +0x70; CTavernGameDef MinBet +0x110 (PDB offset holds); CTCHeroStats Money +0x3c
//          (PDB - 8); CPlayerGui ForceAllowSubtitleToRender +0x2bd (engine/CPlayerGui.h).
// Shape: SetState(1) inlined; the two unchecked GetInterface calls sit in their own `{}` blocks with the stats pointer
//        (one shared frame word); the game player's lookup reassigns the entry (component via eax), the menu's is one
//        ternary (component straight into ecx); the def is dereferenced before its dtor, so the release has no null test;
//        the GetSubDef stand-in under `auto_inline(off)` (landed GetTotalWinnings precedent) sinks the def zero store below
//        the push and gives the plain `dec eax ; mov [ecx+4],eax` release.
// Layout (supersedes any local-model note above): engine/CTCHeroStats.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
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

// SetState 0x005E9B20 (landed): defined in this TU as in retail's, so VC7.1 expands it here with the constant state.
inline void CTCTavernGame::SetState(ETavernGameStates state)
{
    if (CTCAIScratchpad::QuitTavernGame) {
        CTCAIScratchpad::QuitTavernGame = false;
        state = ETGS_LEAVE;
    }
    if (state == ETGS_GAME)
        GamePlayed = true;
    else if (state == ETGS_LEAVE) {
        LeaveGame();
        return;
    }
    PreviousTavernGameState = TavernGameState;
    TavernGameState = state;
}

void CTCTavernGame::EnterGame()
{
    IsBeingPlayed = true;
    SetState(ETGS_GREETING);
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