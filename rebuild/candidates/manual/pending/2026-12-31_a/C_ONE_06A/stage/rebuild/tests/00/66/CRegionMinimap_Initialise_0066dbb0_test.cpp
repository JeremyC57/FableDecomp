// Behaviour test for 0x0066DBB0 CRegionMinimap::Initialise: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?resize@?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAEXIABVCRGBColour@@@Z=@resize@16")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=@gui_def@0")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=@clear_texture@4")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@clear_surface@4")
#pragma comment(linker, "/alternatename:@row@4=?Initialise@CRegionMinimap@@QAEXXZ")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static unsigned char g_def[0x9C0]; static long g_map[0x20]; static long g_colours[8]; static int g_step, g_bad; static unsigned g_n;
extern "C" void __fastcall clear_surface(void* t) { if (g_step++ != 0 || t != g_map + 9) ++g_bad; }
extern "C" void __fastcall clear_texture(void* t) { if (g_step++ != 1 || t != g_map + 13) ++g_bad; }
extern "C" void* __fastcall gui_def() { if (g_step++ != 2) ++g_bad; return g_def; }
extern "C" void __fastcall resize(long** t, void*, unsigned n, const void* x) { if (g_step++ != 3 || t != (long**)(g_map + 22) || n != g_n || !x) ++g_bad; t[0] = g_colours; t[1] = g_colours + n; }
extern "C" void __fastcall row(void* t);

int main()
{
    for (g_n = 0; g_n <= 7; ++g_n) {
        ++g_case;
        long source[8]; for (int i = 0; i < 8; ++i) { source[i] = 0x10203040 + i; g_colours[i] = -9; } for (int k = 0; k < 0x20; ++k) g_map[k] = 7000 + k;
        memset(g_def, 0x44, sizeof g_def); *(unsigned long*)(g_def + 0x99C) = g_n; *(long**)(g_def + 0x9AC) = source; g_step = g_bad = 0;
        row(g_map); CHECK(g_bad == 0 && g_step == 4);
        for (int m = 0; m < 0x20; ++m) {
            if (m >= 1 && m <= 4) { CHECK(g_map[m] == -1); }
            else if (m >= 15 && m <= 17) { CHECK(*(float*)&g_map[m] == 1.0f); }
            else if (m == 21) { CHECK(g_map[m] == (long)g_n); }
            else if (m == 22) { CHECK(g_map[m] == (long)g_colours); }
            else if (m == 23) { CHECK(g_map[m] == (long)(g_colours + g_n)); }
            else CHECK(g_map[m] == 7000 + m);
        }
        for (int c = 0; c < 8; ++c) CHECK(g_colours[c] == (c < (int)g_n ? source[c] : -9));
    }
    puts("0066dbb0_TEST PASS");
    return 0;
}
