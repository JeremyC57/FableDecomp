// Links the row's object: CDisplayManager::CDisplayManager(systemManager). The reference, two tables, four empty surfaces, handles of -1, an empty list, gamma 1, then the six back buffer formats (as CPixelFormat makes them of the numbers) and the
// sixteen multisample types in their order; nothing else is written. The constructors of the base, of CWideString and of CBusyResourceManager and CPixelFormat::Initialise are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Array { unsigned long *first, *last, *end; }; struct Node { Node *Next, *Prev; long Value; };
enum { WORDS = 0x2C8 / 4 + 8 }; static unsigned long g_mem[WORDS], g_want[WORDS]; static unsigned long* const g_self = g_mem + 4; static int g_bases = 0, g_strings = 0, g_busy = 0, g_formats = 0; static char g_system;
extern "C" void* const OwnTable[]; extern "C" void* const SurfaceTable[];
extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; CHECK(self == g_self); g_self[0] = 7; return self; }
extern "C" void* __fastcall StringMake(void* self, int) { ++g_strings; CHECK(self == g_self + 0x258 / 4); *(unsigned long*)self = 0x51; return self; }
extern "C" void* __fastcall BusyMake(void* self, int) { ++g_busy; CHECK(self == g_self + 0x2B0 / 4); *(unsigned long*)self = 0x52; return self; }
extern "C" void __fastcall FormatMake(unsigned long* self, int, unsigned long format) { ++g_formats; *self = format * 3 + 0x1000; }
extern "C" void* __fastcall Row(void* self, int, void* system);
#pragma comment(linker, "/alternatename:@Row@12=??0CDisplayManager@@QAE@AAVCSystemManager@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CDisplayManager@@6B@")
#pragma comment(linker, "/alternatename:_SurfaceTable=??_7CSurface@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@StringMake@8")
#pragma comment(linker, "/alternatename:??0CBusyResourceManager@@QAE@XZ=@BusyMake@8")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z=@FormatMake@12")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCSurface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCDisplayManager@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CDisplayManager@@UAE@XZ=_Never")
static void L(int offset, unsigned long value) { g_want[4 + offset / 4] = value; }
int main()
{
    static const unsigned long formats[6] = { 25, 31, 21, 23, 24, 22 }; static const int tables[4] = { 0xC, 0x1C, 0x2C, 0x3C }, zeros[14] = { 8, 0x10, 0x14, 0x20, 0x24, 0x30, 0x34, 0x40, 0x44, 0x4C, 0x50, 0x54, 0x58, 0x25C }; int i, k;
    NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); std::memset(g_want, 0x5A, sizeof(g_want)); CHECK(Row(g_self, 0, &g_system) == g_self); CHECK(g_bases == 1 && g_strings == 1 && g_busy == 1 && g_formats == 6);
    L(0, (unsigned long)OwnTable); L(4, (unsigned long)&g_system); for (i = 0; i < 4; ++i) L(tables[i], (unsigned long)SurfaceTable); for (i = 0; i < 14; ++i) L(zeros[i], 0); L(0x294, 0); L(0x1A8, 0xFFFFFFFF); L(0x1AC, 0xFFFFFFFF); L(0x258, 0x51); L(0x2B0, 0x52); L(0x2C4, 0x3F800000);
    for (i = 0x264; i < 0x268; i += 4) L(i, g_self[i / 4]); for (k = 0x298; k < 0x2B0; k += 4) L(k, g_self[k / 4]);
    for (i = 0; i < WORDS; ++i) if (g_mem[i] != g_want[i]) { ++g_bad; std::printf("offset %x: %lx, wanted %lx\n", 4 * (i - 4), g_mem[i], g_want[i]); }
    Node* n = (Node*)g_self[0x264 / 4]; CHECK(SizeOf(n) == 12 && n->Next == n && n->Prev == n); Array* f = (Array*)(g_self + 0x298 / 4); Array* m = (Array*)(g_self + 0x2A4 / 4); CHECK(f->last - f->first == 6 && f->end - f->first == 8 && SizeOf(f->first) == 32); CHECK(m->last - m->first == 16 && m->end == m->last && SizeOf(m->first) == 64);
    for (i = 0; i < 6; ++i) CHECK(f->first[i] == formats[i] * 3 + 0x1000); for (i = 0; i < 16; ++i) CHECK(m->first[i] == (unsigned long)(i ? i + 1 : 0)); CHECK(Live() == 3 && g_wrong == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009c0880_TEST PASS\n");
    return 0;
}
