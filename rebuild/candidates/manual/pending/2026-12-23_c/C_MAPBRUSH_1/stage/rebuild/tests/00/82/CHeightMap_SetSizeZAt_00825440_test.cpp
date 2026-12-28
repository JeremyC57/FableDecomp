// Behaviour test for 0x00825440, CHeightMap::SetSizeZAt. It links the row's object.
// The height goes into the cell (x, y), the rows of the map standing from the last to the first; below 0 it becomes 0, above 2048 - 0.0001 it becomes that. Nothing else of the map changes.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@SetSize@16=?SetSizeZAt@CHeightMap@@AAEXABVC2DCoordI@@M@Z")
#pragma comment(linker, "/alternatename:?g_maxSize_012724c0@@3MB=_g_largest")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_small")

extern "C" void __fastcall SetSize(void* map, int, const long* pos, float size);

extern "C" float g_largest = 2048.0f, g_small = 1e-4f; struct Cell { float Height; unsigned char Rest[8]; };
static Cell g_cells[4 * 6]; static unsigned long g_map[0x214 / 4]; static bool g_bad;          // 3 by 5: rows of 4 cells, 6 of them

static void Run(long x, long y, float size, float expected)
{
    long pos[2] = { x, y }; std::memset(g_cells, 0x5a, sizeof g_cells); g_map[4] = (unsigned long)g_cells; g_map[0x204 / 4] = 3; g_map[0x208 / 4] = 5; SetSize(g_map, 0, pos, size);
    Cell* cell = &g_cells[(5 - y) * 4 + x]; if (cell->Height != expected) { std::printf("%ld %ld: %f, expected %f\n", x, y, cell->Height, expected); g_bad = true; }
    std::memset(&cell->Height, 0x5a, 4); for (unsigned i = 0; i < sizeof g_cells; ++i) if (((unsigned char*)g_cells)[i] != 0x5a) { std::printf("%ld %ld: byte %u changed\n", x, y, i); g_bad = true; break; }
}

int main()
{
    float largest = 2048.0f - 1e-4f;
    Run(0, 0, 12.5f, 12.5f); Run(3, 5, 1.0f, 1.0f); Run(2, 1, 0.0f, 0.0f); Run(1, 4, -0.5f, 0.0f); Run(1, 4, 5000.0f, largest); Run(0, 3, 2048.0f, largest); Run(0, 3, 2047.0f, 2047.0f);
    if (g_bad) { std::printf("00825440_TEST FAIL\n"); return 1; }
    std::printf("00825440_TEST PASS\n"); return 0;
}
