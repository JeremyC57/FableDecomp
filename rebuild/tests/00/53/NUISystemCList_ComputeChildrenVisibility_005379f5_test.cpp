// Behaviour test for 0x005379F5, NUISystem::CList::ComputeChildrenVisibility: its three helpers: ConvertX and ConvertY (the 640 * 480 layout on the screen) and C2DBoxF::ContainsPoint (left and top edge inside, right and bottom edge outside). Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetUIScale@CManager@NUISystem@@QBE?AVC2DVector@@XZ=_NeverCalled")
extern "C" { bool g_relative; float g_default_width = 640.0f, g_default_height = 480.0f, g_width, g_height; }
#pragma comment(linker, "/alternatename:?IsUsingRelativeCoords@CUIScreenUnitConverter@NUISystem@@0_NA=_g_relative")
#pragma comment(linker, "/alternatename:?DefaultBackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_g_default_height")
#pragma comment(linker, "/alternatename:?BackBufferHeight@CUIScreenUnitConverter@NUISystem@@0MA=_g_height")
#pragma comment(linker, "/alternatename:?DefaultBackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_g_default_width")
#pragma comment(linker, "/alternatename:?BackBufferWidth@CUIScreenUnitConverter@NUISystem@@0MA=_g_width")
extern "C" float __fastcall X(float value); extern "C" int __fastcall Contains(const float* box, void*, const float* point);
#pragma comment(linker, "/alternatename:@X@4=?ConvertX@CUIScreenUnitConverter@NUISystem@@SIMM@Z")
#pragma comment(linker, "/alternatename:@Contains@12=?ContainsPoint@C2DBoxF@@QBE_NABVC2DVector@@@Z")
extern "C" float __fastcall Y(float value);
#pragma comment(linker, "/alternatename:@Y@4=?ConvertY@CUIScreenUnitConverter@NUISystem@@SIMM@Z")
int main()
{
    for (int turn = 0; turn < 20000; ++turn) {
        g_relative = Random(3) != 0; g_width = (float)(320 + Random(2000)); g_height = (float)(200 + Random(1400)); float v = (float)(Random(20000) - 10000) / 16.0f;
        float y = Y(v), want = g_relative ? (float)((double)v / 480.0 * g_height) : v; CHECK(y == want);
        float x = X(v), want_x = g_relative ? (float)((double)v / 640.0 * g_width) : v; CHECK(x == want_x);
        float b[4], p[2]; for (int i = 0; i < 4; ++i) b[i] = (float)Random(8); p[0] = (float)Random(8); p[1] = (float)Random(8); CHECK(((Contains(b, 0, p) & 0xFF) != 0) == (p[0] >= b[0] && p[0] < b[2] && p[1] >= b[1] && p[1] < b[3]));
    }
    printf(g_fails ? "005379f5_TEST FAIL\n" : "005379f5_TEST PASS\n");
    return g_fails ? 1 : 0;
}
