// Behaviour test of 0x005BC277, run on the object of the row: the morph set at +0x0c is destroyed first, the memory is freed for bit 0 of the flag only, the place comes back
#define ROW "005bc277"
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
namespace NGraphicAppearance { class CMeshInfo; }
class CEngineTextureMorphSet;
namespace std { template <class, class> class pair; }
class CEngineTextureMorph;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template<> class pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> { public: ~pair();  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<CEngineTextureMorph, std::allocator<CEngineTextureMorph> > { public: ~vector();  friend int __cdecl ::main(); }; }
std::vector<CEngineTextureMorph, std::allocator<CEngineTextureMorph> >::~vector() { Did('v', (long)this); }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
static void Kill(std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>* p) { delete p; }
typedef void* (__fastcall* TDelete)(void*, int, unsigned);
static TDelete Address() { unsigned char* b = (unsigned char*)Kill; if (*b == 0xe9) b += 5 + *(long*)(b + 1); while (b[0] != 0x6a || b[1] != 1) ++b; while (*b != 0xe8) ++b; return (TDelete)(b + 5 + *(long*)(b + 1)); }
int main()
{
    g_read = g_did = 0;
    long p[8]; TDelete row = Address(); CHECK(row(p, 0, 0) == p); WAS 'v', (long)(p + 3)); END; CHECK(row(p, 0, 1) == p); WAS 'v', (long)(p + 3)); WAS 'd', (long)p); END; CHECK(row(p, 0, 2) == p); WAS 'v', (long)(p + 3)); END; CHECK(row(p, 0, 3) == p); WAS 'v', (long)(p + 3)); WAS 'd', (long)p); END;
    if (g_bad) { printf("005bc277 FAIL\n"); return 1; }
    printf("005bc277_TEST PASS\n");
    return 0;
}
