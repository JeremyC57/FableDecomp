// Behaviour test of 0x00708540, run on the object of the row: the entries of 8 bytes go over into a new store for the asked number; no number and no range give no store
#define ROW "00708540"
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
extern "C" unsigned int __cdecl _msize(void*);
class CTCHeroAttachableAppearanceModifiers;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CTCHeroAttachableAppearanceModifiers { public: class CModifierEntry;  friend int __cdecl ::main(); };
namespace std { template<> class vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry, std::allocator<CTCHeroAttachableAppearanceModifiers::CModifierEntry> > { protected: template <class A0> CTCHeroAttachableAppearanceModifiers::CModifierEntry * _M_allocate_and_copy(unsigned int a0, CTCHeroAttachableAppearanceModifiers::CModifierEntry const * a1, CTCHeroAttachableAppearanceModifiers::CModifierEntry const * a2);  friend int __cdecl ::main(); }; }
int main()
{
    g_read = g_did = 0;
    typedef CTCHeroAttachableAppearanceModifiers::CModifierEntry E; long from[4][2] = { { 1, 2 }, { 3, 4 }, { 5, 6 }, { 7, 8 } }; long v[3]; std::vector<E>& x = *(std::vector<E>*)v; long* to = (long*)x._M_allocate_and_copy<const E*>(5, (const E*)from, (const E*)(from + 3)); CHECK(to && to != from[0] && !memcmp(to, from, 24)); CHECK(_msize(to) >= 40); free(to);
    CHECK(x._M_allocate_and_copy<const E*>(0, (const E*)from, (const E*)from) == 0); to = (long*)x._M_allocate_and_copy<const E*>(1, (const E*)(from + 3), (const E*)(from + 4)); CHECK(to[0] == 7 && to[1] == 8); free(to);
    if (g_bad) { printf("00708540 FAIL\n"); return 1; }
    printf("00708540_TEST PASS\n");
    return 0;
}
