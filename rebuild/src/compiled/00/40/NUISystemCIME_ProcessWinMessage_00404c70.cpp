// NUISystem::CIME::ProcessWinMessage(HWND window, unsigned int message, unsigned int wParam, long lParam, long& result) -- the window-message
//   hook GFMain installs (sys_init.IMEMessageFunc): once the IME is initialised, DXUT's ImeUi_ProcessMessage sees every message first and,
//   when it traps one, its result is returned; WM_ACTIVATEAPP toggles the floating language bar (restored when the game is deactivated)
// Leaf: ?ProcessWinMessage@CIME@NUISystem@@SI_NPAUHWND__@@IIJAAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00404C70, 107 bytes, static __fastcall (window in ecx, message in edx), `ret 0Ch`.
// Flags: (none)
// Name: Ego_r.pdb + FableWin.pdb ?ProcessWinMessage@CIME@NUISystem@@SI_NPAUHWND__@@IIJAAJ@Z (engine/NUISystem_CIME.h); stored by GFMain 0x00402510.
// Callees: ImeUi_ProcessMessage 0x00CB48A0 (?ImeUi_ProcessMessage@@YIJPAUHWND__@@IIJPA_N@Z, Ego_r.pdb + FableWin.pdb; DXUT ImeUi.cpp),
//   ImeUi_ToggleLanguageBar 0x00CB3570 (?ImeUi_ToggleLanguageBar@@YIXH@Z, Ego_r.pdb + FableWin.pdb); both landed C++ rows.
// Globals: gIME 0x013B7CD8 (?gIME@@3VCIME@NUISystem@@A, the CIME::Get 0x00404A80 object; bound by 0x012288B0): IsInitialised +8 = 0x013B7CE0,
//   read in place (retail expands CIME::Get() here: `mov al,[013B7CE0h]`).
// Shape: the trapped flag is a frame byte cleared after the argument pushes; `test di,di ; sete cl` is LOWORD(wParam) == WA_INACTIVE (0).
#include "engine/NUISystem_CIME.h"
long __fastcall ImeUi_ProcessMessage(HWND hWnd, unsigned int uMsg, unsigned int wParam, long lParam, bool* trapped);   // 0x00CB48A0
void __fastcall ImeUi_ToggleLanguageBar(int bRestore);                                                                 // 0x00CB3570
extern NUISystem::CIME gIME;                                                                                           // 0x013B7CD8

bool __fastcall NUISystem::CIME::ProcessWinMessage(HWND window, unsigned int message, unsigned int wParam, long lParam, long& result)
{
    if (gIME.IsInitialised) {
        bool trapped = false;
        long ime_result = ImeUi_ProcessMessage(window, message, wParam, lParam, &trapped);
        if (trapped) {
            result = ime_result;
            return true;
        }
        if (message == 0x1C) {                                   // WM_ACTIVATEAPP
            ImeUi_ToggleLanguageBar((unsigned short)wParam == 0);
            result = 0;
            return true;
        }
    }
    return false;
}