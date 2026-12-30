// Behaviour test of 0x00581D4E, run on the object of the row: the slot of the item, the first of two; -1 when it is not there or the list is empty
#define ROW "00581d4e"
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
class CTCInventory;
class CTCInventory { public: long GetContextSensitiveItemButtonIndex(long a0) const;  friend int __cdecl ::main(); };
int main()
{
    g_read = g_did = 0;
    static long ui[0x80]; long items[5] = { 7, 9, 7, 11, 13 }; ui[0x54] = 0x10; ui[0x55] = (long)items; ui[0x56] = (long)(items + 4); ui[0x57] = (long)(items + 5); CTCInventory* i = (CTCInventory*)ui;
    CHECK(i->GetContextSensitiveItemButtonIndex(7) == 0); CHECK(i->GetContextSensitiveItemButtonIndex(9) == 1); CHECK(i->GetContextSensitiveItemButtonIndex(11) == 3); CHECK(i->GetContextSensitiveItemButtonIndex(13) == -1);
    ui[0x56] = (long)items; CHECK(i->GetContextSensitiveItemButtonIndex(7) == -1);
    if (g_bad) { printf("00581d4e FAIL\n"); return 1; }
    printf("00581d4e_TEST PASS\n");
    return 0;
}
