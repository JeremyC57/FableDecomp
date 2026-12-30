// Links the row's object: std::vector<C3DGroup2>::_M_clear(). The array at +0x4 of every group (0x10 bytes) is freed where there is one, then the vector's own block; the vector's words stay as they are.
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
struct Group { unsigned long First; void* List; unsigned long Rest[2]; };
struct Vector { Group *first, *last, *end; };
extern "C" void __fastcall Row(Vector* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?_M_clear@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@IAEXXZ")
int main()
{
    int n, bits, i;
    for (n = 0; n <= 4; ++n) for (bits = 0; bits < (1 << n); ++bits) {
        NewHeap(); Vector v; v.first = (Group*)malloc((n + 1) * sizeof(Group)); v.last = v.first + n; v.end = v.last + 1; Vector was = v; void* keep = malloc(4);
        for (i = 0; i < n; ++i) { v.first[i].First = 0x1000 + i; v.first[i].List = bits >> i & 1 ? malloc(8) : 0; v.first[i].Rest[0] = v.first[i].Rest[1] = 0x2000; }
        v.first[n].List = keep; Row(&v, 0); CHECK(g_wrong == 0 && Live() == 1 && SizeOf(keep) == 4 && std::memcmp(&v, &was, sizeof(v)) == 0);
    }
    NewHeap(); { Vector v = { 0, 0, 0 }; Row(&v, 0); CHECK(g_wrong == 0); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ae7fa0_TEST PASS\n");
    return 0;
}
