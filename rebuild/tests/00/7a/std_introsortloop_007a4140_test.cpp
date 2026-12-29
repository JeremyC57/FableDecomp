// Links the row object: std::__introsort_loop over things by their distance to a position: the median split until 16 are left, the heap for a depth of 0 with sort_heap supplied here.
#include <stdio.h>
#include <string.h>
class C3DVector { public: float X, Y, Z; };
class CThing { public: C3DVector Pos; int id; const C3DVector& GetPos() const; };
static int g_wrong, g_heaps, g_heapLen; const C3DVector& CThing::GetPos() const { return Pos; }
static float Far(const CThing* t) { return t ? (t->Pos.X - 1) * (t->Pos.X - 1) + (t->Pos.Y - 2) * (t->Pos.Y - 2) + (t->Pos.Z - 3) * (t->Pos.Z - 3) : 1e9f; }
class CThingCompare_NearestToPos { public: C3DVector Pos; CThingCompare_NearestToPos() { } CThingCompare_NearestToPos(const CThingCompare_NearestToPos& o) : Pos(o.Pos) { } };
namespace std {
template<class I, class T, class N, class C> void __fastcall __introsort_loop(I first, I last, T* tag, N depth, C comp);
template<class I, class C> void __fastcall sort_heap(I first, I last, C comp)
{
    int n = last - first; ++g_heaps; g_heapLen += n; if (comp.Pos.X != 1 || comp.Pos.Y != 2 || comp.Pos.Z != 3) ++g_wrong;
    for (int i = 1; i < n; ++i) if (Far(first[(i - 1) / 2]) < Far(first[i])) ++g_wrong;     // a heap: the farthest thing first
    for (int a = 0; a < n; ++a) for (int b = a + 1; b < n; ++b) if (Far(first[b]) < Far(first[a])) { CThing* t = first[a]; first[a] = first[b]; first[b] = t; }
}
template void __fastcall sort_heap<CThing**, CThingCompare_NearestToPos>(CThing**, CThing**, CThingCompare_NearestToPos);
}
#define CHECK(x) if (!(x)) { printf("007a4140_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static CThing things[64]; CThing* list[66]; CThingCompare_NearestToPos comp; comp.Pos.X = 1; comp.Pos.Y = 2; comp.Pos.Z = 3; int n, order, depth, i, j;
    for (n = 0; n <= 64; n += n < 18 ? 1 : 9) for (order = 0; order < 4; ++order) for (depth = 0; depth <= 12; depth += depth < 2 ? 1 : 10) {
        g_heaps = g_heapLen = 0; list[0] = list[n + 1] = (CThing*)1; bool seen[64]; memset(seen, 0, sizeof seen);
        for (i = 0; i < n; ++i) {
            int k = order == 0 ? i : order == 1 ? n - i : order == 2 ? (i * 37 + 11) % 64 : i % 5;
            things[i].Pos.X = 1.0f + (i % 3 == 0 ? k : 0); things[i].Pos.Y = 2.0f - (i % 3 == 1 ? k : 0); things[i].Pos.Z = 3.0f + (i % 3 == 2 ? k : 0); things[i].id = i; list[i + 1] = &things[i];
        }
        if (order == 2 && n > 20) { list[5] = 0; seen[4] = true; }                          // no thing: behind all others
        std::__introsort_loop(list + 1, list + 1 + n, (CThing**)0, depth, comp);
        CHECK(list[0] == (CThing*)1 && list[n + 1] == (CThing*)1)
        for (i = 0; i < n; ++i) { CThing* t = list[i + 1]; if (t) { CHECK(!seen[t->id]) seen[t->id] = true; } for (j = i + 16; j < n; ++j) CHECK(Far(t) <= Far(list[j + 1])) }
        for (i = 0; i < n; ++i) CHECK(seen[i])
        if (n <= 16) { CHECK(g_heaps == 0) for (i = 0; i < n; ++i) CHECK(list[i + 1] == &things[i]) }
        else if (depth == 0) { CHECK(g_heaps == 1 && g_heapLen == n) for (i = 1; i < n; ++i) CHECK(Far(list[i]) <= Far(list[i + 1])) }
        else if (depth == 12) CHECK(g_heaps == 0)
    }
    CHECK(g_wrong == 0)
    printf("007a4140_TEST PASS\n");
    return 0;
}
