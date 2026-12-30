// Links the row's object: the function that ends CalcBoundingSphereAndFadeDistanceFromChildren's static sphere_list when the program ends. That function hands it to atexit on its first call only, and there it runs, just
// before the function of the test that looks at the result: the block of the vector is freed, once, and nothing else. (An empty list: a second run of the program with an argument would show it; the test leaves it out.)
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <process.h>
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
struct Vec { unsigned long *first, *last, *end; };
static Vec* g_list = 0; static unsigned long *g_block = 0, *g_other = 0;
static void Look()                                                                    // handed to atexit first, so it runs last
{
    CHECK(g_list != 0 && g_wrong == 0 && Live() == 1 && SizeOf(g_other) == 16 && SizeOf(g_block) == 0);
    std::printf(g_bad ? "FAIL\n" : "0122adb0_TEST PASS\n"); if (g_bad) _exit(1);
}
extern "C" void __fastcall Resize(Vec* self, int, unsigned int size) { CHECK(size == 0); g_list = self; }   // the only one that sees the list
extern "C" void __fastcall Build(void*, int, const void*, long) { CHECK(!"no spheres"); }
extern "C" void __fastcall Calc(void* self, int);
#pragma comment(linker, "/alternatename:@Calc@8=?CalcBoundingSphereAndFadeDistanceFromChildren@CQuadTreeElement@CLocalDetailCacheMap@@QAEXXZ")
#pragma comment(linker, "/alternatename:?resize@?$vector@VC3DBoundingSphere@@V?$allocator@VC3DBoundingSphere@@@std@@@std@@QAEXI@Z=@Resize@12")
#pragma comment(linker, "/alternatename:?BuildFromSubSpheres@C3DBoundingSphere@@QAEXPBV1@J@Z=@Build@16")
int main()
{
    static unsigned long element[0x40]; std::atexit(Look); Calc(element, 0); Calc(element, 0); if (g_list == 0) return 0;
    NewHeap(); g_block = (unsigned long*)malloc(64); g_other = (unsigned long*)malloc(16); g_list->first = g_block; g_list->last = g_block + 4; g_list->end = g_block + 16;
    return 0;
}
