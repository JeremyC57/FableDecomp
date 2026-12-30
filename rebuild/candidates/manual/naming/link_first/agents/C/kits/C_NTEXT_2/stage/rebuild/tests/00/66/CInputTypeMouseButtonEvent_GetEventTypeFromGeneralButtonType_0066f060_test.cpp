// Behaviour test of 0x0066F060, run on the object of the row: the event of every button for pressed, held and released; the four numbers between the buttons and everything outside give 0
#define ROW "0066f060"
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
class CInputTypeMouseButtonEvent;
enum EInputEventType { };
enum EInputButtonEventType { };
class CInputTypeMouseButtonEvent { private: EInputEventType GetEventTypeFromGeneralButtonType(EInputButtonEventType a0) const;  friend int __cdecl ::main(); };
int main()
{
    g_read = g_did = 0;
    static const long want[3][13] = { { 0, 4, 10, 7, 0, 0, 0, 0, 0x16, 0x17, 0x18, 0x19, 0x1a }, { 0, 5, 11, 8, 0, 0, 0, 0, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f }, { 0, 6, 12, 9, 0, 0, 0, 0, 0x20, 0x21, 0x22, 0x23, 0x24 } }; long event[3] = { 0x51, 0, 0x53 };
    for (int type = -1; type < 6; ++type) for (int button = -2; button < 16; ++button) { event[1] = button; CHECK(((const CInputTypeMouseButtonEvent*)event)->GetEventTypeFromGeneralButtonType((EInputButtonEventType)type) == (type >= 1 && type <= 3 && button >= 0 && button <= 12 ? want[type - 1][button] : 0)); }
    if (g_bad) { printf("0066f060 FAIL\n"); return 1; }
    printf("0066f060_TEST PASS\n");
    return 0;
}
