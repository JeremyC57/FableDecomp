// Behaviour test of 0x005BC29E, run on the object of the row: the morph set of every pair of 0x18 bytes is destroyed, first to last; nothing is freed; an empty range does nothing
#define ROW "005bc29e"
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
namespace std { template <class, class> struct pair; }
namespace std { struct __false_type; }
class CEngineTextureMorph;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template<> class vector<CEngineTextureMorph, std::allocator<CEngineTextureMorph> > { public: ~vector();  friend int __cdecl ::main(); }; }
namespace std { template <class A0> void __fastcall __destroy_aux(std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> * a0, std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> * a1, std::__false_type const & a2); }
std::vector<CEngineTextureMorph, std::allocator<CEngineTextureMorph> >::~vector() { Did('v', (long)this); }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> E; const std::__false_type& tag = *(std::__false_type*)0; long v[4][6]; memset(v, 0, sizeof v); FILL; std::__destroy_aux<E*>((E*)v, (E*)v, tag); END; FILL; std::__destroy_aux<E*>((E*)v, (E*)(v + 3), tag); for (int i = 0; i < 3; ++i) WAS 'v', (long)(v[i] + 3)); END;
    if (g_bad) { printf("005bc29e FAIL\n"); return 1; }
    printf("005bc29e_TEST PASS\n");
    return 0;
}
