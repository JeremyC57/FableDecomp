// Behaviour test for 0x008F5FA0: CHeightMap::AreaChanged(area) -- keeps the area in a list of up to 30 and marks each of its cells
// Every cell of a small map for all areas in it, empty areas, and nearly full and full lists.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* map, void* edx, const long* area);
#pragma comment(linker, "/alternatename:@Function@12=?AreaChanged@CHeightMap@@AAEXABVC2DBoxI@@@Z")
enum { WIDTH = 5, HEIGHT = 4 };                                           // cells stand in rows of WIDTH + 1, the row of HEIGHT first
static char g_map[0x240], g_want[sizeof g_map]; static unsigned char g_cells[(WIDTH + 1) * (HEIGHT + 1)][12], g_marked[sizeof g_cells / 12][12];
int main()
{
    long area[4]; long& x0 = area[0]; long& y0 = area[1]; long& x1 = area[2]; long& y1 = area[3];
    for (long count = 0; count < 32; count += count ? (count < 28 ? 27 : 1) : 1) for (x0 = 0; x0 < WIDTH; ++x0) for (y0 = 0; y0 < HEIGHT; ++y0) for (x1 = 0; x1 <= WIDTH + 1; ++x1) for (y1 = 0; y1 <= HEIGHT + 1; ++y1) {
        memset(g_map, 0x5A, sizeof g_map); At<void*>(g_map, 0x10) = g_cells; At<long>(g_map, 0x1FC) = count; At<long>(g_map, 0x204) = WIDTH; At<long>(g_map, 0x208) = HEIGHT; memcpy(g_want, g_map, sizeof g_want); memset(g_cells, 0xA2, sizeof g_cells); memset(g_marked, 0xA2, sizeof g_marked);
        if (x0 < x1 && y0 < y1 && count < 30) { memcpy(g_want + 0x1C + 16 * count, area, 16); At<long>(g_want, 0x1FC) = count + 1; for (long y = y0; y < y1; ++y) for (long x = x0; x < x1; ++x) g_marked[(HEIGHT - y) * (WIDTH + 1) + x][9] = 0xA3; }
        Function(g_map, 0, area); CHECK(!memcmp(g_want, g_map, sizeof g_want)); CHECK(!memcmp(g_marked, g_cells, sizeof g_cells));
    }
    printf(g_fails ? "008f5fa0_TEST FAIL\n" : "008f5fa0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
