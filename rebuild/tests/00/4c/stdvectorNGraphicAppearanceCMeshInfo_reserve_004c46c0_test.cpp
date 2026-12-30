// Behaviour test of 0x004C46C0, run on the object of the row: a larger block takes the elements over, a block that is large enough stays
#define ROW "004c46c0"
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
namespace NGraphicAppearance { class CMeshInfo; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template<> class vector<NGraphicAppearance::CMeshInfo, std::allocator<NGraphicAppearance::CMeshInfo> > { public: void reserve(unsigned int a0);  friend int __cdecl ::main(); }; }
int main()
{
    typedef NGraphicAppearance::CMeshInfo E; long* old = (long*)malloc(24); long v[3]; int i; for (i = 0; i < 6; ++i) old[i] = i + 1; v[0] = (long)old; v[1] = v[2] = (long)(old + 6); std::vector<E>* p = (std::vector<E>*)v;
    p->reserve(1); p->reserve(2); CHECK(v[0] == (long)old && v[1] == (long)(old + 6) && v[2] == v[1]); p->reserve(5); long* b = (long*)v[0]; CHECK(b != old && v[1] == (long)(b + 6) && v[2] == (long)(b + 15)); for (i = 0; i < 6; ++i) CHECK(b[i] == i + 1);
    v[0] = v[1] = v[2] = 0; p->reserve(3); b = (long*)v[0]; CHECK(b && v[1] == (long)b && v[2] == (long)(b + 9)); v[1] = (long)(b + 3); p->reserve(4); b = (long*)v[0]; CHECK(v[1] == (long)(b + 3) && v[2] == (long)(b + 12));
    if (g_bad) { printf("004c46c0 FAIL\n"); return 1; }
    printf("004c46c0_TEST PASS\n");
    return 0;
}
