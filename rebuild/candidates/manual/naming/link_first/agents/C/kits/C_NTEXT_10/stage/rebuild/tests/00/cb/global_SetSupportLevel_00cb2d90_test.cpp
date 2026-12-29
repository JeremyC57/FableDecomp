// Behaviour test for 0x00CB2D90 SetSupportLevel(dwImeLevel) of ImeUi.cpp; the keyboard layout is a static of the unit and stays 0 here, so the Korean branch is not reached, linked with the row object.
#include <cstdio>
unsigned long g_dwIMELevel; static int g_order = 0, g_finalize = 0, g_colour = 0; static bool g_send = true; static unsigned long g_level = 0;
void __fastcall ImeUi_FinalizeString(bool bSend) { g_finalize = ++g_order; g_send = bSend; g_level = g_dwIMELevel; }   // stubs
void __fastcall SetCompStringColor() { g_colour = ++g_order; }
void __fastcall ImeUi_SetSupportLevel_caller(unsigned long dwImeLevel);

int main()
{
    g_dwIMELevel = 9; ImeUi_SetSupportLevel_caller(1); ImeUi_SetSupportLevel_caller(4); ImeUi_SetSupportLevel_caller(0);
    bool ok = g_dwIMELevel == 9 && g_order == 0;
    ImeUi_SetSupportLevel_caller(2);
    ok &= g_dwIMELevel == 2 && g_level == 2 && g_finalize == 1 && g_colour == 2 && !g_send;
    ImeUi_SetSupportLevel_caller(3);
    ok &= g_dwIMELevel == 3 && g_level == 3 && g_finalize == 3 && g_colour == 4;
    std::printf(ok ? "00cb2d90_TEST PASS\n" : "00cb2d90_TEST FAIL\n");
    return ok ? 0 : 1;
}
