// CSystemManager::InitWindow(long width, long height) -- register the application window class and create, show and update a centred fixed-size captioned window
// Leaf: ?InitWindow@CSystemManager@@AAE_NJJ@Z
// Retail 0x009A64B0, 352 bytes, `ret 8`.
// Callees (USER32/GDI32 imports): LoadCursorW 0x01440398, GetStockObject 0x0143FC78, LoadIconW 0x01440394 (resource 101,
// twice), RegisterClassExW 0x01440390, GetSystemMetrics 0x0144038C (SM_CXSCREEN, SM_CYSCREEN, SM_CXBORDER, SM_CYBORDER,
// SM_CYCAPTION), CreateWindowExW 0x01440388, ShowWindow 0x01440354, UpdateWindow 0x01440384; CWideString's character
// pointer conversion 0x0099AF00 (labelled CCharString::operator const char*); the window procedure 0x009A5B60.
// Layout: Ego_r.pdb CSystemManager + 8 in this region (as retail stores show): WinInstanceHandle +0x90, ApplicationWinHandle
// +0x94, WinShow +0x98, WinAppName +0xA0 (CWideString), WinClass +0xA4 (WNDCLASSEXW, 0x30 bytes), WindowValid +0xE8.
// Shape: the class record is filled field by field (hIconSm loaded before hIcon); screen size and doubled border width are
// locals, the doubled border height is inline in the y expression (a local for it spills an extra frame word);
// and the window is centred with signed `/ 2`; the app name is both class and window title; `this` is the create parameter.
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_WINPROCEDURE
#define FABLE_RETAIL_CSYSTEMMANAGER_INITWINDOW
#include "engine/CSystemManager.h"
typedef void* HICON;
typedef void* HCURSOR;
typedef void* HBRUSH;
typedef void* HGDIOBJ;
typedef void* HMENU;
typedef long (__stdcall* WNDPROC)(HWND, unsigned int, unsigned int, long);
struct WNDCLASSEXW {
    unsigned int          cbSize;
    unsigned int          style;
    WNDPROC               lpfnWndProc;
    int                   cbClsExtra;
    int                   cbWndExtra;
    HINSTANCE__*             hInstance;
    HICON                 hIcon;
    HCURSOR               hCursor;
    HBRUSH                hbrBackground;
    const unsigned short* lpszMenuName;
    const unsigned short* lpszClassName;
    HICON                 hIconSm;
};
extern "C" __declspec(dllimport) HCURSOR __stdcall LoadCursorW(HINSTANCE__* inst, const unsigned short* name);
extern "C" __declspec(dllimport) HGDIOBJ __stdcall GetStockObject(int object);
extern "C" __declspec(dllimport) HICON __stdcall LoadIconW(HINSTANCE__* inst, const unsigned short* name);
extern "C" __declspec(dllimport) unsigned short __stdcall RegisterClassExW(const WNDCLASSEXW* wc);
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int index);
extern "C" __declspec(dllimport) HWND __stdcall CreateWindowExW(unsigned long exStyle, const unsigned short* className,
    const unsigned short* windowName, unsigned long style, int x, int y, int width, int height, HWND parent, HMENU menu,
    HINSTANCE__* inst, void* param);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND wnd, int show);
extern "C" __declspec(dllimport) int __stdcall UpdateWindow(HWND wnd);

#define WINDOWCLASS ((WNDCLASSEXW*)WinClass)               // WinClass is 48 raw bytes in the shared header

bool CSystemManager::InitWindow(long width, long height)
{
    WINDOWCLASS->cbSize = sizeof(WNDCLASSEXW);
    WINDOWCLASS->style = 0;
    WINDOWCLASS->lpfnWndProc = WinProcedure;
    WINDOWCLASS->cbClsExtra = 0;
    WINDOWCLASS->cbWndExtra = 0;
    WINDOWCLASS->hInstance = WinInstanceHandle;
    WINDOWCLASS->hCursor = LoadCursorW(0, (const unsigned short*)0x7f00);
    WINDOWCLASS->hbrBackground = (HBRUSH)GetStockObject(4);
    WINDOWCLASS->lpszMenuName = 0;
    WINDOWCLASS->lpszClassName = WinAppName;
    WINDOWCLASS->hIconSm = LoadIconW(WinInstanceHandle, (const unsigned short*)101);
    WINDOWCLASS->hIcon = LoadIconW(WinInstanceHandle, (const unsigned short*)101);
    RegisterClassExW(WINDOWCLASS);
    int screenWidth = GetSystemMetrics(0);
    int screenHeight = GetSystemMetrics(1);
    int borderWidth = GetSystemMetrics(5) * 2;
    int y = (screenHeight - GetSystemMetrics(6) * 2 - height - GetSystemMetrics(4)) / 2;
    int x = (screenWidth - borderWidth - width) / 2;
    ApplicationWinHandle = CreateWindowExW(0, WinAppName, WinAppName, 0xca0000, x, y, width, height, 0, 0,
                                           WinInstanceHandle, this);
    ShowWindow(ApplicationWinHandle, WinShow);
    UpdateWindow(ApplicationWinHandle);
    WindowValid = true;
    return true;
}
