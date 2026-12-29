// Behaviour test of 0x005664B0, run on the object of the row: every activity of the range gets the three texts and the two flags
#define ROW "005664b0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class CTCHeroOnlineScoreboard;
class CCharString;
class CTCHeroOnlineScoreboard { public: class CActivity;  friend int __cdecl ::main(); };
class CCharString { public: CCharString const & operator=(CCharString const & a0);  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1> void __fastcall fill(CTCHeroOnlineScoreboard::CActivity * a0, CTCHeroOnlineScoreboard::CActivity * a1, CTCHeroOnlineScoreboard::CActivity const & a2); }
CCharString const & CCharString::operator=(CCharString const & a0) { Did('=', (long)this, (long)&a0); *(long*)this = *(const long*)&a0; return *this; }
int main()
{
    typedef CTCHeroOnlineScoreboard::CActivity E; long v[3][4], x[4] = { 1, 2, 3, 0x77770001 }; memset(v, 0x55, sizeof v); std::fill<E*, E>((E*)v, (E*)v, *(E*)x); END; std::fill<E*, E>((E*)v, (E*)(v + 2), *(E*)x);
    for (int i = 0; i < 2; ++i) { for (int k = 0; k < 3; ++k) { WAS '=', (long)&v[i][k], (long)&x[k]); CHECK(v[i][k] == k + 1); } CHECK(v[i][3] == 0x55550001); } END; CHECK(v[2][0] == 0x55555555); x[3] = 0x0100; std::fill<E*, E>((E*)v, (E*)(v + 1), *(E*)x); CHECK(v[0][3] == 0x55550100);
    if (g_bad) { printf("005664b0 FAIL\n"); return 1; }
    printf("005664b0_TEST PASS\n");
    return 0;
}
