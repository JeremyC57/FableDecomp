// Behaviour test of 0x00646D90, run on the object of the row: the word of the first entry of the list; the fixed answer in the mode 1 and for an empty list
#define ROW "00646d90"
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
namespace NPlayerGui { class CMultiStatBar; }
enum EStatUpdateType { };
namespace NPlayerGui { class CMultiStatBar { public: EStatUpdateType GetCurrentType() const;  friend int __cdecl ::main(); }; }
int main()
{
    g_read = g_did = 0;
    long bar[0x20], head[4], node[4] = { (long)head, 0x51, 0x1000, 0x2000 }; int i; for (i = 0; i < 0x20; ++i) bar[i] = 0x55; bar[0x1a] = (long)head; head[0] = (long)node; head[1] = 0x52; head[2] = 0x61; head[3] = 0x62; const NPlayerGui::CMultiStatBar* b = (const NPlayerGui::CMultiStatBar*)bar;
    for (i = -1; i < 4; ++i) { bar[0xa] = i; CHECK(b->GetCurrentType() == (i == 1 ? 6 : 0x1000)); } head[0] = (long)head; CHECK(b->GetCurrentType() == 6); bar[0xa] = 1; CHECK(b->GetCurrentType() == 6);
    if (g_bad) { printf("00646d90 FAIL\n"); return 1; }
    printf("00646d90_TEST PASS\n");
    return 0;
}
