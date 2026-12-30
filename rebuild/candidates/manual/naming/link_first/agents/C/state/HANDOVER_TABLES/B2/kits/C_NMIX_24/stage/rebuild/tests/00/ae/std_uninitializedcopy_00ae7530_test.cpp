// Behaviour test of 0x00AE7530, run on the object of the row: every group is copied, the number and then the blends, into free places; a null place is only passed over
#define ROW "00ae7530"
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
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class C3DGroup2;
namespace std { struct __false_type; }
class C3DVertexBlend2;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { struct __false_type {  public: long v; friend int __cdecl ::main(); }; }
namespace std { template<> class vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > { public: vector(std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1> C3DGroup2 * __fastcall __uninitialized_copy(C3DGroup2 const * a0, C3DGroup2 const * a1, C3DGroup2 * a2, std::__false_type const & a3); }
std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> >::vector(std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> > const & a0) { Did('v', (long)this, (long)&a0); }
int main()
{
    long a[13], b[13]; for (int i = 0; i < 13; ++i) { a[i] = 100 + i; b[i] = 7; } typedef const C3DGroup2* I; std::__false_type f; CHECK((void*)(Dirty(), std::__uninitialized_copy<const C3DGroup2*, C3DGroup2*>((I)a, (I)(a + 12), (C3DGroup2*)b, f)) == b + 12);
    for (int k = 0; k < 3; ++k) { WAS 'v', (long)(b + 4 * k + 1), (long)(a + 4 * k + 1)); CHECK(b[4 * k] == 100 + 4 * k && b[4 * k + 1] == 7 && b[4 * k + 3] == 7); } END; CHECK(b[12] == 7); CHECK((void*)(Dirty(), std::__uninitialized_copy<const C3DGroup2*, C3DGroup2*>((I)a, (I)a, (C3DGroup2*)b, f)) == b); END;
    if (g_bad) { printf("00ae7530 FAIL\n"); return 1; }
    printf("00ae7530_TEST PASS\n");
    return 0;
}
