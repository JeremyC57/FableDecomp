// Behaviour test for 0x009B1B00 std::__unguarded_linear_insert over pair<unsigned long, unsigned long>, linked with the row object. The templates are only declared here, so that no copy of the test's own can stand in for the row.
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
    E a[7] = { E(0, 100), E(2, 1), E(4, -2), E(6, 3), E(0x90000000ul, 4), E(77, 5), E(88, 6) };
    std::__unguarded_linear_insert(a + 5, E(4, 9), CLess());       // goes behind the equal key; the old a[5] is overwritten
    { unsigned long k[7] = { 0, 2, 4, 4, 6, 0x90000000ul, 88 }; long v[7] = { 100, 1, -2, 9, 3, 4, 6 }; if (!Is(a, k, v, 7)) bad |= 1; }
    std::__unguarded_linear_insert(a + 6, E(0x90000001ul, 7), CLess());   // the largest key, unsigned: only the last place is written
    { unsigned long k[7] = { 0, 2, 4, 4, 6, 0x90000000ul, 0x90000001ul }; long v[7] = { 100, 1, -2, 9, 3, 4, 7 }; if (!Is(a, k, v, 7)) bad |= 2; }
    E b[3] = { E(1, 1), E(9, 2), E(0, 0) };
    std::__unguarded_linear_insert(b + 2, E(3, 3), CLess());
    { unsigned long k[3] = { 1, 3, 9 }; long v[3] = { 1, 3, 2 }; if (!Is(b, k, v, 3)) bad |= 4; }
    if (bad) { printf("009b1b00_TEST FAIL %d\n", bad); return 1; }
    printf("009b1b00_TEST PASS\n");
    return 0;
}
