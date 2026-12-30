// Behaviour test of 0x00581D2A, run on the object of the row: 1 for an item that does not fade, else the answer of its fade
#define ROW "00581d2a"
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
class CTCInventory;
class CFadeInFadeOutBase;
class CTCInventory { public: float GetContextSensitiveFadeAlpha(long a0) const;  friend int __cdecl ::main(); };
class CFadeInFadeOutBase { public: float GetFadeInOutAlpha() const;  friend int __cdecl ::main(); };
float CFadeInFadeOutBase::GetFadeInOutAlpha() const { Did('f', (long)this); return 0.25f; }
int main()
{
    static long m[0x164 / 4]; static char fades[3][0x1c]; m[0x160 / 4] = (long)fades; fades[2][0] = 1; fades[1][1] = 1; CTCInventory* p = (CTCInventory*)m;
    CHECK(p->GetContextSensitiveFadeAlpha(0) == 1.0f && p->GetContextSensitiveFadeAlpha(1) == 1.0f); END; CHECK(p->GetContextSensitiveFadeAlpha(2) == 0.25f); WAS 'f', (long)fades[2]); END;
    if (g_bad) { printf("00581d2a FAIL\n"); return 1; }
    printf("00581d2a_TEST PASS\n");
    return 0;
}
