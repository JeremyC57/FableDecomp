// Behaviour test of 0x00720C00, run on the object of the row: the layers are split by the pivot: smaller keys first, equal ones may stand on either side as in the library, no layer is lost, the first of the second half comes back
#define ROW "00720c00"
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
class CTCHeroMorph;
namespace std { template <class, class> struct pair; }
template <class, class> class CKeyPairCompareLess;
class CCompositeBlendDesc;
class CTCHeroMorph { public: class CTextureLayer;  friend int __cdecl ::main(); };
namespace std { template<> struct pair<long, CTCHeroMorph::CTextureLayer> {  public: long v[6]; pair(const pair& o) { memcpy(v, o.v, sizeof v); } friend int __cdecl ::main(); }; }
template<> class CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> { };
class CCompositeBlendDesc { public: CCompositeBlendDesc(CCompositeBlendDesc const & a0);  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> std::pair<long, CTCHeroMorph::CTextureLayer> * __fastcall __unguarded_partition(std::pair<long, CTCHeroMorph::CTextureLayer> * a0, std::pair<long, CTCHeroMorph::CTextureLayer> * a1, std::pair<long, CTCHeroMorph::CTextureLayer> a2, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> a3); }
CCompositeBlendDesc::CCompositeBlendDesc(CCompositeBlendDesc const & a0) { memcpy(this, &a0, 16); }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<long, CTCHeroMorph::CTextureLayer> P; static const long key[5][8] = { { 5, 1, 9, 3, 7, 2, 8, 6 }, { 1, 2, 3, 4, 5, 6, 7, 8 }, { 8, 7, 6, 5, 4, 3, 2, 1 }, { 5, 5, 5, 5, 5, 5, 5, 5 }, { 9, 9, 5, 1, 1, 1, 9, 5 } }; long v[8][6]; int c, i, k; static const long pivot = 5;
    for (c = 0; c < 5; ++c) {
        for (i = 0; i < 8; ++i) { v[i][0] = key[c][i]; for (k = 1; k < 6; ++k) v[i][k] = key[c][i] * 16 + k; } long x[6]; x[0] = pivot; for (k = 1; k < 6; ++k) x[k] = 0x99; CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> less;
        long w[8]; for (i = 0; i < 8; ++i) w[i] = key[c][i]; int a = 0, b = 8; for (;;) { while (w[a] < pivot) ++a; --b; while (pivot < w[b]) --b; if (a >= b) break; long q = w[a]; w[a] = w[b]; w[b] = q; ++a; }
        FILL; long* cut = (long*)std::__unguarded_partition<P*, P, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> >((P*)v, (P*)(v + 8), *(const P*)x, less); CHECK(cut == v[a]); for (i = 0; i < 8; ++i) { CHECK(v[i][0] == w[i]); for (k = 1; k < 6; ++k) CHECK(v[i][k] == w[i] * 16 + k); }
    }
    if (g_bad) { printf("00720c00 FAIL\n"); return 1; }
    printf("00720c00_TEST PASS\n");
    return 0;
}
