// Links the row's object: std::vector<QuadricOptimiserInternals::COptimisedSubMesh>::~vector. The range destructor __destroy_aux (bound here) gets first and last of the vector and a tag by address, once and before anything is
// freed; then the vector's own block is freed when there is one, and nothing else. Submeshes are 0x18 bytes; the three words of the vector and the words beside it stay as they are.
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
struct SubMesh { unsigned char Bytes[0x18]; }; struct Vector { SubMesh *first, *last, *end; };
static int g_dcalls = 0, g_dlive = 0; static SubMesh *g_dfirst = 0, *g_dlast = 0; static const void* g_dtag = 0;
extern "C" void __fastcall DestroyRange(SubMesh* first, SubMesh* last, const void* tag) { ++g_dcalls; g_dfirst = first; g_dlast = last; g_dtag = tag; g_dlive = Live(); for (; first != last; ++first) std::memset(first, 0xEE, sizeof(SubMesh)); }
extern "C" void __fastcall Row(Vector* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??1?$vector@VCOptimisedSubMesh@QuadricOptimiserInternals@@V?$allocator@VCOptimisedSubMesh@QuadricOptimiserInternals@@@std@@@std@@QAE@XZ")
#pragma comment(linker, "/alternatename:?__destroy_aux@std@@YIXPAVCOptimisedSubMesh@QuadricOptimiserInternals@@0ABU__false_type@1@@Z=@DestroyRange@12")
int main()
{
    int n, spare; struct { unsigned long before; Vector v; unsigned long after; } box; void* other; char here;
    for (n = 0; n <= 5; ++n) for (spare = 0; spare < 3; ++spare) {
        NewHeap(); other = malloc(8); box.before = 0x11111111; box.after = 0x22222222; int all = n + spare; SubMesh* block = all ? (SubMesh*)malloc(all * sizeof(SubMesh)) : 0; if (block) std::memset(block, 0x5A, all * sizeof(SubMesh));
        box.v.first = block; box.v.last = block + n; box.v.end = block + all; g_dcalls = 0; g_dfirst = g_dlast = 0; g_dtag = 0;
        Row(&box.v, 0);
        CHECK(g_dcalls == 1 && g_dfirst == block && g_dlast == block + n); CHECK((const char*)g_dtag < &here + 0x1000 && (const char*)g_dtag > &here - 0x1000);
        CHECK(g_dlive == (all ? 2 : 1) && Live() == 1 && g_wrong == 0 && SizeOf(other) == 8);
        CHECK(box.before == 0x11111111 && box.after == 0x22222222 && box.v.first == block && box.v.last == block + n && box.v.end == block + all);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ad83a0_TEST PASS\n");
    return 0;
}
