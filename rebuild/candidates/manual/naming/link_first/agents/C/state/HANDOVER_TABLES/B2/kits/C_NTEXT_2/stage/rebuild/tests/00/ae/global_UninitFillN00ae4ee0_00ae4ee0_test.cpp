// Behaviour test of 0x00AE4EE0, run on the object of the row: 0 to 4 copies of an element of three words: every word arrives, what stands beside them and the element stay, the end of the new range comes back; a null place gets nothing
#define ROW "00ae4ee0"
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
class CParticleConstraintDebugLine;
namespace std { struct __false_type; }
namespace std { template <class A0, class A1, class A2> CParticleConstraintDebugLine * __fastcall __uninitialized_fill_n(CParticleConstraintDebugLine * a0, unsigned int a1, CParticleConstraintDebugLine const & a2, std::__false_type const & a3); }
int main()
{
    g_read = g_did = 0;
    typedef CParticleConstraintDebugLine E; const std::__false_type& tag = *(std::__false_type*)0; long value[3], to[6][3]; int count, i;
    for (count = 0; count < 5; ++count) {
        for (i = 0; i < 18; ++i) to[0][i] = 0x55; for (i = 0; i < 3; ++i) value[i] = 0x700 + i;
        FILL; E* end = std::__uninitialized_fill_n<E*, unsigned int, E>((E*)to[1], count, *(const E*)value, tag); CHECK(end == (E*)to[1 + count]);
        for (i = 0; i < 18; ++i) CHECK(to[0][i] == (i >= 3 && i < 3 + count * 3 ? 0x700 + i % 3 : 0x55)); for (i = 0; i < 3; ++i) CHECK(value[i] == 0x700 + i);
    }
    FILL; CHECK((std::__uninitialized_fill_n<E*, unsigned int, E>((E*)0, 1, *(const E*)value, tag) == (E*)12));
    if (g_bad) { printf("00ae4ee0 FAIL\n"); return 1; }
    printf("00ae4ee0_TEST PASS\n");
    return 0;
}
