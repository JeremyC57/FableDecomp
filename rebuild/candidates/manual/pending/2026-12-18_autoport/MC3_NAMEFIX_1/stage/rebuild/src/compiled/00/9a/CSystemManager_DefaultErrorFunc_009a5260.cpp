// CSystemManager::DefaultErrorFunc(ESystemCode code) -- the default system error handler: report no recovery (always false)
// Leaf: ?DefaultErrorFunc@CSystemManager@@CI_NW4ESystemCode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A5260, 3 bytes: `xor al,al ; ret` (private static __fastcall, code in ecx, unused).
// Name: Ego_r.pdb + FableWin.pdb ?DefaultErrorFunc@CSystemManager@@CI_NW4ESystemCode@@@Z. CSystemManager::Initialise 0x009A6610 stores it
//   into ErrorFunc (+0x174) when the init struct gives no IsErrorFailureFunc; the landed Initialise binds a stand-in spelling
//   (NAME_FIXES.tsv). Header: engine/CSystemManager.h, opt-in FABLE_RETAIL_CSYSTEMMANAGER_DEFAULTERRORFUNC (declaration only).
// New manifest row (missing-code inventory, kit MC3_NAMEFIX_1).
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_DEFAULTERRORFUNC
#include "engine/Win32Types.h"
#include "engine/CSystemManager.h"

bool __fastcall CSystemManager::DefaultErrorFunc(ESystemCode code)
{
    return false;
}
