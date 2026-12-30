// Links the row's object: std::__uninitialized_fill_copy(result, mid, value, first, last) for deque<C2DVector>: [result, mid) is filled with the value, [first, last) is copied behind it, the end comes back; nothing else is written.
// Ranges that lie across several nodes of the deques, at all positions in a node.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Point { float X, Y; }; struct It { Point *cur, *first, *last; Point** node; };       // std::deque<C2DVector>: 16 points per node
static Point g_first[8][16], g_second[8][16]; static Point* g_firstMap[8]; static Point* g_secondMap[8];
static It At(Point** map, int i) { It t; t.node = map + i / 16; t.first = *t.node; t.last = t.first + 16; t.cur = t.first + i % 16; return t; }
static bool Same(const It& a, const It& b) { return a.cur == b.cur && a.first == b.first && a.last == b.last && a.node == b.node; }
static Point P(int i) { Point p = { i + 0.25f, -2.0f * i }; return p; }
static bool Is(const Point& p, int i) { Point q = P(i); return p.X == q.X && p.Y == q.Y; }
static void Setup() { int i, k; for (i = 0; i < 8; ++i) { g_firstMap[i] = g_first[(i * 3) % 8]; g_secondMap[i] = g_second[(i * 5) % 8]; } for (i = 0; i < 8; ++i) for (k = 0; k < 16; ++k) { g_firstMap[i][k] = P(i * 16 + k); g_secondMap[i][k] = P(1000 + i * 16 + k); } }
extern "C" It* __fastcall Row(It* end, const Point* value, It result, It mid, It first, It last);
#pragma comment(linker, "/alternatename:@Row@72=??$__uninitialized_fill_copy@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@VC2DVector@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@0ABVC2DVector@@00@Z")
int main()
{
    static const int ns[6] = { 0, 1, 7, 16, 21, 40 }; int a, b, i, j, c; Point x = P(500);
    for (a = 0; a < 17; a += 4) for (b = 13; b < 18; ++b) for (i = 0; i < 6; ++i) for (j = 0; j < 6; ++j) {
        Setup(); int n = ns[i], fill = ns[j]; It end[3]; std::memset(end, 0x5A, sizeof(end)); CHECK(Row(&end[1], &x, At(g_secondMap, b), At(g_secondMap, b + fill), At(g_firstMap, a), At(g_firstMap, a + n)) == &end[1]);
        CHECK(Same(end[1], At(g_secondMap, b + fill + n)) && end[0].node == (Point**)0x5A5A5A5A && end[2].cur == (Point*)0x5A5A5A5A);
        for (c = 0; c < 128; ++c) { CHECK(Is(*At(g_firstMap, c).cur, c)); CHECK(Is(*At(g_secondMap, c).cur, c < b || c >= b + n + fill ? 1000 + c : c < b + fill ? 500 : a + c - b - fill)); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a0ec80_TEST PASS\n");
    return 0;
}
