// Behaviour test of 0x00658561, run on the object of the row: a task that is free is given to the thing, a taken one is not
#define ROW "00658561"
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
static unsigned char g_free;
static unsigned char __fastcall Free(void* self, int) { Did('?', (long)self); return g_free; }
static void __fastcall Give(void* self, int, long thing) { Did('g', (long)self, thing); }
class CTCVillage;
class CVillageTaskPickCrops;
class CThing;
class CTCVillage { public: bool SetCropTaskAsAcceptedByThing(CVillageTaskPickCrops & a0, CThing const & a1);  friend int __cdecl ::main(); };
int main()
{
    long task[2] = { 0, 0 }; static void* table[9]; table[4] = (void*)Free; table[8] = (void*)Give; task[0] = (long)table; CTCVillage* p = (CTCVillage*)0x70; CVillageTaskPickCrops& crop = *(CVillageTaskPickCrops*)task; const CThing& thing = *(const CThing*)0x1234;
    CHECK(!p->SetCropTaskAsAcceptedByThing(crop, thing)); WAS '?', (long)task); END; g_free = 1; CHECK(p->SetCropTaskAsAcceptedByThing(crop, thing)); WAS '?', (long)task); WAS 'g', (long)task, 0x1234); END;
    if (g_bad) { printf("00658561 FAIL\n"); return 1; }
    printf("00658561_TEST PASS\n");
    return 0;
}
