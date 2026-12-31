// Behaviour test for 0x00472E83 CEnvironmentThemeDaySetDef::operator=(const CEnvironmentThemeDaySetDef&): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??4CParentDefClassBase@@QAEAAV0@ABV0@@Z=@base_assign@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAEAAV01@ABV01@@Z=@vector_assign@12")
#pragma comment(linker, "/alternatename:@row@12=??4CEnvironmentThemeDaySetDef@@QAEAAV0@ABV0@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static int g_step, g_bad; static unsigned char g_to[0x80], g_from[0x80], g_was[0x80];
extern "C" void* __fastcall base_assign(void* t, void*, const void* from) { if (g_step++ != 0 || t != g_to || from != g_from) ++g_bad; g_to[0x10] = 0xAA; return t; }
extern "C" void* __fastcall vector_assign(void* t, void*, const void* from) { if (g_step++ != 1 || t != g_to + 0x3c || from != g_from + 0x3c) ++g_bad; g_to[0x3d] = 0xBB; return t; }
extern "C" void* __fastcall row(void* t, void*, const void* from);

int main()
{
    for (g_case = 0; g_case < 4; ++g_case) {
        for (int i = 0; i < 0x80; ++i) { g_to[i] = g_was[i] = (unsigned char)(i + g_case); g_from[i] = (unsigned char)(0x90 + 3 * i + g_case); }
        g_step = g_bad = 0; CHECK(row(g_to, 0, g_from) == g_to && g_step == 2 && g_bad == 0);
        for (int k = 0; k < 0x80; ++k) CHECK(g_to[k] == (k == 0x10 ? 0xAA : k == 0x3d ? 0xBB : k >= 0x48 && k < 0x6c ? (unsigned char)(0x90 + 3 * k + g_case) : g_was[k]));
        for (int m = 0; m < 0x80; ++m) CHECK(g_from[m] == (unsigned char)(0x90 + 3 * m + g_case));
    }
    puts("00472e83_TEST PASS");
    return 0;
}
