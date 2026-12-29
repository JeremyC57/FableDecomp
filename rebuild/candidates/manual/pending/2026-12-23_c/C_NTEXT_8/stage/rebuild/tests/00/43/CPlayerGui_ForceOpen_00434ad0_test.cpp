// Behaviour test of 0x00434AD0, run on the object of the row: the fade is set to closing, unlocked, both times to 0, nothing else is touched
#define ROW "00434ad0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class CDisplayEngine;
class CDisplayEngine { public: void PrepareForLoad();  friend int __cdecl ::main(); };
int main()
{
    unsigned char raw[0x200]; memset(raw, 0x55, sizeof raw); ((CDisplayEngine*)raw)->PrepareForLoad();
    for (unsigned i = 0; i < sizeof raw; ++i) { int want = i == 0xc8 ? 1 : i == 0xc9 || i == 0xd8 || i >= 0xf0 && i < 0xf8 ? 0 : 0x55; if (raw[i] != want) { CHECK(!"byte"); printf("+%x %x\n", i, raw[i]); } }
    if (g_bad) { printf("00434ad0 FAIL\n"); return 1; }
    printf("OK_0x00434ad0\n");
    return 0;
}
