// Behaviour test of 0x0062F6D0, run on the object of the row: the copy shares the object and counts one more; an empty one is copied without a count; no place, no copy
#define ROW "0062f6d0"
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
class CCombatActionBase;
template <class> class CCountedPointer;
class CCombatActionBase { public: class CStrikeEvent;  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1> void __fastcall _Construct(CCountedPointer<CCombatActionBase::CStrikeEvent> * a0, CCountedPointer<CCombatActionBase::CStrikeEvent> const & a1); }
int main()
{
    g_read = g_did = 0;
    typedef CCountedPointer<CCombatActionBase::CStrikeEvent> P; long count = 3, from[2] = { 0x44, (long)&count }, to[3] = { 0x51, 0x52, 0x53 }; FILL; std::_Construct<P, P>((P*)to, *(const P*)from); CHECK(to[0] == 0x44 && to[1] == (long)&count && to[2] == 0x53 && count == 4 && from[1] == (long)&count);
    from[0] = 0x48; from[1] = 0; FILL; std::_Construct<P, P>((P*)to, *(const P*)from); CHECK(to[0] == 0x48 && to[1] == 0 && count == 4); from[1] = (long)&count; FILL; std::_Construct<P, P>((P*)0, *(const P*)from); CHECK(count == 4);
    if (g_bad) { printf("0062f6d0 FAIL\n"); return 1; }
    printf("CP_62f6d0_OK\n");
    return 0;
}
