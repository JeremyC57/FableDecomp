// Behaviour test for 0x0081E810: CMap::HeightAreaChanged(area) -- tells the height map, cut to the map, and keeps the area as it came in a list of up to 20
// Areas inside the map, over each of its edges and none; empty, nearly full and full lists.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* map, void* edx, const long* area);
#pragma comment(linker, "/alternatename:@Function@12=?HeightAreaChanged@CMap@@QAEXPBVC2DBoxI@@@Z")
static char g_map[0x1E00], g_want[sizeof g_map], g_heights[8]; static long g_box[4]; static int g_calls;
extern "C" void __fastcall AreaChanged(void* heights, void*, const long* area) { ++g_calls; CHECK(heights == g_heights); memcpy(g_box, area, sizeof g_box); }
#pragma comment(linker, "/alternatename:?AreaChanged@CHeightMap@@AAEXABVC2DBoxI@@@Z=@AreaChanged@12")
static long Least(long a, long b) { return a < b ? a : b; } static long Most(long a, long b) { return a > b ? a : b; }
int main()
{
    static const long areas[][4] = { { 1, 2, 3, 4 }, { -5, 7, 60, 70 }, { 6, -1, 129, 10 }, { 0, 0, 128, 257 }, { -9, -8, 500, 600 }, { 0, 0, 0, 0 }, { 200, 300, 100, 50 }, { 0, 0, 127, 255 }, { 0, 0, 0, 0 } };
    for (int k = 0; k < 9; ++k) for (long count = 0; count < 23; ++count) {
        const long* area = k == 8 ? 0 : areas[k]; long all[4] = { 0, 0, 90 + k, 190 + count }; const long* kept = area ? area : all;
        memset(g_map, 0x5A, sizeof g_map); At<void*>(g_map, 0x1A7C) = g_heights; At<long>(g_map, 0x1D00) = count; At<long>(g_map, 0x1D0C) = all[2]; At<long>(g_map, 0x1D10) = all[3]; At<long>(g_map, 0x1D14) = 128; At<long>(g_map, 0x1D18) = 256; memcpy(g_want, g_map, sizeof g_want);
        g_calls = 0; Function(g_map, 0, area); CHECK(g_calls == 1 && g_box[0] == Most(0, kept[0]) && g_box[1] == Most(0, kept[1]) && g_box[2] == Least(128, kept[2]) && g_box[3] == Least(256, kept[3]));
        if (count < 20) { memcpy(g_want + 0x1A80 + 16 * count, kept, 16); At<long>(g_want, 0x1D00) = count + 1; } CHECK(!memcmp(g_want, g_map, sizeof g_want));
    }
    printf(g_fails ? "0081e810_TEST FAIL\n" : "0081e810_TEST PASS\n");
    return g_fails ? 1 : 0;
}
