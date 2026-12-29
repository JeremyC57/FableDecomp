// Behaviour test of 0x0057FD32, run on the object of the row: the elements behind the place move down by one, the place comes back
#define ROW "0057fd32"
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
class CRegion;
class C3DVector;
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template<> class vector<std::pair<CRegion const *, C3DVector>, std::allocator<std::pair<CRegion const *, C3DVector> > > { public: std::pair<CRegion const *, C3DVector> * erase(std::pair<CRegion const *, C3DVector> * a0);  friend int __cdecl ::main(); }; }
int main()
{
    typedef std::pair<const CRegion*, C3DVector> E; long m[6][4]; int n, i, k;
    for (n = 0; n < 5; ++n) {
        for (i = 0; i < 6; ++i) for (k = 0; k < 4; ++k) m[i][k] = 0x100 * i + k; long v[3] = { (long)m[0], (long)m[5], (long)(m + 6) }; CHECK((void*)((std::vector<E>*)v)->erase((E*)m[n]) == m[n]);
        CHECK(v[0] == (long)m[0] && v[1] == (long)m[4] && v[2] == (long)(m + 6)); for (i = 0; i < 6; ++i) for (k = 0; k < 4; ++k) CHECK(m[i][k] == 0x100 * (i >= n && i < 4 ? i + 1 : i) + k);
    }
    if (g_bad) { printf("0057fd32 FAIL\n"); return 1; }
    printf("0057fd32_TEST PASS\n");
    return 0;
}
