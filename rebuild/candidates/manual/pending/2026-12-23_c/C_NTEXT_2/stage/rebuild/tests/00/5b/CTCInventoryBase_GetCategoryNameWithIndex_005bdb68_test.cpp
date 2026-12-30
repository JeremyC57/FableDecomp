// Behaviour test of 0x005BDB68, run on the object of the row: the name of the category at the index goes to the given name, the temporary is destroyed
#define ROW "005bdb68"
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
namespace NInventory { class CTCInventoryBase; }
class CWideString;
namespace NInventory { class CCategory; }
namespace NInventory { class CTCInventoryBase { public: void GetCategoryNameWithIndex(long a0, CWideString & a1) const;  friend int __cdecl ::main(); }; }
class CWideString { public: ~CWideString(); public: CWideString const & operator=(CWideString const & a0);  public: long v; CWideString(int value) : v(value) { } friend int __cdecl ::main(); };
namespace NInventory { class CCategory { public: CWideString GetCategoryName() const;  friend int __cdecl ::main(); }; }
CWideString::~CWideString() { Did('~', v); }
CWideString const & CWideString::operator=(CWideString const & a0) { Did('=', (long)this, a0.v); return *this; }
CWideString NInventory::CCategory::GetCategoryName() const { Did('n', (long)this); return CWideString(0x77); }
int main()
{
    g_read = g_did = 0;
    long c[4][11], ui[16], name = 0; ui[8] = (long)c; ui[9] = (long)(c + 4); FILL; ((const NInventory::CTCInventoryBase*)ui)->GetCategoryNameWithIndex(2, *(CWideString*)&name); WAS 'n', (long)c[2]); WAS '=', (long)&name, 0x77); WAS '~', 0x77); END;
    FILL; ((const NInventory::CTCInventoryBase*)ui)->GetCategoryNameWithIndex(0, *(CWideString*)&name); WAS 'n', (long)c[0]); WAS '=', (long)&name, 0x77); WAS '~', 0x77); END;
    if (g_bad) { printf("005bdb68 FAIL\n"); return 1; }
    printf("005bdb68_TEST PASS\n");
    return 0;
}
