// Behaviour test of 0x004D2A14, run on the object of the row: one object of 0x14 bytes is asked for and built on the thing; no memory gives 0
#define ROW "004d2a14"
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
static long* g_memory;
class CTCSimpleAppearanceMorph;
class CTCBase;
class CThing;
class CTCSimpleAppearanceMorph { public: static CTCBase * __fastcall Alloc(CThing & a0); public: CTCSimpleAppearanceMorph(CThing & a0);  friend int __cdecl ::main(); };
CTCSimpleAppearanceMorph::CTCSimpleAppearanceMorph(CThing & a0) { Did('c', (long)this, (long)&a0); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); return g_memory; }
int main()
{
    g_read = g_did = 0;
    static long memory[8]; g_memory = memory; CHECK((void*)CTCSimpleAppearanceMorph::Alloc(*(CThing*)0x44) == memory); WAS 'n', 0x14); WAS 'c', (long)memory, 0x44); END;
    g_memory = 0; CHECK(CTCSimpleAppearanceMorph::Alloc(*(CThing*)0x44) == 0); WAS 'n', 0x14); END;
    if (g_bad) { printf("004d2a14 FAIL\n"); return 1; }
    printf("004d2a14_TEST PASS\n");
    return 0;
}
