// Behaviour test for 0x0081EF30, CMap::SetEngineThemeAtIncludingExtraCells. It links the row's object, which holds its caller 0x008203A0 too.
// A theme that is not 0 is put into the palette and the cell gets the number it has there; theme 0 is written as 0 and the palette is not asked. One byte of one cell changes.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@SetTheme@24=?SetEngineThemeAtIncludingExtraCells@CMap@@IAEXJJKK@Z")
#pragma comment(linker, "/alternatename:?AddThemeDefIndexToPalette@CMap@@IAEEK@Z=@AddTheme@12")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Unexpected")
#pragma comment(linker, "/alternatename:?g_maxSize_012724c0@@3MB=_Unexpected")
#pragma comment(linker, "/alternatename:?GetThemeBlend@CScriptedMapBrush@@QBEEJJK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTheme@CScriptedMapBrush@@QBEKJJK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ConvertLocalMapAreaToWorldArea@CWorldMap@@QBE?AVC2DBoxI@@JABV2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetGameHeight@CScriptedMapBrush@@QBEMJJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetGameArea@CScriptedMapBrush@@QBEABVC2DBoxI@@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall SetTheme(void* map, int, long x, long y, unsigned long theme, unsigned long layer);

struct Cell { float Height; unsigned char Theme[3]; unsigned char Rest[5]; };
static Cell g_cells[4 * 6]; static unsigned long g_heights[0x214 / 4]; static unsigned long g_map[0x1d30 / 4]; static bool g_bad; static int g_asked; static unsigned long g_theme;
extern "C" unsigned char __fastcall AddTheme(void* map, int, unsigned long theme) { if (map != g_map) g_bad = true; ++g_asked; g_theme = theme; return 0xf3; }

static void Run(long x, long y, unsigned long theme, unsigned long layer)
{
    std::memset(g_cells, 0x5a, sizeof g_cells); g_heights[4] = (unsigned long)g_cells; g_heights[0x204 / 4] = 3; g_heights[0x208 / 4] = 5; g_map[0x1a7c / 4] = (unsigned long)g_heights; g_asked = 0;
    SetTheme(g_map, 0, x, y, theme, layer); unsigned char* byte = &g_cells[(5 - y) * 4 + x].Theme[layer];
    if (*byte != (theme ? 0xf3 : 0) || g_asked != (theme ? 1 : 0) || (theme && g_theme != theme)) { std::printf("%ld %ld theme %lu: %02x, asked %d\n", x, y, theme, *byte, g_asked); g_bad = true; }
    *byte = 0x5a; for (unsigned i = 0; i < sizeof g_cells; ++i) if (((unsigned char*)g_cells)[i] != 0x5a) { std::printf("%ld %ld: byte %u changed\n", x, y, i); g_bad = true; break; }
}

int main()
{
    Run(0, 0, 7, 0); Run(3, 5, 0x1234, 2); Run(2, 1, 0, 1); Run(1, 4, 0xffffffff, 1); Run(0, 3, 0, 0);
    if (g_bad) { std::printf("0081ef30_TEST FAIL\n"); return 1; }
    std::printf("0081ef30_TEST PASS\n"); return 0;
}
