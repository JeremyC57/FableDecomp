// Behaviour test of 0x0051D2D0, run on the object of the row: the place, the number and the region are handed on
#define ROW "0051d2d0"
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
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template<> class vector<CRegion, std::allocator<CRegion> > { public: void insert(CRegion * a0, unsigned int a1, CRegion const & a2); public: void _M_fill_insert(CRegion * a0, unsigned int a1, CRegion const & a2);  friend int __cdecl ::main(); }; }
void std::vector<CRegion, std::allocator<CRegion> >::_M_fill_insert(CRegion * a0, unsigned int a1, CRegion const & a2) { Did('i', (long)this, (long)a0, a1, (long)&a2); }
int main()
{
    long v[3]; ((std::vector<CRegion>*)v)->insert((CRegion*)0x10, 3, *(CRegion*)0x20); WAS 'i', (long)v, 0x10, 3, 0x20); END;
    if (g_bad) { printf("0051d2d0 FAIL\n"); return 1; }
    printf("PASS_0051d2d0\n");
    return 0;
}
