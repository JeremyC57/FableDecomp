// Behaviour test for 0x009B85A0 std::sort over pair<unsigned long, unsigned long>, linked with the row object. The templates are only declared here, so that no copy of the test's own can stand in for the row.
// __introsort_loop, __insertion_sort and __unguarded_insertion_sort_aux are stubs.
#include <stdio.h>
#include <string.h>

namespace std {
template <class A, class B> struct pair { A first; B second; pair() { } pair(const A& a, const B& b) : first(a), second(b) { } pair(const pair& o) : first(o.first), second(o.second) { } };
template <class I, class T, class C> void __fastcall __unguarded_linear_insert(I last, T value, C compare);
template <class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C compare);
template <class I, class C> void __fastcall __insertion_sort(I first, I last, C compare);
template <class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T*, C compare);
template <class I, class T, class S, class C> void __fastcall __introsort_loop(I first, I last, T*, S depth, C compare);
template <class I, class C> void __fastcall sort(I first, I last, C compare);
}
template <class K, class V> class CKeyPairCompareLess { };
typedef std::pair<unsigned long, unsigned long> E;
typedef CKeyPairCompareLess<unsigned long, unsigned long> CLess;

static E a[40]; static int g_loops = 0, g_sorts = 0, g_aux = 0, g_wrong = 0, g_order = 0; static E* g_last = 0; static int g_depth = 0;
namespace std {
template <> void __fastcall __introsort_loop<E*, E, int, CLess>(E* first, E* last, E* type, int depth, CLess)
{
    ++g_loops; if (++g_order != 1 || first != a || last != g_last || type != 0) ++g_wrong; g_depth = depth;
}
template <> void __fastcall __insertion_sort<E*, CLess>(E* first, E* last, CLess)
{
    ++g_sorts; if (++g_order != 2 || first != a || last != (g_last - a > 16 ? a + 16 : g_last)) ++g_wrong;
}
template <> void __fastcall __unguarded_insertion_sort_aux<E*, E, CLess>(E* first, E* last, E* type, CLess)
{
    ++g_aux; if (++g_order != 3 || first != a + 16 || last != g_last || type != 0) ++g_wrong;
}
}
static bool Sort(int n, int loops, int depth, int sorts, int aux)
{
    g_loops = g_sorts = g_aux = g_wrong = g_order = 0; g_depth = -1; g_last = a + n;
    std::sort(a, a + n, CLess());
    return g_loops == loops && g_depth == depth && g_sorts == sorts && g_aux == aux && g_wrong == 0;
}

int main()
{
    int bad = 0;
    if (!Sort(0, 0, -1, 0, 0)) bad |= 1;                           // nothing to sort
    if (!Sort(1, 1, 0, 1, 0)) bad |= 2;
    if (!Sort(3, 1, 2, 1, 0)) bad |= 4;                            // the depth is twice the whole logarithm
    if (!Sort(16, 1, 8, 1, 0)) bad |= 8;                           // up to 16 elements: one insertion sort
    if (!Sort(17, 1, 8, 1, 1)) bad |= 16;                          // more: the first 16, then the rest without a guard
    if (!Sort(40, 1, 10, 1, 1)) bad |= 32;
    if (bad) { printf("009b85a0_TEST FAIL %d\n", bad); return 1; }
    printf("009b85a0_TEST PASS\n");
    return 0;
}
