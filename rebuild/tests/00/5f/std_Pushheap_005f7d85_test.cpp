// Behaviour test of 0x005F7D85, run on the object of the row: the value climbs from the hole while the parent is smaller, not when it is equal, and never above the top
#define ROW "005f7d85"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
enum EHeroAbility { };
namespace std { template <class, class> struct pair; }
template <class, class> class CKeyPairCompareLess;
namespace std { template<> struct pair<long, EHeroAbility> {  public: long First, Second; friend int __cdecl ::main(); }; }
template<> class CKeyPairCompareLess<long, EHeroAbility> { };
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __push_heap(std::pair<long, EHeroAbility> * a0, int a1, int a2, std::pair<long, EHeroAbility> a3, CKeyPairCompareLess<long, EHeroAbility> a4); }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<long, EHeroAbility> P; typedef CKeyPairCompareLess<long, EHeroAbility> L; long h[12][2]; int i; long key[12] = { 90, 70, 80, 30, 60, 50, 40, 10, 20, 0, 0, 0 };
    struct SCase { int Hole, Top; long Key; int End; } cases[] = { { 9, 0, 95, 0 }, { 9, 0, 75, 1 }, { 9, 0, 70, 4 }, { 9, 0, 60, 9 }, { 9, 0, 61, 4 }, { 9, 1, 95, 1 }, { 9, 4, 95, 4 }, { 10, 0, 65, 4 }, { 10, 0, 5, 10 }, { 0, 0, 5, 0 }, { 3, 0, 200, 0 }, { 5, 2, 200, 2 } };
    for (int c = 0; c < 12; ++c) {
        for (i = 0; i < 12; ++i) { h[i][0] = key[i]; h[i][1] = 1000 + i; } P value; ((long*)&value)[0] = cases[c].Key; ((long*)&value)[1] = 77; L less; FILL; std::__push_heap<P*, int, P, L>((P*)h, cases[c].Hole, cases[c].Top, value, less);
        CHECK(h[cases[c].End][0] == cases[c].Key && h[cases[c].End][1] == 77); int at = cases[c].Hole; while (at != cases[c].End) { int up = (at - 1) / 2; CHECK(h[at][0] == key[up] && h[at][1] == 1000 + up); at = up; }
        for (i = 0; i < 12; ++i) { int on = 0; for (at = cases[c].Hole; at > cases[c].End; at = (at - 1) / 2) on |= at == i; if (!on && i != cases[c].End) CHECK(h[i][0] == key[i] && h[i][1] == 1000 + i); }
    }
    if (g_bad) { printf("005f7d85 FAIL\n"); return 1; }
    printf("005f7d85_TEST PASS\n");
    return 0;
}
