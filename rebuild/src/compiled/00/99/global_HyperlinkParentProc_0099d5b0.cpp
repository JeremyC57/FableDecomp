// _HyperlinkParentProc(HWND window, unsigned int message, unsigned int wParam, long lParam) -- window procedure of a hyperlink control's
// parent: colours a hyperlink static's text on WM_CTLCOLORSTATIC (red while hovered, else blue) and unsubclasses itself on WM_DESTROY
// Leaf: ?_HyperlinkParentProc@@YGJPAUHWND__@@IIJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099D5B0, 176 bytes, `ret 10h` (__stdcall). Ego_r.pdb 0x00AEB1C0 / FableWin.pdb
//   ?_HyperlinkParentProc@@YGJPAUHWND__@@IIJ@Z; installed by the landed ConvertStaticToHyperlink 0x0099D7D0. Same TU as the landed
//   _HyperlinkProc 0x0099D660 (whose Win32 declarations this row repeats).
// Callees (USER32): GetPropA [0x014402EC] (cached in ebp), CallWindowProcA [0x014402E8], SetWindowLongA [0x014402E4], RemovePropA [0x014402E0];
//   (GDI32): SetTextColor [0x0143FC7C].
// Data: g_HyperlinkHovered @ 0x013BD6F8 (descriptive, the landed _HyperlinkProc's spelling); strings "Old_Proc" 0x0129A974, "Static" 0x0129A96C.
// Shape: Neal Stublen's CodeProject hyperlink parent procedure (WM_CTLCOLORSTATIC: the original procedure's brush, then the text colour),
//   with Fable's hover flag choosing RGB(224,0,0) over RGB(0,0,192).
struct HWND__ { int unused; };
typedef HWND__* HWND;
struct HDC__ { int unused; };
typedef HDC__* HDC;
typedef void* HANDLE;
typedef unsigned long COLORREF;
typedef long (__stdcall* WNDPROC)(HWND window, unsigned int message, unsigned int wParam, long lParam);

extern "C" __declspec(dllimport) HANDLE __stdcall GetPropA(HWND window, const char* name);
extern "C" __declspec(dllimport) HANDLE __stdcall RemovePropA(HWND window, const char* name);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(HWND window, int index, long value);
extern "C" __declspec(dllimport) long __stdcall CallWindowProcA(WNDPROC proc, HWND window, unsigned int message,
                                                                unsigned int wParam, long lParam);
extern "C" __declspec(dllimport) COLORREF __stdcall SetTextColor(HDC dc, COLORREF colour);

extern int g_HyperlinkHovered;                          // 0x013BD6F8 (descriptive)

#define PROP_ORIGINAL_PROC      "Old_Proc"
#define PROP_STATIC_HYPERLINK   "Static"

long __stdcall _HyperlinkParentProc(HWND window, unsigned int message, unsigned int wParam, long lParam)
{
    WNDPROC original_proc = (WNDPROC)GetPropA(window, PROP_ORIGINAL_PROC);

    switch (message) {
    case 0x0138: {                                      // WM_CTLCOLORSTATIC
        HDC dc = (HDC)wParam;
        HWND control = (HWND)lParam;
        bool is_hyperlink = (0 != GetPropA(control, PROP_STATIC_HYPERLINK));
        if (is_hyperlink) {
            long result = CallWindowProcA(original_proc, window, message, wParam, lParam);
            if (g_HyperlinkHovered)
                SetTextColor(dc, 0x000000E0);           // RGB(224, 0, 0)
            else
                SetTextColor(dc, 0x00C00000);           // RGB(0, 0, 192)
            return result;
        }
        break;
    }
    case 0x0002:                                        // WM_DESTROY
        SetWindowLongA(window, -4, (long)original_proc);    // GWL_WNDPROC
        RemovePropA(window, PROP_ORIGINAL_PROC);
        break;
    }
    return CallWindowProcA(original_proc, window, message, wParam, lParam);
}