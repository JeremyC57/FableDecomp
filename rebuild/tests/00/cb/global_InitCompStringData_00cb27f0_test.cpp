// Behaviour test for 0x00CB27F0 InitCompStringData of ImeUi.cpp, reached through a caller: both cursors and both buffers to zero, linked with the row object.
#include <cstdio>
#include <cstring>
unsigned short g_szCompositionString[256]; unsigned char g_szCompAttrString[256]; unsigned long g_IMECursorBytes; unsigned long g_IMECursorChars;
void __fastcall ImeUi_InitCompStringData_caller();

int main()
{
    int i; memset(g_szCompositionString, 0x55, 512); memset(g_szCompAttrString, 0x55, 256); g_IMECursorBytes = 4; g_IMECursorChars = 2;
    ImeUi_InitCompStringData_caller();
    bool ok = g_IMECursorBytes == 0 && g_IMECursorChars == 0;
    for (i = 0; i < 256; ++i) ok &= g_szCompositionString[i] == 0 && g_szCompAttrString[i] == 0;
    std::printf(ok ? "00cb27f0_TEST PASS\n" : "00cb27f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
