// CSystemManager::SetHasInputFocus(bool focus) -- record the focus flag, then pass it on to the input manager when there is one
// Leaf: ?SetHasInputFocus@CSystemManager@@AAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A5A30, 26 bytes: mov eax,[esp+4] ; mov [ecx+0Ah],al ; mov ecx,[ecx+58h] ; test ecx,ecx ; je R ;
//   mov [esp+4],eax ; jmp CInputManager::SetHasInputFocus (0x009F4E20) ; R: ret 4
// Respell + port (kit LF2_SYSMGR_1): Ego_r.pdb / FableWin.pdb ?SetHasInputFocus@CSystemManager@@AAEX_N@Z (private member, called out of line by
//   the landed WinProcedure 0x009A5B60). Was a free __fastcall stand-in on a local CSystemManager model with an invented focus-sink class.
//   Now on engine/CSystemManager.h (ApplicationHasInputFocus +0x0A, PInputManager +0x58, the WINPROCEDURE opt-in declares this member) and
//   engine/CInputManager.h (SETHASINPUTFOCUS opt-in: the callee 0x009F4E20).
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_WINPROCEDURE
#define FABLE_RETAIL_CINPUTMANAGER_SETHASINPUTFOCUS
#include "engine/Win32Types.h"
#include "engine/CSystemManager.h"
#include "engine/CInputManager.h"

void CSystemManager::SetHasInputFocus(bool focus)
{
    ApplicationHasInputFocus = focus;
    if (PInputManager.Get())
        PInputManager.Get()->SetHasInputFocus(focus);
}
