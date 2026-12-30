// Behaviour test of 0x005BDAC5, run on the object of the row: the name of the thing when there is one, else the text of the def, else the empty name; a text number of 0 counts as none
#define ROW "005bdac5"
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
class CBaseObject; static CBaseObject* g_item;
static void* __fastcall Name(void* self, int, void* result, void* thing) { Did('n', (long)self, (long)thing); return result; }
namespace NInventory { class CCategory; }
class CWideString;
class CBaseIntelligentPointer;
class CBaseObject;
namespace NInventory { class CTCInventoryBase; }
namespace NInventory { class CCategory { public: CWideString GetCategoryName() const;  friend int __cdecl ::main(); }; }
class CWideString { public: CWideString(CWideString const & a0); public: static CWideString NullString;  public: CWideString() { } ~CWideString() { } friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
namespace NInventory { class CTCInventoryBase { public: CWideString GetInventoryText(long a0) const;  friend int __cdecl ::main(); }; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('g', (long)this); return g_item; }
CWideString::CWideString(CWideString const & a0) { Did('c', (long)&a0); }
CWideString CWideString::NullString;
CWideString NInventory::CTCInventoryBase::GetInventoryText(long a0) const { Did('t', (long)this, a0); return CWideString(); }
int main()
{
    g_read = g_did = 0;
    long c[12]; memset(c, 0x55, sizeof c); static long def[0x20]; c[5] = (long)def; def[0] = (long)g_counted; def[1] = 1; def[0x12] = 0x99; def[0x11] = def[0x13] = 0; static void* table[0x60]; table[0x4c] = (void*)Name; long inventory[2] = { (long)table, 0 }; c[6] = (long)inventory;
    NInventory::CCategory& x = *(NInventory::CCategory*)c; g_item = 0; x.GetCategoryName(); WAS 'g', (long)c); WAS 't', (long)inventory, 0x99); END; CHECK(def[1] == 1); def[1] = 0; FILL; x.GetCategoryName(); WAS 'g', (long)c); WAS 'r', (long)def); WAS 't', (long)inventory, 0x99); WAS 'r', (long)def); END;
    def[1] = 1; def[0x12] = 0; def[0x11] = def[0x13] = 5; FILL; x.GetCategoryName(); WAS 'g', (long)c); WAS 'c', (long)&CWideString::NullString); END; g_item = (CBaseObject*)0x44; FILL; x.GetCategoryName(); WAS 'g', (long)c); WAS 'g', (long)c); WAS 'n', (long)inventory, 0x44); END; CHECK(def[1] == 1);
    if (g_bad) { printf("005bdac5 FAIL\n"); return 1; }
    printf("005bdac5_TEST PASS\n");
    return 0;
}
