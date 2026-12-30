// Behaviour test of 0x00686AA0, run on the object of the row: a save leaves out a component that does not want to be saved; in every other case the virtual function (slot 1) is called
#define ROW "00686aa0"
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
static bool g_wants;
static void __fastcall OnSerialise(void* self, int, void* context, bool saving) { Did('s', (long)self, (long)context, saving); }
static bool __fastcall Wants(void* self, int) { Did('?', (long)self); return g_wants; }
class CTCBase;
class CPersistContext;
class CTCBase { public: void Serialise(CPersistContext & a0, bool a1);  friend int __cdecl ::main(); };
int main()
{
    g_read = g_did = 0;
    long object[2], context[8]; void* table[24]; memset(table, 0, sizeof table); table[1] = (void*)OnSerialise; table[23] = (void*)Wants; object[0] = (long)table; memset(context, 0x55, sizeof context); CTCBase* c = (CTCBase*)object; int i, k;
    for (i = 0; i < 6; ++i) for (k = 0; k < 4; ++k) { context[6] = i; g_wants = k & 1; FILL; c->Serialise(*(CPersistContext*)context, (k & 2) != 0); if (i == 1 || i == 3) WAS '?', (long)object); if (i != 1 && i != 3 || k & 1) WAS 's', (long)object, (long)context, k >> 1); END; }
    if (g_bad) { printf("00686aa0 FAIL\n"); return 1; }
    printf("00686aa0_TEST PASS\n");
    return 0;
}
