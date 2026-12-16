// CConsole::ProcessBindKeyInput(const CInputEvent&) -- retail's console key-binding input hook is a stub: it returns false (`xor al,al / ret 4`).
// Leaf: ?ProcessBindKeyInput@CConsole@@QAE_NABVCInputEvent@@@Z
// Name: Ego_r.pdb + FableWin.pdb ?ProcessBindKeyInput@CConsole@@QAE_NABVCInputEvent@@@Z (lib_console2.obj; FableWin proc 70, after
//   CConsole::ProcessInput proc 67 = 0x009EA530, the same stub). Both PDBs' CInputProcessMain::ProcessInput call ProcessBindKeyInput right
//   after CTBaseSingleton<CConsole>::Get; retail 0x00687FD0 does that at 0x00688106 -> 0x009EA540, its only caller (N1_FWD1). Was the
//   stand-in `bool __fastcall fn_operator(void*, int, int)` (ReturnFalse_ret4_009ea540).
#define FABLE_RETAIL_CCONSOLE_PROCESSBINDKEYINPUT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CConsole.h"

bool CConsole::ProcessBindKeyInput(const CInputEvent&)
{
    return false;
}
