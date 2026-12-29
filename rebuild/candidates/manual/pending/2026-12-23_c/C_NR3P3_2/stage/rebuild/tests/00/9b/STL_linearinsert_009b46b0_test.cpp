// Behaviour test for 0x009B46B0 std::__linear_insert over pair<unsigned long, unsigned long>, linked with the row object. The templates are only declared here, so that no copy of the test's own can stand in for the row.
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

static bool Is(const E* a, const unsigned long* keys, const long* values, int n)
{
    for (int i = 0; i < n; ++i) if (a[i].first != keys[i] || (long)a[i].second != values[i]) return false;
    return true;
}

int main()
{
    int bad = 0;
    E a[6] = { E(4, 1), E(6, 2), E(0x90000000ul, 3), E(8, 4), E(1, 5), E(55, 6) };
    std::__linear_insert(a, a + 3, E(a[3]), CLess());              // inside the sorted run
    { unsigned long k[6] = { 4, 6, 8, 0x90000000ul, 1, 55 }; long v[6] = { 1, 2, 4, 3, 5, 6 }; if (!Is(a, k, v, 6)) bad |= 1; }
    std::__linear_insert(a, a + 4, E(a[4]), CLess());              // a new smallest key: the run moves up by one
    { unsigned long k[6] = { 1, 4, 6, 8, 0x90000000ul, 55 }; long v[6] = { 5, 1, 2, 4, 3, 6 }; if (!Is(a, k, v, 6)) bad |= 2; }
    E b[3] = { E(3, 7), E(3, -9), E(2, 0) };
    std::__linear_insert(b, b + 1, E(b[1]), CLess());              // an equal key stays behind
    { unsigned long k[3] = { 3, 3, 2 }; long v[3] = { 7, -9, 0 }; if (!Is(b, k, v, 3)) bad |= 4; }
    if (bad) { printf("009b46b0_TEST FAIL %d\n", bad); return 1; }
    printf("009b46b0_TEST PASS\n");
    return 0;
}
