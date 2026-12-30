// Links the row's object: CArray<C3DVector>::DeallocateUnusedMemory(). An array with room behind its last element moves to a block of the exact size: DeallocateMemory (bound here) gives the old one up, what it leaves behind is freed;
// an array without such room is left alone.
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
struct Vector { float X, Y, Z; }; struct Array { Vector *first, *last, *end; };
static int g_calls = 0; static bool g_leave = false; static Array* g_self = 0;
extern "C" void __fastcall Deallocate(Array* self, int) { ++g_calls; CHECK(self == g_self); if (g_leave) return; free(self->first); self->first = self->last = self->end = 0; }
extern "C" void __fastcall Row(Array* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?DeallocateUnusedMemory@?$CArray@VC3DVector@@@@QAEXXZ")
#pragma comment(linker, "/alternatename:?DeallocateMemory@?$CArray@VC3DVector@@@@QAEXXZ=@Deallocate@8")
int main()
{
    int n, room, leave, i;
    for (n = 0; n < 7; ++n) for (room = 0; room < 4; ++room) for (leave = 0; leave < 2; ++leave) {
        NewHeap(); Array a; g_self = &a; g_leave = leave != 0; g_calls = 0; a.first = n + room ? (Vector*)malloc((n + room) * 12) : 0; a.last = a.first + n; a.end = a.last + room; Array was = a;
        for (i = 0; i < n; ++i) { a.first[i].X = i + 0.5f; a.first[i].Y = -1.0f * i; a.first[i].Z = 1000.0f + i; }
        Row(&a, 0); CHECK(g_calls == (room ? 1 : 0) && a.last - a.first == n && a.end == a.last); if (!room) CHECK(a.first == was.first); else CHECK(SizeOf(was.first) == 0 && (n ? SizeOf(a.first) == n * 12u : a.first == 0));
        for (i = 0; i < n; ++i) CHECK(a.first[i].X == i + 0.5f && a.first[i].Y == -1.0f * i && a.first[i].Z == 1000.0f + i); CHECK(g_wrong == 0 && Live() == (n ? 1 : 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a725d0_TEST PASS\n");
    return 0;
}
