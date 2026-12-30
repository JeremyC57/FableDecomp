// Links the row's object: CParticleProgram::Clear(). Every array becomes empty but keeps its block (the names of the exported particles and the lists of the groups are given up), the constraints' stream is cleared, the flag, the size, the count and
// the positions are zero, and the memory behind a handle other than -1 goes back to the pool once. CCharString's destructor, the stream's Clear and FreeResource are bound here.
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
struct Array { char *first, *last, *end; };
static unsigned char g_mem[0x150], g_want[0x150]; static int g_strings = 0, g_clears = 0, g_frees = 0; static long g_handle = 0; static char g_pool;
extern "C" void __fastcall StringGone(unsigned long* self, int) { --g_strings; CHECK((*self & 0xFFFF0000) == 0x77000000); }
extern "C" void __fastcall ClearStream(void* self, int) { ++g_clears; CHECK(self == g_mem + 8 + 0x114); }
extern "C" void __fastcall FreeResource(void* pool, int, long handle) { ++g_frees; CHECK(pool == &g_pool && handle == g_handle); }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?Clear@CParticleProgram@@QAEXXZ")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?Clear@CMemoryDataOutputStream@@QAEXXZ=@ClearStream@8")
#pragma comment(linker, "/alternatename:?FreeResource@CMovableResourceMemoryPool@@QAEXJ@Z=@FreeResource@12")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Never")
#pragma comment(linker, "/alternatename:??4?$vector@VC3DVertexBlend2@@V?$allocator@VC3DVertexBlend2@@@std@@@std@@QAEAAV01@ABV01@@Z=_Never")
int main()
{
    static const int at[8] = { 0x88, 0x98, 0xA4, 0xB0, 0xDC, 0xE8, 0xFC, 0x108 }, size[8] = { 8, 6, 8, 4, 2, 2, 16, 16 }; int n, h, i, k, blocks;      // 0x88 names, 0xFC and 0x108 groups
    for (n = 0; n < 5; ++n) for (h = 0; h < 3; ++h) {
        NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); unsigned char *self = g_mem + 8, *e = g_want + 8; g_handle = h == 0 ? -1 : h == 1 ? 0 : 0x4000; g_strings = g_clears = g_frees = blocks = 0;
        for (i = 0; i < 8; ++i) { Array* a = (Array*)(self + at[i]); int m = n ? n + i % 2 : 0; a->first = n ? (char*)malloc((m + 1) * size[i]) : 0; a->last = a->first + m * size[i]; a->end = a->first + (n ? m + 1 : 0) * size[i]; blocks += n != 0;
            for (k = 0; k < m; ++k) { char* x = a->first + k * size[i]; if (i == 0) { *(unsigned long*)x = 0x77000000 + k; ++g_strings; } if (i >= 6) *(void**)(x + 4) = k == 1 ? 0 : malloc(6); } }
        *(long*)(self + 0x138) = g_handle; *(void**)(self + 0x13C) = &g_pool; std::memcpy(g_want, g_mem, sizeof(g_mem)); for (i = 0; i < 8; ++i) ((Array*)(e + at[i]))->last = ((Array*)(e + at[i]))->first;
        e[0xF4] = 0; std::memset(e + 0xF8, 0, 4); std::memset(e + 0xBC, 0, 8); *(long*)(e + 0x138) = -1; Row(self, 0);
        CHECK(std::memcmp(g_mem, g_want, sizeof(g_mem)) == 0); CHECK(g_strings == 0 && g_clears == 1 && g_frees == (h != 0) && g_wrong == 0 && Live() == blocks);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ae3360_TEST PASS\n");
    return 0;
}
