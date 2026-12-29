// Behaviour test of 0x006B6560, run on the object of the row: every channel of 0x1f0 bytes gets the words and the vectors of the value, first to last; an empty range nothing
#define ROW "006b6560"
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
class CIDrawEnvironmentParams;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CIDrawEnvironmentParams { public: struct CThemeChannel;  friend int __cdecl ::main(); };
namespace std { template<> class vector<long, std::allocator<long> > { public: std::vector<long, std::allocator<long> > & operator=(std::vector<long, std::allocator<long> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<float, std::allocator<float> > { public: std::vector<float, std::allocator<float> > & operator=(std::vector<float, std::allocator<float> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1> void __fastcall fill(CIDrawEnvironmentParams::CThemeChannel * a0, CIDrawEnvironmentParams::CThemeChannel * a1, CIDrawEnvironmentParams::CThemeChannel const & a2); }
std::vector<long, std::allocator<long> > & std::vector<long, std::allocator<long> >::operator=(std::vector<long, std::allocator<long> > const & a0) { Did('l', (long)this, (long)&a0); return *this; }
std::vector<float, std::allocator<float> > & std::vector<float, std::allocator<float> >::operator=(std::vector<float, std::allocator<float> > const & a0) { Did('f', (long)this, (long)&a0); return *this; }
int main()
{
    g_read = g_did = 0;
    typedef CIDrawEnvironmentParams::CThemeChannel C; static long v[4][0x7c], b[0x7c]; int i, k; for (i = 0; i < 0x7c; ++i) { b[i] = 0x1000 + i; for (k = 0; k < 4; ++k) v[k][i] = 0x55555555; } FILL; std::fill<C*, C>((C*)v, (C*)v, *(const C*)b); END; CHECK(v[0][0] == 0x55555555);
    FILL; std::fill<C*, C>((C*)v, (C*)(v + 3), *(const C*)b); for (k = 0; k < 3; ++k) for (i = 0; i < 3; ++i) { WAS 'l', (long)(v[k] + 0x6a + 6 * i), (long)(b + 0x6a + 6 * i)); WAS 'f', (long)(v[k] + 0x6d + 6 * i), (long)(b + 0x6d + 6 * i)); } END;
    for (k = 0; k < 4; ++k) for (i = 0; i < 0x7c; ++i) CHECK(v[k][i] == (k < 3 && i < 0x6a ? 0x1000 + i : 0x55555555));
    if (g_bad) { printf("006b6560 FAIL\n"); return 1; }
    printf("006b6560_TEST PASS\n");
    return 0;
}
