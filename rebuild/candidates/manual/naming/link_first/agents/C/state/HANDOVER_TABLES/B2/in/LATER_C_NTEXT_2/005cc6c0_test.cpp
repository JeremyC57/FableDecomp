// Behaviour test of 0x005CC6C0, run on the object of the row: context, text and a copy of the value are handed on
#define ROW "005cc6c0"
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
template <class> class CPersistTraits;
class CPersistContext;
class CCharString;
class CPersistTraitsSLONG;
template<> class CPersistTraits<long> { public: void TransferOut(CPersistContext & a0, CCharString & a1, long const & a2);  friend int __cdecl ::main(); };
class CPersistTraitsSLONG { public: static void __fastcall TransferOut(CPersistContext & a0, CCharString & a1, long const & a2);  friend int __cdecl ::main(); };
void __fastcall CPersistTraitsSLONG::TransferOut(CPersistContext & a0, CCharString & a1, long const & a2) { Did('t', (long)&a0, (long)&a1, a2); }
int main()
{
    g_read = g_did = 0;
    long value = 0x1234; FILL; ((CPersistTraits<long>*)0x10)->TransferOut(*(CPersistContext*)0x20, *(CCharString*)0x30, value); WAS 't', 0x20, 0x30, 0x1234); END; CHECK(value == 0x1234); value = -5; FILL; ((CPersistTraits<long>*)0x10)->TransferOut(*(CPersistContext*)0x24, *(CCharString*)0x34, value); WAS 't', 0x24, 0x34, -5); END;
    if (g_bad) { printf("005cc6c0 FAIL\n"); return 1; }
    printf("005cc6c0_TEST PASS\n");
    return 0;
}
