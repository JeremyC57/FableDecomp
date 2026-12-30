// Links the row's object: std::copy_backward(first, last, result) for deque<C2DVector>: the range goes to the places that end at `result`, also inside one deque where both overlap; the new first place comes back, nothing else is written.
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
extern "C" It* __fastcall Row(It* end, int, It first, It last, It result);
#pragma comment(linker, "/alternatename:@Row@56=??$copy_backward@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00@Z")
int main()
{
    static const int ns[6] = { 0, 1, 7, 16, 21, 40 }; int a, i, d, c;
    for (a = 0; a < 17; ++a) for (i = 0; i < 6; ++i) for (d = 0; d < 35; d += 3) {
        Setup(); int n = ns[i]; It end[3]; std::memset(end, 0x5A, sizeof(end)); CHECK(Row(&end[1], 0, At(g_firstMap, a), At(g_firstMap, a + n), At(g_firstMap, a + n + d)) == &end[1]);
        CHECK(Same(end[1], At(g_firstMap, a + d)) && end[0].node == (Point**)0x5A5A5A5A && end[2].cur == (Point*)0x5A5A5A5A);
        for (c = 0; c < 128; ++c) CHECK(Is(*At(g_firstMap, c).cur, c < a + d || c >= a + d + n ? c : c - d));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a0ef90_TEST PASS\n");
    return 0;
}
