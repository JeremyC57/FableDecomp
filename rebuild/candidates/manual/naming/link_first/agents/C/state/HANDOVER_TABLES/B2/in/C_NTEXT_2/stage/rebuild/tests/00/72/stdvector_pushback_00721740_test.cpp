// Behaviour test of 0x00721740, run on the object of the row: a layer goes to the end and the end moves on by 0x18; a full vector hands the end, the value and one more place on to the growth
#define ROW "00721740"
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
extern "C" void __cdecl free(void* p) { Did('f', (long)p); }
class CTCHeroMorph;
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CCompositeBlendDesc;
class CTCHeroMorph { public: class CTextureLayer;  friend int __cdecl ::main(); };
namespace std { template<> class vector<std::pair<long, CTCHeroMorph::CTextureLayer>, std::allocator<std::pair<long, CTCHeroMorph::CTextureLayer> > > { public: void push_back(std::pair<long, CTCHeroMorph::CTextureLayer> const & a0);  friend int __cdecl ::main(); }; }
class CCompositeBlendDesc { public: CCompositeBlendDesc(CCompositeBlendDesc const & a0);  friend int __cdecl ::main(); };
CCompositeBlendDesc::CCompositeBlendDesc(CCompositeBlendDesc const & a0) { Did('c', (long)this, (long)&a0); memcpy(this, &a0, 16); }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<long, CTCHeroMorph::CTextureLayer> P; long store[3][6], v[4] = { (long)store, (long)store[1], (long)(store + 2), 0x55 }, value[6] = { 1, 2, 3, 4, 5, 6 }; memset(store, 0x55, sizeof store); FILL; ((std::vector<P>*)v)->push_back(*(const P*)value); WAS 'c', (long)(store[1] + 2), (long)(value + 2)); END;
    CHECK(!memcmp(store[1], value, 24) && v[0] == (long)store && v[1] == (long)store[2] && v[2] == (long)store[2] && store[2][0] == 0x55555555 && store[0][5] == 0x55555555); FILL; ((std::vector<P>*)v)->push_back(*(const P*)value);
    long* now = (long*)v[0]; WAS 'c', (long)(now + 14), (long)(value + 2)); WAS 'f', (long)store); END; CHECK(now != store[0] && v[1] == (long)(now + 18) && v[2] == (long)(now + 24) && !memcmp(now + 12, value, 24) && !memcmp(now + 6, value, 24) && now[0] == 0x55555555);
    long none[3] = { 0, 0, 1 }; FILL; ((std::vector<P>*)none)->push_back(*(const P*)value); END; CHECK(none[1] == 0x18);
    if (g_bad) { printf("00721740 FAIL\n"); return 1; }
    printf("00721740_TEST PASS\n");
    return 0;
}
