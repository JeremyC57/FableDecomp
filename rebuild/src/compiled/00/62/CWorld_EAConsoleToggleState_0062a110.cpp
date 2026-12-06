// CWorld::EAConsoleToggleState(const CGameEvent* event) -- game-event action: toggle the main player's console mode (leave it while the
//   console is active, else enter it)
// Leaf: ?EAConsoleToggleState@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062A110, 103 bytes, thiscall `ret 4` (the event unused): CMainGameComponent::PMainGameComponent
//   0x013B86A0 ->PPlayerManager (+0x1C) ->GetMainPlayer 0x00449970 (kept in esi); CTBaseSingleton<CConsole>::Get inline (PClass 0x013CAA40,
//   new 0x9C + CConsole::CConsole 0x009ECD80 + Reset 0x00413520 when null); the Active byte (+0x78): set -> RemoveMode(0x2C) 0x00634190,
//   clear -> AddMode(0x2C, false) 0x006345C0, each its own `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EAConsoleToggleState@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch
//   initialiser 0x0121B9B0 binds it (reloc_bindings.tsv). 0x2C = PLAYER_MODE_CONSOLE.
// Model: engine/CMainGameComponent.h (Get; _PLAYERMANAGER + _GETPLAYERMANAGER: FableWin.pdb GetPlayerManager, inline), engine/CPlayerManager.h
//   GetMainPlayer, engine/CPlayer.h AddMode / RemoveMode, engine/CConsole.h with the new opt-in FABLE_RETAIL_CCONSOLE_ACTIVE (FableWin.pdb
//   IsActive, one PDB: inline), engine/CWorld.h (_EVENTDISPATCH declares the action).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLE_ACTIVE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#include "fable_string.h"
#include "engine/EPlayerMode.h"
#include "engine/CConsole.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CGameEvent.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

void CWorld::EAConsoleToggleState(const CGameEvent* event)
{
    CPlayer& player = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer();
    if (CConsole::Get().IsActive())
        player.RemoveMode(PLAYER_MODE_CONSOLE);
    else
        player.AddMode(PLAYER_MODE_CONSOLE, false);
}