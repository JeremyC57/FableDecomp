// Behaviour test of 0x00581A14, run on the object of the row: the mode goes on only when the item can be assigned, and always off
#define ROW "00581a14"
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
static bool g_can;
class CTCInventory;
namespace NInventory { class CTCInventoryBase; }
class CTCInventory { public: void SetQuickAccessAssign(bool a0);  friend int __cdecl ::main(); };
namespace NInventory { class CTCInventoryBase { protected: bool GetCanItemBeQuickAssigned();  friend int __cdecl ::main(); }; }
bool NInventory::CTCInventoryBase::GetCanItemBeQuickAssigned() { Did('g', (long)this); return g_can; }
int main()
{
    static char m[0x1d0]; CTCInventory* p = (CTCInventory*)m; m[0x1cd] = m[0x1cb] = 0x55; p->SetQuickAccessAssign(true); WAS 'g', (long)m); END; CHECK(m[0x1cc] == 0); g_can = true; p->SetQuickAccessAssign(true); WAS 'g', (long)m); END; CHECK(m[0x1cc] == 1);
    p->SetQuickAccessAssign(false); WAS 'g', (long)m); END; CHECK(m[0x1cc] == 0 && m[0x1cd] == 0x55 && m[0x1cb] == 0x55); m[0x1cc] = 1; g_can = false; p->SetQuickAccessAssign(true); CHECK(m[0x1cc] == 0);
    if (g_bad) { printf("00581a14 FAIL\n"); return 1; }
    printf("00581a14_TEST PASS\n");
    return 0;
}
