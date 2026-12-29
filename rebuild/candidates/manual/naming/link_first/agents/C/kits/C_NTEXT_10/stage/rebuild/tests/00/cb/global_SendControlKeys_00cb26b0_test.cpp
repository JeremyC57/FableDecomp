// Behaviour test for 0x00CB26B0 SendControlKeys(vk, num) of ImeUi.cpp, reached through CancelCompString, linked with the row object.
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
void __fastcall ImeUi_SendControlKeys_caller(HWND hwnd, bool bUseBackSpace);
static bool Is(int i, HWND wnd, unsigned int msg, unsigned int wp) { return g_wnd[i] == wnd && g_msg[i] == msg && g_wp[i] == wp; }

int main()
{
    HWND__ a, b; g_hwndCurr = &a; g_dwIMELevel = 3; int i;
    for (i = 0; i < 4; ++i) g_szCompositionString[i] = 'x';
    g_IMECursorChars = 1; ImeUi_SendControlKeys_caller(&b, true);            // three keys down, one up, to the current window
    bool ok = g_n == 13 && g_flag && !bIsSendingKeyMessage && Is(3, &a, 0x101, 0x27) && Is(4, &b, 0x100, 8);
    for (i = 0; i < 3; ++i) ok &= Is(i, &a, 0x100, 0x27);
    g_n = 0; g_IMECursorChars = 4; ImeUi_SendControlKeys_caller(&b, true);   // no keys: nothing is sent, not even the key up
    ok &= g_n == 9 && Is(0, &b, 0x100, 8) && Is(8, &b, 0x101, 8);
    std::printf(ok ? "00cb26b0_TEST PASS\n" : "00cb26b0_TEST FAIL\n");
    return ok ? 0 : 1;
}
