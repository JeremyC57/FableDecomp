// CScriptGameResourceObjectMovie::CScriptGameResourceObjectMovie(CGameScriptInterface&, bool) -- keeps the interface; on request the player goes from targeting to the cut-scene mode
// Leaf: ??0CScriptGameResourceObjectMovie@@QAE@AAVCGameScriptInterface@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7630, 95 bytes, thiscall, `ret 8`; stores the class table 0x01260F00. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseObject::CBaseObject 0x0099A380, CPlayerManager::GetPlayer 0x004498C0, CPlayer::InitialiseIfUninitialised 0x00488A80,
// CPlayer::RemoveMode 0x00634190, CPlayer::AddMode 0x006345C0.
// Shape: the test and the search of the player use the arguments, not the stored members, as in Fable.exe.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_PLAYER_INITIALISEIFUNINITIALISED
#include "engine/CScriptGameResourceObjectMovie.h"
#include "engine/CGameScriptInterface.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"

CScriptGameResourceObjectMovie::CScriptGameResourceObjectMovie(CGameScriptInterface& script_interface, bool set_conversation_input_process)
    : ScriptInterface(script_interface), SetConversationInputProcess(set_conversation_input_process)
{
    if (set_conversation_input_process) {
        CPlayer& player = script_interface.PlayerManager->GetPlayer(script_interface.CurrentPlayer);
        player.InitialiseIfUninitialised();
        player.RemoveMode(PLAYER_MODE_Z_TARGET);
        player.AddMode(PLAYER_MODE_CUT_SCENE, false);
    }
}
