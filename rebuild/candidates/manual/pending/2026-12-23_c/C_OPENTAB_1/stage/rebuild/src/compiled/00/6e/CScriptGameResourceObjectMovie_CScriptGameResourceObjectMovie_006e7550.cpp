// CScriptGameResourceObjectMovie::~CScriptGameResourceObjectMovie() -- ends the movie sequence and takes the cut-scene mode off the player
// Leaf: ??1CScriptGameResourceObjectMovie@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7550, thiscall; its one caller is the deleting destructor 0x006E7C90, call at 0x006E7C93.
// Class table stored: 0x01260F00 (RTTI: CScriptGameResourceObjectMovie : CScriptGameResourceObjectMovieBase : CScriptGameResourceObjectBase : CBaseObject).
// Callees: CGameScriptInterface::InternalEndMovieSequence 0x0089B210, CPlayerManager::GetPlayer 0x004498C0, CPlayer::RemoveMode 0x00634190, the delete
// function of the counted pointer PImp, operator delete 0x00BFE9BC, CBaseObject::~CBaseObject 0x0099A430 (tail jump).
// Shape: the named reference `player` puts the argument of RemoveMode after the call of GetPlayer, as in Fable.exe.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_ENDMOVIE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#include "engine/CScriptGameResourceObjectMovie.h"
#include "engine/CGameScriptInterface.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"

CScriptGameResourceObjectMovie::~CScriptGameResourceObjectMovie()
{
    ScriptInterface.InternalEndMovieSequence();
    if (SetConversationInputProcess) {
        CPlayer& player = ScriptInterface.PlayerManager->GetPlayer(ScriptInterface.GetCurrentPlayer());
        player.RemoveMode(PLAYER_MODE_CUT_SCENE);
    }
}
