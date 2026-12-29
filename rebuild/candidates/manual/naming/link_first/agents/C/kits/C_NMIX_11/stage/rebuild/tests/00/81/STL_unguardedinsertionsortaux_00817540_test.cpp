// Behaviour test for 0x00817540: std::__unguarded_insertion_sort_aux of the hit-location records
// Runs of 0 to 14 records behind a smallest one come out in order, equal ones in their old order, all 32 bytes with them, and nothing else is touched.
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "00817540.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
typedef THitLocationIntersectionElement E;
static unsigned long g_seed; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7fff) % n; }
static E Make(long key, int n) { E e; e.key = key; e.hit_location = (NHitLocations::CHitLocation*)(100 + n); e.intersection_pos = C3DVector(n + 0.5f, n + 1.5f, n + 2.5f); e.outward_normal = C3DVector(-1.0f * n, n * 2.0f, n * 3.0f); return e; }
int main()
{
    for (int k = 0; k < 150; ++k) {
        E a[18], want[18]; int n = k % 15, i, j; for (i = 0; i < 18; ++i) a[i] = Make(Rnd(7) - 3, i); a[0].key = -100; for (i = 0; i < 18; ++i) want[i] = a[i];
        for (i = 1; i <= n; ++i) { E v = want[i]; for (j = i; want[j - 1].key > v.key; --j) want[j] = want[j - 1]; want[j] = v; }
        std::__unguarded_insertion_sort_aux(a + 1, a + 1 + n, (E*)0, THitLocationIntersectionElementPred()); CHECK(!memcmp(a, want, sizeof a));
    }
    printf(g_fails ? "00817540_TEST FAIL\n" : "00817540_TEST PASS\n");
    return g_fails ? 1 : 0;
}
