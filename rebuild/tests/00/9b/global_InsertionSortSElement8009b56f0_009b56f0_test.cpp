// Behaviour test for 0x009B56F0 std::__insertion_sort over pair<unsigned long, unsigned long>, linked with the row object. The templates are only declared here, so that no copy of the test's own can stand in for the row.
// __linear_insert is a stub.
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

static E a[5]; static int g_calls = 0, g_wrong = 0;
namespace std {
template <> void __fastcall __linear_insert<E*, E, CLess>(E* first, E* last, E value, CLess)
{
    ++g_calls;
    if (first != a || last != a + g_calls || value.first != last->first || value.second != last->second || &value == last) ++g_wrong;
}
}

int main()
{
    int bad = 0, i;
    for (i = 0; i < 5; ++i) a[i] = E(10 - i, i * 3);
    std::__insertion_sort(a, a, CLess());     if (g_calls != 0) bad |= 1;
    std::__insertion_sort(a, a + 1, CLess()); if (g_calls != 0) bad |= 2;
    std::__insertion_sort(a, a + 5, CLess()); if (g_calls != 4) bad |= 4;      // every element behind the first, by value
    if (g_wrong) bad |= 8;
    for (i = 0; i < 5; ++i) if (a[i].first != (unsigned long)(10 - i)) bad |= 16;
    if (bad) { printf("009b56f0_TEST FAIL %d\n", bad); return 1; }
    printf("009b56f0_TEST PASS\n");
    return 0;
}
