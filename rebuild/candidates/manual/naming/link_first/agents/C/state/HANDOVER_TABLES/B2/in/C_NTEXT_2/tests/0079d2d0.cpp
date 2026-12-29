// Behaviour test of 0x0079D2D0, run on the object of the row: the pause is no longer allowed; the haste component (0x8c) loses the factor of the spell and is updated, the carried things (0x46) are filtered again; each only with its component
#define ROW "0079d2d0"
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
class CTCBulletTime;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
class CTCHaste;
class CTCBulletTime { private: void FinalCleanup();  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> >, std::less<void *>, std::allocator<std::pair<void *const, float> > > { public: unsigned int erase(void *const & a0);  friend int __cdecl ::main(); }; }
class CTCHaste { private: void UpdateActionSpeedMultiplier();  friend int __cdecl ::main(); };
unsigned int std::_Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> >, std::less<void *>, std::allocator<std::pair<void *const, float> > >::erase(void *const & a0) { Did('e', (long)this, (long)a0); return 1; }
void CTCHaste::UpdateActionSpeedMultiplier() { Did('u', (long)this); }
int main()
{
    g_read = g_did = 0;
    static long hero[0x80]; long spell[0x18], carry[10], pairs[4][2] = { { 0x46, (long)carry }, { 0x8c, 0x8000 }, { 0x8d, 0x12 }, { 0, 0x13 } }; int k; for (k = 0; k < 4; ++k) {
        memset(spell, 0x55, sizeof spell); memset(carry, 0x55, sizeof carry); spell[1] = (long)hero; memset(hero, 0, sizeof hero); hero[0x11] = (long)pairs; hero[0x12] = (long)(pairs + 3); hero[12] = k & 1 ? 1 << 12 : ~(1 << 12); hero[10] = k & 2 ? 1 << 6 : ~(1 << 6);
        FILL; ((CTCBulletTime*)spell)->FinalCleanup(); if (k & 1) { WAS 'e', 0x8018, (long)spell); WAS 'u', 0x8000); } END; CHECK(spell[0x15] == 0x55555500 && spell[0x14] == 0x55555555 && spell[0x16] == 0x55555555); CHECK(carry[7] == (k & 2 ? 0x55555500 : 0x55555555) && carry[6] == 0x55555555 && carry[8] == 0x55555555); }
    pairs[0][0] = 0x47; pairs[1][0] = 0x8e; pairs[2][0] = 0x8f; pairs[3][1] = (long)carry; hero[12] = 0; hero[10] = 1 << 6; carry[7] = 1; hero[0x12] = (long)pairs; pairs[0][1] = (long)carry; FILL; ((CTCBulletTime*)spell)->FinalCleanup(); END; CHECK(carry[7] == 0); hero[0x12] = (long)(pairs + 1); hero[10] = 0; hero[12] = 1 << 12; pairs[1][1] = 0x9000; pairs[0][0] = 0x8d; FILL; ((CTCBulletTime*)spell)->FinalCleanup(); WAS 'e', 0x9018, (long)spell); WAS 'u', 0x9000); END;
    if (g_bad) { printf("0079d2d0 FAIL\n"); return 1; }
    printf("0079d2d0_TEST PASS\n");
    return 0;
}
