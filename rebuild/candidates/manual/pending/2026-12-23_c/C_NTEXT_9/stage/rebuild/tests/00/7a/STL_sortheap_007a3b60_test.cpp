// Links the row object: std::sort_heap over things by their distance to a position: the heap step is supplied here, the loop is the row's.
#include <stdio.h>
#include <string.h>
class CThing { public: float X, Y, Z; int id; };
class CThingCompare_NearestToPos { public: float X, Y, Z; bool operator()(const CThing* a, const CThing* b) const { return Far(a) < Far(b); }
    float Far(const CThing* t) const { return (t->X - X) * (t->X - X) + (t->Y - Y) * (t->Y - Y) + (t->Z - Z) * (t->Z - Z); } };
static int g_steps, g_wrong; static CThing** g_first; static int g_len;
namespace std {
template<class I, class C> void __fastcall sort_heap(I first, I last, C comp);
template<class I, class N, class T, class C> void __fastcall __adjust_heap(I first, N hole, N len, T value, C comp)
{
    ++g_steps; if (first != g_first || hole != 0 || len != --g_len || comp.X != 1.0f || comp.Y != 2.0f || comp.Z != 3.0f) ++g_wrong;
    for (;;) {
        N child = 2 * hole + 1;
        if (child >= len) break;
        if (child + 1 < len && comp(first[child], first[child + 1])) ++child;
        if (!comp(value, first[child])) break;
        first[hole] = first[child]; hole = child;
    }
    first[hole] = value;
}
template void __fastcall __adjust_heap<CThing**, int, CThing*, CThingCompare_NearestToPos>(CThing**, int, int, CThing*, CThingCompare_NearestToPos);
}
#define CHECK(x) if (!(x)) { printf("007a3b60_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CThing things[7]; CThing* heap[7]; int i;
    static const float far_[7] = { 9, 7, 5, 3, 2, 4, 1 };                       // a heap: the farthest thing first
    for (i = 0; i < 7; ++i) { things[i].X = 1.0f + far_[i]; things[i].Y = 2.0f; things[i].Z = 3.0f; things[i].id = i; heap[i] = &things[i]; }
    CThingCompare_NearestToPos comp; comp.X = 1.0f; comp.Y = 2.0f; comp.Z = 3.0f;
    g_first = heap; g_len = 7;
    std::sort_heap(heap, heap + 7, comp);
    static const int order[7] = { 6, 4, 3, 5, 2, 1, 0 };
    for (i = 0; i < 7; ++i) CHECK(heap[i]->id == order[i])
    CHECK(g_steps == 6 && g_wrong == 0 && g_len == 1)
    heap[0] = &things[0]; heap[1] = &things[1]; g_len = 2; std::sort_heap(heap, heap + 2, comp); CHECK(heap[0] == &things[1] && heap[1] == &things[0] && g_steps == 7) heap[0] = &things[6];
    std::sort_heap(heap, heap + 1, comp); std::sort_heap(heap, heap, comp);     // nothing to sort
    CHECK(g_steps == 7 && heap[0] == &things[6])
    printf("007a3b60_TEST PASS\n");
    return 0;
}
