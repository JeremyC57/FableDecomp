// Behaviour test for 0x00CB2710 CancelCompString of ImeUi.cpp, reached through a caller that passes a new length of 0, linked with the row object.
#include <cstdio>
#pragma comment(lib, "kernel32.lib")
struct HWND__ { int unused; }; typedef HWND__* HWND;
static int g_n = 0; static HWND g_wnd[40]; static unsigned int g_msg[40], g_wp[40]; static bool g_flag = true;
extern bool bIsSendingKeyMessage; bool bIsSendingKeyMessage = false;
static long __stdcall Send(HWND wnd, unsigned int msg, unsigned int wp, long lp)
{
    g_flag &= bIsSendingKeyMessage && lp == 0;
    if (g_n < 40) { g_wnd[g_n] = wnd; g_msg[g_n] = msg; g_wp[g_n] = wp; }
    ++g_n; return 0;
}
extern long (__stdcall* _SendMessage)(HWND, unsigned int, unsigned int, long); long (__stdcall* _SendMessage)(HWND, unsigned int, unsigned int, long) = Send;
HWND g_hwndCurr; unsigned long g_dwIMELevel; unsigned short g_szCompositionString[256]; unsigned long g_IMECursorChars; bool g_bInsertMode;
void __fastcall ImeUi_CancelCompString_caller(HWND hwnd, bool bUseBackSpace);
static bool Is(int i, HWND wnd, unsigned int msg, unsigned int wp) { return g_wnd[i] == wnd && g_msg[i] == msg && g_wp[i] == wp; }

int main()
{
    HWND__ a, b; g_hwndCurr = &a;
    g_szCompositionString[0] = 'x'; g_szCompositionString[1] = 'y'; g_szCompositionString[2] = 'z'; g_IMECursorChars = 1;
    g_dwIMELevel = 2; ImeUi_CancelCompString_caller(&b, true);
    bool ok = g_n == 0;                                                       // level 3 only
    g_dwIMELevel = 3; ImeUi_CancelCompString_caller(&b, true);
    ok &= g_n == 10 && g_flag && !bIsSendingKeyMessage;                       // the caret to the end, then three characters back
    ok &= Is(0, &a, 0x100, 0x27) && Is(1, &a, 0x100, 0x27) && Is(2, &a, 0x101, 0x27);
    for (int i = 0; i < 3; ++i) ok &= Is(3 + 2 * i, &b, 0x100, 8) && Is(4 + 2 * i, &b, 0x102, 8);
    ok &= Is(9, &b, 0x101, 8);
    g_n = 0; g_IMECursorChars = 3; ImeUi_CancelCompString_caller(&b, false);
    ok &= g_n == 7 && Is(0, &b, 0x100, 8);
    g_n = 0; g_szCompositionString[0] = 0; g_IMECursorChars = 0; ImeUi_CancelCompString_caller(&b, true);
    ok &= g_n == 0;
    std::printf(ok ? "00cb2710_TEST PASS\n" : "00cb2710_TEST FAIL\n");
    return ok ? 0 : 1;
}
