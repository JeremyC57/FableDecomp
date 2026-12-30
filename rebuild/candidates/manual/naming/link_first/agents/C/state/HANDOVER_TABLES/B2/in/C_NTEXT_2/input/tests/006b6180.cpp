// Behaviour test of 0x006B6180, run on the object of the row: the 106 words of colours and scalers go over, then the two vectors of each of the three texture sets
#define ROW "006b6180"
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
struct CIDrawEnvironmentParams::CThemeChannel { public: CIDrawEnvironmentParams::CThemeChannel & operator=(CIDrawEnvironmentParams::CThemeChannel const & a0);  friend int __cdecl ::main(); };
namespace std { template<> class vector<long, std::allocator<long> > { public: std::vector<long, std::allocator<long> > & operator=(std::vector<long, std::allocator<long> > const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<float, std::allocator<float> > { public: std::vector<float, std::allocator<float> > & operator=(std::vector<float, std::allocator<float> > const & a0);  friend int __cdecl ::main(); }; }
std::vector<long, std::allocator<long> > & std::vector<long, std::allocator<long> >::operator=(std::vector<long, std::allocator<long> > const & a0) { Did('l', (long)this, (long)&a0); return *this; }
std::vector<float, std::allocator<float> > & std::vector<float, std::allocator<float> >::operator=(std::vector<float, std::allocator<float> > const & a0) { Did('f', (long)this, (long)&a0); return *this; }
int main()
{
    g_read = g_did = 0;
    static long a[0x80], b[0x80]; int i; for (i = 0; i < 0x80; ++i) { a[i] = 0x55555555; b[i] = 0x1000 + i; } typedef CIDrawEnvironmentParams::CThemeChannel C; CHECK(&(*(C*)a = *(const C*)b) == (C*)a);
    for (i = 0; i < 3; ++i) { WAS 'l', (long)(a + 0x6a + 6 * i), (long)(b + 0x6a + 6 * i)); WAS 'f', (long)(a + 0x6d + 6 * i), (long)(b + 0x6d + 6 * i)); } END; for (i = 0; i < 0x80; ++i) CHECK(a[i] == (i < 0x6a ? 0x1000 + i : 0x55555555) && b[i] == 0x1000 + i);
    if (g_bad) { printf("006b6180 FAIL\n"); return 1; }
    printf("006b6180_TEST PASS\n");
    return 0;
}
