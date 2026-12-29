// Behaviour test for 0x008183E0: std::__insertion_sort of the hit-location records
// Every record from the second to the last goes to __linear_insert once, in order, with the first place and its own copy of the value; an empty range does nothing.
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "008183e0.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
typedef THitLocationIntersectionElement E;
static unsigned long g_seed; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7fff) % n; }
static E Make(long key, int n) { E e; e.key = key; e.hit_location = (NHitLocations::CHitLocation*)(100 + n); e.intersection_pos = C3DVector(n + 0.5f, n + 1.5f, n + 2.5f); e.outward_normal = C3DVector(-1.0f * n, n * 2.0f, n * 3.0f); return e; }
static int g_calls; static E g_seen[20]; static const E* g_place[20]; static bool g_front;
namespace std { template<class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C comp) { g_front = g_front && (const void*)first == (const void*)g_place[19]; g_place[g_calls] = last; g_seen[g_calls++] = value; } }
int main()
{
    E a[8]; int i, n; for (i = 0; i < 8; ++i) a[i] = Make(9 - i, i); g_place[19] = a;
    for (n = 0; n < 8; ++n) { g_calls = 0; g_front = true; std::__insertion_sort(a, a + n, THitLocationIntersectionElementPred()); CHECK(g_calls == (n ? n - 1 : 0) && g_front); for (i = 1; i < n; ++i) CHECK(g_place[i - 1] == a + i && !memcmp(&g_seen[i - 1], a + i, sizeof(E))); }
    printf(g_fails ? "008183e0_TEST FAIL\n" : "008183e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
