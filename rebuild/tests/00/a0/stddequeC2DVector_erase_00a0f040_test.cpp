// Links the row's object: std::deque<C2DVector>::erase(first, last). Every range in deques over one to four nodes that start at different places in a node: the points stay in order, the shorter side moves (the front when fewer than half of
// the points that stay stand before the range), the nodes it leaves are freed, the place behind the range comes back; the whole range goes through clear(). clear() and _M_advance are bound here.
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
struct Point { float X, Y; }; struct It { Point *cur, *first, *last; Point** node; };       // 16 points per node
struct Deque { It Start, Finish; Point** Map; unsigned int MapSize; };
static Point P(int i) { Point p = { i + 0.25f, -2.0f * i }; return p; }
static bool Is(const Point& p, int i) { Point q = P(i); return p.X == q.X && p.Y == q.Y; }
static It At(Point** map, int i) { It t; t.node = map + i / 16; t.first = *t.node; t.last = t.first + 16; t.cur = t.first + i % 16; return t; }
static bool Same(const It& a, const It& b) { return a.cur == b.cur && a.first == b.first && a.last == b.last && a.node == b.node; }
static int g_clears = 0; static Deque* g_self = 0;
extern "C" void __fastcall Clear(Deque* self, int) { ++g_clears; CHECK(self == g_self); self->Finish = self->Start; }
extern "C" void __fastcall Advance(It* self, int, int n) { int at = (int)(self->cur - self->first) + n, step = at >= 0 ? at / 16 : -((15 - at) / 16); self->node += step; self->first = *self->node; self->last = self->first + 16; self->cur = self->first + (at - step * 16); }
extern "C" It* __fastcall Row(Deque* self, int, It* result, It first, It last);
#pragma comment(linker, "/alternatename:@Row@44=?erase@?$deque@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@2@U32@0@Z")
#pragma comment(linker, "/alternatename:?_M_advance@?$_Deque_iterator_base@VC2DVector@@@std@@QAEXH@Z=@Advance@12")
#pragma comment(linker, "/alternatename:?clear@?$deque@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXXZ=@Clear@8")
int main()
{
    static const int ns[5] = { 1, 5, 15, 33, 50 }, starts[4] = { 0, 3, 14, 15 }; int s, i, a, b, k;
    for (s = 0; s < 4; ++s) for (i = 0; i < 5; ++i) for (a = 0; a <= ns[i]; a += 1 + ns[i] / 9) for (b = a; b <= ns[i]; b += 1 + ns[i] / 11) {
        int n = ns[i], at = starts[s] + 16, used = (at + n) / 16; NewHeap(); Deque d; d.MapSize = 8; d.Map = (Point**)malloc(32); for (k = 0; k < 8; ++k) d.Map[k] = k >= 1 && k <= used ? (Point*)malloc(128) : 0;
        for (k = 0; k < n; ++k) *At(d.Map, at + k).cur = P(k); d.Start = At(d.Map, at); d.Finish = At(d.Map, at + n); g_self = &d; g_clears = 0; It r[3]; std::memset(r, 0x5A, sizeof(r)); Deque was = d;
        CHECK(Row(&d, 0, &r[1], At(d.Map, at + a), At(d.Map, at + b)) == &r[1]); CHECK(g_wrong == 0 && d.Map == was.Map && d.MapSize == 8 && r[0].node == (Point**)0x5A5A5A5A && r[2].cur == (Point*)0x5A5A5A5A);
        if (a == 0 && b == n) { CHECK(g_clears == 1 && Same(r[1], d.Finish) && Live() == 1 + used); continue; }
        int cut = b - a, front = a < (n - cut) / 2 ? cut : 0, from = at + front, to = from + n - cut; CHECK(g_clears == 0 && Same(d.Start, At(d.Map, from)) && Same(d.Finish, At(d.Map, to)) && Same(r[1], At(d.Map, from + a)));
        for (k = 0; k < n - cut; ++k) CHECK(Is(*At(d.Map, from + k).cur, k < a ? k : k + cut)); CHECK(Live() == 1 + to / 16 - from / 16 + 1); for (k = from / 16; k <= to / 16; ++k) CHECK(SizeOf(d.Map[k]) == 128);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a0f040_TEST PASS\n");
    return 0;
}
