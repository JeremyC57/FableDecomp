// Links the row's object: CSurfaceCompositor::CSurfaceCompositor(CSurface&). The base first, nothing captured, the destination at +0xC, and a new render target of 0x24 bytes (two empty surfaces in it) in the counted pointer
// at +0x10. The bases and operator new are bound here; the counted pointer's Reset stands in the object.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; };
extern "C" void* const OwnTable[]; extern "C" void* const TargetTable[]; extern "C" void* const SurfaceTable[];      // in the row's object
static unsigned long g_mem[20], g_target[12]; static Count g_count[2]; static bool g_full = false; static int g_news = 0, g_bases = 0;
void* __cdecl operator new(size_t size) { ++g_news; if (g_news == 1) { CHECK(size == 0x24); return g_full ? 0 : &g_target[1]; } CHECK(size == 12 && !g_full); return g_count; }
extern "C" void* __fastcall BaseMake(void* self, int) { CHECK(self == (g_bases ? &g_target[1] : &g_mem[4])); ++g_bases; std::memset(self, 0x33, 4); return self; }
extern "C" void* __fastcall Row(void* self, int, void* surface);
#pragma comment(linker, "/alternatename:@Row@12=??0CSurfaceCompositor@@QAE@AAVCSurface@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CSurfaceCompositor@@6B@")
#pragma comment(linker, "/alternatename:_TargetTable=??_7CRenderTarget@@6B@")
#pragma comment(linker, "/alternatename:_SurfaceTable=??_7CSurface@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_nothing")
int main()
{
    int full, i, surface;
    for (full = 0; full < 2; ++full) {
        for (i = 0; i < 20; ++i) g_mem[i] = 0x5A5A5A5A; for (i = 0; i < 12; ++i) g_target[i] = 0x5A5A5A5A; g_full = full != 0; g_news = g_bases = 0; CHECK(Row(&g_mem[4], 0, &surface) == &g_mem[4] && g_bases == 2 - full && g_news == 2 - full);
        unsigned long want[20]; for (i = 0; i < 20; ++i) want[i] = 0x5A5A5A5A; unsigned long* e = want + 4; e[0] = (unsigned long)OwnTable; e[1] = 0; e[2] = 0x5A5A5A00; e[3] = (unsigned long)&surface; e[4] = full ? 0 : (unsigned long)&g_target[1]; e[5] = full ? 0 : (unsigned long)g_count; e[10] = 0;
        CHECK(std::memcmp(want, g_mem, sizeof(want)) == 0); if (full) continue;
        CHECK(g_count[0].Refs == 1 && g_count[0].Object == &g_target[1]); unsigned long* t = &g_target[1];
        CHECK(t[0] == (unsigned long)TargetTable && t[1] == (unsigned long)SurfaceTable && t[2] == 0 && t[3] == 0 && t[4] == 0x5A5A5A5A && t[5] == (unsigned long)SurfaceTable && t[6] == 0 && t[7] == 0 && t[8] == 0x5A5A5A5A && t[9] == 0x5A5A5A5A && t[-1] == 0x5A5A5A5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f38990_TEST PASS\n");
    return 0;
}
