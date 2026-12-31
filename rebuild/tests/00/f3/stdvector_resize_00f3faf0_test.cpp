// Links the row's object: std::vector<CArray<unsigned short> >::resize(n, value). A shorter length erases from n to the end, any other one calls _M_fill_insert at the end with the missing number.
// _M_fill_insert 0x00F3F960 and the assignment of the inner vector are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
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
typedef unsigned short T;
struct Vec { T *first, *last, *end; };
struct Outer { Vec *first, *last, *end; };
static Vec Make(int seed, int n) { Vec v; int i; v.first = n ? (T*)malloc(n * sizeof(T)) : 0; for (i = 0; i < n; ++i) v.first[i] = (T)(seed * 10 + i); v.last = v.end = v.first + n; return v; }
static bool Is(const Vec& v, int seed, int n) { int i; if (v.last - v.first != n) return false; for (i = 0; i < n; ++i) if (v.first[i] != (T)(seed * 10 + i)) return false; return n == 0 || SizeOf(v.first) >= n * sizeof(T); }
static int Len(int seed) { return (seed * 7 + 3) % 5; }                             // lengths of the inner arrays, 0 too
extern "C" Vec* __fastcall Assign(Vec* self, int, const Vec* other)
{
    int i, n = (int)(other->last - other->first); if (self == other) return self;
    T* p = n ? (T*)malloc(n * sizeof(T)) : 0; for (i = 0; i < n; ++i) p[i] = other->first[i]; free(self->first); self->first = p; self->last = self->end = p + n; return self;
}
static Outer Fill(int n, int cap) { Outer o; int i; o.first = cap ? (Vec*)malloc(cap * 12) : 0; for (i = 0; i < n; ++i) o.first[i] = Make(i, Len(i)); o.last = o.first + n; o.end = o.first + cap; return o; }
static int Blocks(const Outer& o) { int n = o.first != 0; for (Vec* v = o.first; v != o.last; ++v) { CHECK(v->first == 0 || SizeOf(v->first) != 0); n += v->first != 0; } return n; }
static bool Apart(const Outer& o) { for (Vec* v = o.first; v != o.last; ++v) for (Vec* w = v + 1; w != o.last; ++w) if (v->first && v->first == w->first) return false; return true; }
static bool Holds(const Outer& o, int n, int at, int add)                            // the old elements with `add` copies of element 9 at place `at`
{
    int i; if (o.last - o.first != n + add) return false;
    for (i = 0; i < n + add; ++i) { int s = i < at ? i : i < at + add ? 9 : i - add; if (!Is(o.first[i], s, Len(s))) return false; }
    return Apart(o);
}
static int g_fills = 0; static const void *g_self, *g_place, *g_value; static unsigned int g_n;
extern "C" void __fastcall FillInsert(Outer* self, int, Vec* place, unsigned int n, const Vec* value) { ++g_fills; g_self = self; g_place = place; g_n = n; g_value = value; }
extern "C" void __fastcall Row(Outer* self, int, unsigned int n, const Vec* value);
#pragma comment(linker, "/alternatename:@Row@16=?resize@?$vector@V?$CArray@G@@V?$allocator@V?$CArray@G@@@std@@@std@@QAEXIABV?$CArray@G@@@Z")
#pragma comment(linker, "/alternatename:??4?$vector@GV?$allocator@G@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@V?$CArray@G@@V?$allocator@V?$CArray@G@@@std@@@std@@QAEXPAV?$CArray@G@@IABV3@@Z=@FillInsert@20")
int main()
{
    int n, to, i;
    for (n = 0; n <= 5; ++n) for (to = 0; to < 9; ++to) {
        NewHeap(); Outer o = Fill(n, n + 1), was = o; Vec x = Make(9, Len(9)); g_fills = 0; Row(&o, 0, to, &x);
        if (to < n) { CHECK(g_fills == 0 && o.last - o.first == to); for (i = 0; i < to; ++i) CHECK(Is(o.first[i], i, Len(i))); }
        else CHECK(g_fills == 1 && g_self == &o && g_place == was.last && g_n == (unsigned)(to - n) && g_value == &x && o.last == was.last);
        CHECK(o.first == was.first && o.end == was.end && Is(x, 9, Len(9)) && g_wrong == 0 && Live() == Blocks(o) + 1);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f3faf0_TEST PASS\n");
    return 0;
}
