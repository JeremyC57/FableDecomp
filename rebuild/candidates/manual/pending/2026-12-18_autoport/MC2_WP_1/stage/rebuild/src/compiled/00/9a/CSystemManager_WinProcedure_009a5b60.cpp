// Leaf: ?WinProcedure@CSystemManager@@CGJPAUHWND__@@IIJ@Z
// CSystemManager::WinProcedure(HWND, UINT, WPARAM, LPARAM) -- the application window procedure
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A5B60, 1382 bytes with its three switch tables, `ret 10h`.
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CSYSTEMMANAGER_APPACTIVE
#define FABLE_RETAIL_CSYSTEMMANAGER_WINPROCEDURE
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_SETGAMMA
#define FABLE_RETAIL_CDISPLAYMANAGER_GETGAMMA
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CINPUTMANAGER_CLEAREVENTS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLE_NAMES
#define FABLE_RETAIL_CINKEYBUFFER_ADDCHAR
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CInputManager.h"
#include "engine/CASoundManager.h"
#include "engine/CInkeyBuffer.h"

extern "C" __declspec(dllimport) long __stdcall DefWindowProcW(HWND hWnd, unsigned int msg, unsigned int wParam, long lParam);

static CSystemManager* s_winProcSystemManager_013ca798;   // 0x013CA798 (file static: no PUB in any PDB name set, its address is never taken)
extern float GSavedGamma;
extern float gInactiveVolume_013ca60c;
extern bool gSoundSuspended_013ca610;

long __stdcall CSystemManager::WinProcedure(HWND hWnd, unsigned int msg, unsigned int wParam, long lParam)
{
    if (s_winProcSystemManager_013ca798 && s_winProcSystemManager_013ca798->IMEMessageFunc) {
        long result = 0;
        if (s_winProcSystemManager_013ca798->IMEMessageFunc(hWnd, msg, wParam, lParam, result))
            return result;
    }
    switch (msg) {
    case 0x0112: // WM_SYSCOMMAND
        switch (wParam) {
        case 0xF140: // SC_SCREENSAVE
        case 0xF170: // SC_MONITORPOWER
            s_winProcSystemManager_013ca798->ApplicationActive = false;
            s_winProcSystemManager_013ca798->EverBeenActive = true;
            return 0;
        }
        break;
    case 0x0218: // WM_POWERBROADCAST
        if (wParam == 0 || wParam == 4) { // PBT_APMQUERYSUSPEND, PBT_APMSUSPEND
            s_winProcSystemManager_013ca798->ApplicationActive = false;
            s_winProcSystemManager_013ca798->EverBeenActive = true;
            return 0;
        }
        break;
    case 0x0001: // WM_CREATE
        s_winProcSystemManager_013ca798 = *(CSystemManager**)lParam;
        break;
    case 0x0002: // WM_DESTROY
        s_winProcSystemManager_013ca798->WindowValid = false;
        s_winProcSystemManager_013ca798->WindowsQuit = true;
        return 0;
    case 0x0006: // WM_ACTIVATE
        ActivateWindow(s_winProcSystemManager_013ca798, (unsigned short)wParam != 0);
        return 0;
    case 0x0005: // WM_SIZE
        switch (wParam) {
        case 0: // SIZE_RESTORED
        case 2: // SIZE_MAXIMIZED
            if (s_winProcSystemManager_013ca798->GetDisplayManager())
                s_winProcSystemManager_013ca798->GetDisplayManager()->SetGamma(GSavedGamma, false);
            return 0;
        case 1: // SIZE_MINIMIZED
            ActivateWindow(s_winProcSystemManager_013ca798, false);
            if (s_winProcSystemManager_013ca798->GetDisplayManager()) {
                GSavedGamma = s_winProcSystemManager_013ca798->GetDisplayManager()->GetGamma();
                s_winProcSystemManager_013ca798->GetDisplayManager()->SetGamma(1.0f, false);
            }
            return 0;
        }
        break;
    case 0x0007: // WM_SETFOCUS
        s_winProcSystemManager_013ca798->SetHasInputFocus(true);
        if (s_winProcSystemManager_013ca798->GetInputManager())
            s_winProcSystemManager_013ca798->GetInputManager()->ClearEvents();
        if (s_winProcSystemManager_013ca798->GetRetailSoundManager007C() && gSoundSuspended_013ca610) {
            s_winProcSystemManager_013ca798->GetRetailSoundManager007C()->SetGainFader(0x8000, gInactiveVolume_013ca60c, 0);
            s_winProcSystemManager_013ca798->GetRetailSoundManager007C()->EnableMusic(true);
            s_winProcSystemManager_013ca798->ForceMusicPlay = true;
            gSoundSuspended_013ca610 = false;
        }
        return 0;
    case 0x0008: // WM_KILLFOCUS
        s_winProcSystemManager_013ca798->SetHasInputFocus(false);
        if (s_winProcSystemManager_013ca798->GetRetailSoundManager007C() && !gSoundSuspended_013ca610) {
            gInactiveVolume_013ca60c = s_winProcSystemManager_013ca798->GetRetailSoundManager007C()->GetGainFader(0x8000);
            s_winProcSystemManager_013ca798->GetRetailSoundManager007C()->SetGainFader(0x8000, 0, 0);
            if (!s_winProcSystemManager_013ca798->GetRetailSoundManager007C()->GetMusicOffset(s_winProcSystemManager_013ca798->ForceMusicPlayOffset))
                s_winProcSystemManager_013ca798->ForceMusicPlayOffset = 0;
            s_winProcSystemManager_013ca798->GetRetailSoundManager007C()->EnableMusic(false);
            gSoundSuspended_013ca610 = true;
        }
        if (s_winProcSystemManager_013ca798->GetInputManager())
            s_winProcSystemManager_013ca798->GetInputManager()->ClearEvents();
        return 0;
    case 0x000F: // WM_PAINT
        {
            CDisplayManager* display = s_winProcSystemManager_013ca798->GetDisplayManager();
            if (display)
                display->SwapScreens();
        }
        break;
    case 0x0102: // WM_CHAR
        if (s_winProcSystemManager_013ca798->IsApplicationActive()) {
            if (lParam & 0x80000000) GInkeyBuffer.AddChar((wchar_t)wParam, false); else GInkeyBuffer.AddChar((wchar_t)wParam, true);
            return 0;
        }
        break;
    case 0x001C: // WM_ACTIVATEAPP
        s_winProcSystemManager_013ca798->SetAsActive(wParam != 0);
        return 0;
    case 0x0104: // WM_SYSKEYDOWN
    case 0x0105: // WM_SYSKEYUP
        if (wParam == 0x12 || wParam == 0x79) // VK_MENU, VK_F10
            return 0;
        break;
    case 0x0201: // WM_LBUTTONDOWN
        s_winProcSystemManager_013ca798->MouseButton0Pressed = true;
        return 0;
    case 0x0202: // WM_LBUTTONUP
        s_winProcSystemManager_013ca798->MouseButton0Pressed = false;
        return 0;
    case 0x0207: // WM_MBUTTONDOWN
        s_winProcSystemManager_013ca798->MouseButton1Pressed = true;
        return 0;
    case 0x0208: // WM_MBUTTONUP
        s_winProcSystemManager_013ca798->MouseButton1Pressed = false;
        return 0;
    case 0x0204: // WM_RBUTTONDOWN
        s_winProcSystemManager_013ca798->MouseButton2Pressed = true;
        return 0;
    case 0x0205: // WM_RBUTTONUP
        s_winProcSystemManager_013ca798->MouseButton2Pressed = false;
        return 0;
    case 0x020C: // WM_XBUTTONUP
        if ((unsigned short)(wParam >> 16) == 1)
            { s_winProcSystemManager_013ca798->MouseButton3Pressed = false; return 1; }
        if ((unsigned short)(wParam >> 16) == 2)
            s_winProcSystemManager_013ca798->MouseButton4Pressed = false;
        return 1;
    case 0x020B: // WM_XBUTTONDOWN
        if ((unsigned short)(wParam >> 16) == 1)
            { s_winProcSystemManager_013ca798->MouseButton3Pressed = true; return 1; }
        if ((unsigned short)(wParam >> 16) == 2)
            s_winProcSystemManager_013ca798->MouseButton4Pressed = true;
        return 1;
    case 0x020A: // WM_MOUSEWHEEL
        s_winProcSystemManager_013ca798->MouseZMove += (short)(wParam >> 16);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}
