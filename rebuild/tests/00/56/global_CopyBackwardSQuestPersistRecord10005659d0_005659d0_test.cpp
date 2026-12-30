// Behaviour test of 0x005659D0, run on the object of the row: the activities are copied from the last to the first: three texts and two flags; the first place comes back
#define ROW "005659d0"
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
namespace std { struct random_access_iterator_tag; }
class CCharString;
class CTCHeroOnlineScoreboard { public: class CActivity;  friend int __cdecl ::main(); };
class CCharString { public: CCharString const & operator=(CCharString const & a0);  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> CTCHeroOnlineScoreboard::CActivity * __fastcall __copy_backward(CTCHeroOnlineScoreboard::CActivity * a0, CTCHeroOnlineScoreboard::CActivity * a1, CTCHeroOnlineScoreboard::CActivity * a2, std::random_access_iterator_tag const & a3, int * a4); }
CCharString const & CCharString::operator=(CCharString const & a0) { Did('=', (long)this, (long)&a0); *(long*)this = *(const long*)&a0; return *this; }
int main()
{
    typedef CTCHeroOnlineScoreboard::CActivity E; const std::random_access_iterator_tag& tag = *(std::random_access_iterator_tag*)0; long v[4][4] = { { 1, 2, 3, 0x77770001 }, { 4, 5, 6, 0x77770100 }, { 7, 8, 9, 0x55555555 }, { 0 } }; int i, k;
    CHECK(((void*)std::__copy_backward<E*, E*, int>((E*)v, (E*)v, (E*)(v + 4), tag, 0) == v + 4)); END;
    CHECK(((void*)std::__copy_backward<E*, E*, int>((E*)v, (E*)(v + 3), (E*)(v + 4), tag, 0) == v + 1)); for (i = 2; i >= 0; --i) for (k = 0; k < 3; ++k) WAS '=', (long)&v[i + 1][k], (long)&v[i][k]); END;
    for (i = 0; i < 3; ++i) for (k = 0; k < 3; ++k) CHECK(v[i + 1][k] == 3 * i + k + 1); CHECK(v[1][3] == 0x77770001 && v[2][3] == 0x55550100 && v[3][3] == 0x00005555);
    if (g_bad) { printf("005659d0 FAIL\n"); return 1; }
    printf("005659d0_TEST PASS\n");
    return 0;
}
