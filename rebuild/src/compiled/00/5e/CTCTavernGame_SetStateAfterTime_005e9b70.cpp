// CTCTavernGame::SetStateAfterTime(ETavernGameStates state, float time) -- a pending quit request leaves the game instead; otherwise enters the timed wait state 14 that moves on to `state` after `time`
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E9B70, length 68 bytes (ret 8). Name and signature: Ego_r.pdb
// `?SetStateAfterTime@CTCTavernGame@@QAEXW4ETavernGameStates@1@M@Z`.
// Leaf: ?SetStateAfterTime@CTCTavernGame@@QAEXW4ETavernGameStates@1@M@Z
// NF545 (2026-11-30; item 2, R489-3): was ?SetStateAfterTime@CTCTavernGame@@QAEXJM@Z (a row-local CTCTavernGame with `typedef long
//   ETavernGameStates`); the row now takes engine/CTCTavernGame.h (FABLE_RETAIL_CTCTAVERNGAME, the preamble of the landed SetState
//   0x005E9B20), whose class defines the nested ETavernGameStates and declares SetStateAfterTime and the slot-30 LeaveGame. Body unchanged
//   but for the enum cast of the wait-state value 14.
// Callee: the virtual LeaveGame() (vtable 0x012560BC slot 30, +0x78 = 0x005EC650).
// Layout (retail offsets, see SetState 0x005E9B20: the PDB header sits 0x1c higher after its six 16/20-byte vectors):
// TavernGameState +0xc0, PreviousTavernGameState +0xc4, NextTavernGameState +0xc8, StateTimer +0xcc. Quit flag @ 0x013BAE1C.
// Shape: the float argument is copied with integer moves; the previous-state store precedes the wait-state immediate.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/CTCTavernGame.h"

// Naming (kit P2_AIS_2, 2026-12-18): 0x013BAE1C binds ?QuitTavernGame@CTCAIScratchpad@@2_NA (was the descriptive g_bTavernGameQuitRequested): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FB00 / 0x0088FB10 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

void CTCTavernGame::SetStateAfterTime(ETavernGameStates state, float time)
{
    if (CTCAIScratchpad::QuitTavernGame) {
        CTCAIScratchpad::QuitTavernGame = false;
        LeaveGame();
        return;
    }
    PreviousTavernGameState = TavernGameState;
    TavernGameState = (ETavernGameStates)14;
    NextTavernGameState = state;
    StateTimer = time;
}
