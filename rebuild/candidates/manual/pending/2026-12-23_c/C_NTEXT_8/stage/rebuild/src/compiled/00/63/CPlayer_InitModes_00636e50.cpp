// CPlayer::InitModes() -- for a local player: the main player's main input process joins the player's interface, then the player enters the default mode (AddMode(PLAYER_MODE_NULL, true))
// Leaf: ?InitModes@CPlayer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00636E50, length 60 bytes.
// Name: Ego_r.pdb / FableWin.pdb ?InitModes@CPlayer@@AAEXXZ (private).
// Callees: CPlayer::IsMainPlayer() const @ 0x00487520 (out of line in this module), the main
// process's virtual AddToInterface(CGamePlayerInterface*) (slot 1), CPlayer::AddMode(EPlayerMode,
// bool) @ 0x006345C0.
// Shape: engine/CPlayer.h members (PlayerInterface +0x0C, InputProcessMain +0x100, Local
// +0x208). Two `if (Local)` tests: the second re-reads the byte after the virtual call (a nested
// `if (IsMainPlayer())` inside the first, the AddMode guarded again exactly like the landed
// CPlayer::ResetModes 0x00634870).
#define FABLE_RETAIL_PLAYER_ISMAINPLAYER_OUTOFLINE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_CPLAYER_INITMODES_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;                     // CInputProcessManager::PreparePrimitivesForEngine's parameter
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessMain.h"

void CPlayer::InitModes()
{
    if (Local) {
        if (IsMainPlayer())
            InputProcessMain->AddToInterface(*PlayerInterface);
        if (Local)
            AddMode(PLAYER_MODE_NULL, true);
    }
}
