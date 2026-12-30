// Links the row's object: std::vector<CArray<C2DLineF> >::_M_fill_insert(place, n, value). Every length, room and place, a value outside and one that stands in the vector itself: with enough room the copies stand at the
// place and the others keep their order, else _M_insert_overflow is asked with the same place, value and number (bound here). No block is lost or freed twice.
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
struct Line { float X0, Y0, X1, Y1; };
static Line LineOf(int seed, int i) { Line l = { (float)seed, (float)i, seed + 0.5f, -1.0f - i }; return l; }
static bool SameLine(const Line& a, const Line& b) { return std::memcmp(&a, &b, 16) == 0; }
static int Len(int seed) { return (seed * 7 + 3) % 5; }                             // lengths of the inner containers, 0 too
struct T { Line *first, *last, *end; };                                              // CArray<C2DLineF>
static T Make(int seed) { T v; int i, n = Len(seed); v.first = n ? (Line*)malloc(n * 16) : 0; for (i = 0; i < n; ++i) v.first[i] = LineOf(seed, i); v.last = v.end = v.first + n; return v; }
static bool Is(const T& v, int seed) { int i, n = Len(seed); if (v.last - v.first != n || v.end < v.last || (n && SizeOf(v.first) != (size_t)((char*)v.end - (char*)v.first))) return false; for (i = 0; i < n; ++i) if (!SameLine(v.first[i], LineOf(seed, i))) return false; return true; }
static int Owned(const T& v) { return v.first != 0; }
static void End(T& v) { free(v.first); }
struct Vec { T *first, *last, *end; };
static Vec Fill(int n, int cap) { Vec v; int i; v.first = cap ? (T*)malloc(cap * sizeof(T)) : 0; for (i = 0; i < n; ++i) v.first[i] = Make(i); v.last = v.first + n; v.end = v.first + cap; return v; }
static int Blocks(const Vec& v) { int n = v.first != 0; for (T* e = v.first; e != v.last; ++e) n += Owned(*e); return n; }
static bool Holds(const Vec& v, int n, int at, int add, int what)                     // elements 0 .. n - 1 with `add` copies of element `what` at place `at`
{
    int i; if (v.last - v.first != n + add) return false;
    for (i = 0; i < n + add; ++i) if (!Is(v.first[i], i < at ? i : i < at + add ? what : i - add)) return false; return true;
}
extern "C" T* __fastcall AssignArray(T* self, int, const T* other) { int n = (int)(other->last - other->first); if (self == other) return self; Line* p = n ? (Line*)malloc(n * 16) : 0; if (n) std::memcpy(p, other->first, n * 16); free(self->first); self->first = p; self->last = self->end = p + n; return self; }
static int g_asked = 0; static const Vec* g_self; static T* g_place; static const T* g_value; static unsigned int g_n; static int g_end;
extern "C" void __fastcall Overflow(Vec* self, int, T* place, const T* value, const void*, unsigned int n, int at_end) { ++g_asked; g_self = self; g_place = place; g_value = value; g_n = n; g_end = at_end & 255; }
extern "C" void __fastcall Row(Vec* self, int, T* place, unsigned int n, const T* value);
#pragma comment(linker, "/alternatename:@Row@20=?_M_fill_insert@?$vector@V?$CArray@VC2DLineF@@@@V?$allocator@V?$CArray@VC2DLineF@@@@@std@@@std@@QAEXPAV?$CArray@VC2DLineF@@@@IABV3@@Z")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@V?$CArray@VC2DLineF@@@@V?$allocator@V?$CArray@VC2DLineF@@@@@std@@@std@@IAEXPAV?$CArray@VC2DLineF@@@@ABV3@ABU__false_type@2@I_N@Z=@Overflow@28")
#pragma comment(linker, "/alternatename:??4?$vector@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@QAEAAV01@ABV01@@Z=@AssignArray@12")
int main()
{
    int n, room, at, add, own;
    for (n = 0; n <= 5; ++n) for (room = 0; room < 5; ++room) for (at = 0; at <= n; ++at) for (add = 0; add < 5; ++add) for (own = -1; own < n; ++own) {
        NewHeap(); Vec v = Fill(n, n + room), was = v; T x = Make(9); const T* value = own < 0 ? &x : v.first + own; g_asked = 0;
        Row(&v, 0, v.first + at, add, value); CHECK(v.first == was.first && v.end == was.end);
        if (add <= room) { CHECK(g_asked == 0); CHECK(Holds(v, n, at, add, own < 0 ? 9 : own)); }
        else { CHECK(g_asked == 1 && g_self == &v && g_place == v.first + at && g_value == value && g_n == (unsigned)add && g_end == 0); CHECK(Holds(v, n, 0, 0, 0)); }
        CHECK(Is(x, 9) && g_wrong == 0 && Live() == Blocks(v) + Owned(x));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a750e0_TEST PASS\n");
    return 0;
}
