// Behaviour test of 0x0071FDF0, run on the object of the row: both layers of 0x18 bytes change places, the first through a copy; what stands beside them stays
#define ROW "0071fdf0"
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
static const long* g_from;
class CTCHeroMorph;
namespace std { template <class, class> struct pair; }
class CCompositeBlendDesc;
class CTCHeroMorph { public: class CTextureLayer;  friend int __cdecl ::main(); };
class CCompositeBlendDesc { public: CCompositeBlendDesc(CCompositeBlendDesc const & a0);  friend int __cdecl ::main(); };
namespace std { template <class A0> void __fastcall swap(std::pair<long, CTCHeroMorph::CTextureLayer> & a0, std::pair<long, CTCHeroMorph::CTextureLayer> & a1); }
CCompositeBlendDesc::CCompositeBlendDesc(CCompositeBlendDesc const & a0) { g_from = (const long*)&a0; memcpy(this, &a0, 16); }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<long, CTCHeroMorph::CTextureLayer> P; long v[3][6]; int i; for (i = 0; i < 18; ++i) v[0][i] = 100 + i; FILL; std::swap<P>(*(P*)v[0], *(P*)v[2]); for (i = 0; i < 6; ++i) CHECK(v[0][i] == 112 + i && v[1][i] == 106 + i && v[2][i] == 100 + i); CHECK(g_from == v[0] + 2);
    if (g_bad) { printf("0071fdf0 FAIL\n"); return 1; }
    printf("0071fdf0_TEST PASS\n");
    return 0;
}
