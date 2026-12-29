// Behaviour test of 0x00658E09, run on the object of the row: the free tasks are asked in their order until one says yes
#define ROW "00658e09"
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
static void* g_yes; static bool __fastcall Ask(void* self, int) { Did('?', (long)self); return self == g_yes; }
class CTCVillage;
class CTCVillage { public: bool IsThereACratePutDownTask() const;  friend int __cdecl ::main(); };
int main()
{
    static long m[0x70 / 4], head[3], n[3][3], task[3][7]; static void* table[5] = { 0, 0, 0, 0, (void*)Ask }; int i; m[0x60 / 4] = (long)head; head[0] = (long)head; CTCVillage* p = (CTCVillage*)m;
    CHECK(!p->IsThereACratePutDownTask()); END; for (i = 0; i < 3; ++i) { n[i][0] = i < 2 ? (long)n[i + 1] : (long)head; n[i][2] = (long)task[i]; task[i][0] = (long)table; } head[0] = (long)n[0];
    CHECK(!p->IsThereACratePutDownTask()); for (i = 0; i < 3; ++i) WAS '?', (long)task[i]); END; ((char*)task[0])[0x18] = 1; g_yes = task[1]; CHECK(p->IsThereACratePutDownTask()); WAS '?', (long)task[1]); END;
    ((char*)task[1])[0x18] = 1; CHECK(!p->IsThereACratePutDownTask()); WAS '?', (long)task[2]); END;
    if (g_bad) { printf("00658e09 FAIL\n"); return 1; }
    printf("00658e09_TEST PASS\n");
    return 0;
}
