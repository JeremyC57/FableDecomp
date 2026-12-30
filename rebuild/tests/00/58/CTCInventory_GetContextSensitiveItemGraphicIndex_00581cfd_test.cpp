// Behaviour test of 0x00581CFD, run on the object of the row: the bank index of the graphic of the item in the slot, 0 for an empty slot
#define ROW "00581cfd"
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
class CTCInventoryItem;
class CEngineGraphic;
class CTCInventory { public: long GetContextSensitiveItemGraphicIndex(long a0) const;  friend int __cdecl ::main(); };
class CTCInventoryItem { public: static CEngineGraphic __fastcall GetEngineGraphic(long a0);  friend int __cdecl ::main(); };
class CEngineGraphic {  public: char Bytes[14]; CEngineGraphic() { } CEngineGraphic(const CEngineGraphic& o) { memcpy(this, &o, sizeof o); } friend int __cdecl ::main(); };
CEngineGraphic __fastcall CTCInventoryItem::GetEngineGraphic(long a0) { Did('g', a0); CEngineGraphic g; memset(&g, 0x33, sizeof g); *(long*)g.Bytes = 0x700 + a0; return g; }
int main()
{
    g_read = g_did = 0;
    static long ui[0x80]; long items[4] = { 0, 55, -3, 1 }; ui[0x54] = 0x10; ui[0x55] = (long)items; ui[0x56] = (long)(items + 4); CTCInventory* i = (CTCInventory*)ui;
    CHECK(i->GetContextSensitiveItemGraphicIndex(0) == 0); CHECK(i->GetContextSensitiveItemGraphicIndex(2) == 0); END;
    CHECK(i->GetContextSensitiveItemGraphicIndex(1) == 0x700 + 55); WAS 'g', 55); END; CHECK(i->GetContextSensitiveItemGraphicIndex(3) == 0x701); WAS 'g', 1); END;
    if (g_bad) { printf("00581cfd FAIL\n"); return 1; }
    printf("00581cfd_TEST PASS\n");
    return 0;
}
