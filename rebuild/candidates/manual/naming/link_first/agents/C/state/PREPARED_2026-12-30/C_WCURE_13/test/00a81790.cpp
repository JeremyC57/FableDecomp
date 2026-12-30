// Links the row's object: std::vector<C2DBoxF>::operator=. Every length on both sides and every room: a block that is too small is replaced by one of the exact size, else it stays; the old elements go, the source
// keeps its own; the vector itself comes back, also when it is assigned to itself.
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
struct T { unsigned long Words[4]; };
static T Make(int seed) { T e; int i; for (i = 0; i < 4; ++i) e.Words[i] = 0x1000 * (seed + 1) + i; return e; }
static bool Is(const T& e, int seed) { int i; for (i = 0; i < 4; ++i) if (e.Words[i] != 0x1000u * (seed + 1) + i) return false; return true; }
static int Owned(const T&) { return 0; }
static void End(T&) {}
struct Vec { T *first, *last, *end; };
static Vec Fill(int n, int cap) { Vec v; int i; v.first = cap ? (T*)malloc(cap * sizeof(T)) : 0; for (i = 0; i < n; ++i) v.first[i] = Make(i); v.last = v.first + n; v.end = v.first + cap; return v; }
static int Blocks(const Vec& v) { int n = v.first != 0; for (T* e = v.first; e != v.last; ++e) n += Owned(*e); return n; }
static bool Holds(const Vec& v, int n, int at, int add, int what)                     // elements 0 .. n - 1 with `add` copies of element `what` at place `at`
{
    int i; if (v.last - v.first != n + add) return false;
    for (i = 0; i < n + add; ++i) if (!Is(v.first[i], i < at ? i : i < at + add ? what : i - add)) return false; return true;
}
static Vec From(int n) { Vec v; int i; v.first = n ? (T*)malloc(n * sizeof(T)) : 0; for (i = 0; i < n; ++i) v.first[i] = Make(20 + i); v.last = v.first + n; v.end = v.last; return v; }
extern "C" Vec* __fastcall Row(Vec* self, int, const Vec* other);
#pragma comment(linker, "/alternatename:@Row@12=??4?$vector@VC2DBoxF@@V?$allocator@VC2DBoxF@@@std@@@std@@QAEAAV01@ABV01@@Z")
int main()
{
    int n, room, m, i;
    for (n = 0; n <= 5; ++n) for (room = 0; room < 4; ++room) for (m = 0; m <= 8; ++m) {
        NewHeap(); Vec v = Fill(n, n + room), was = v, o = From(m), src = o; CHECK(Row(&v, 0, &o) == &v); CHECK(v.last - v.first == m && std::memcmp(&o, &src, sizeof(o)) == 0);
        for (i = 0; i < m; ++i) CHECK(Is(v.first[i], 20 + i) && Is(o.first[i], 20 + i));
        if (m <= n + room) CHECK(v.first == was.first && v.end == was.end); else CHECK(v.end == v.last && SizeOf(v.first) == m * sizeof(T) && SizeOf(was.first) == 0 && v.first != o.first);
        CHECK(g_wrong == 0 && Live() == Blocks(v) + Blocks(o));
    }
    NewHeap(); { Vec v = Fill(3, 4), was = v; CHECK(Row(&v, 0, &v) == &v && std::memcmp(&v, &was, sizeof(v)) == 0 && Holds(v, 3, 0, 0, 0) && g_wrong == 0 && Live() == Blocks(v)); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a81790_TEST PASS\n");
    return 0;
}
