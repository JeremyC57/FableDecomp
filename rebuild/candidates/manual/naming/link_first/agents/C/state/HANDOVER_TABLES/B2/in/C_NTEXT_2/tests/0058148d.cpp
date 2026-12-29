// Behaviour test of 0x0058148D, run on the object of the row: the key goes out of the map at +0x18, then the speed is worked out again
#define ROW "0058148d"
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
class CTCHaste;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
class CTCHaste { public: void UnsetActionSpeedMultiplier(void * a0); private: void UpdateActionSpeedMultiplier();  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> >, std::less<void *>, std::allocator<std::pair<void *const, float> > > { public: unsigned int erase(void *const & a0);  friend int __cdecl ::main(); }; }
unsigned int std::_Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> >, std::less<void *>, std::allocator<std::pair<void *const, float> > >::erase(void *const & a0) { Did('e', (long)this, (long)a0); return 1; }
void CTCHaste::UpdateActionSpeedMultiplier() { Did('u', (long)this); }
int main()
{
    g_read = g_did = 0;
    FILL; ((CTCHaste*)0x1000)->UnsetActionSpeedMultiplier((void*)0x44); WAS 'e', 0x1018, 0x44); WAS 'u', 0x1000); END;
    if (g_bad) { printf("0058148d FAIL\n"); return 1; }
    printf("0058148d_TEST PASS\n");
    return 0;
}
