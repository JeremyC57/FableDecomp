// Behaviour test of 0x005BF24A, run on the object of the row: one item goes; an emptied slot clears the selection and the highlight; the highlight moves on only when its slot is empty and the def does not select empty slots
#define ROW "005bf24a"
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
namespace NInventory { class CCategory; }
namespace NInventory { class CItem; }
namespace NInventory { class CCategory { public: void RemoveSelectedItem(); private: long GetNextOccupiedSlot(long a0) const;  friend int __cdecl ::main(); }; }
namespace NInventory { class CItem { public: void RemoveItem(long a0);  friend int __cdecl ::main(); }; }
long NInventory::CCategory::GetNextOccupiedSlot(long a0) const { Did('N', (long)this, a0); return 33; }
void NInventory::CItem::RemoveItem(long a0) { Did('R', (long)this, a0); ((long*)this)[1] -= a0; }
int main()
{
    g_read = g_did = 0;
    long items[6][5], c[12]; static long def[0x20]; memset(items, 0x55, sizeof items); memset(c, 0x55, sizeof c); int i; for (i = 0; i < 6; ++i) items[i][1] = 0; c[2] = (long)items; c[3] = (long)(items + 5); c[4] = (long)(items + 6); c[5] = (long)def; def[0] = (long)g_counted; def[1] = 1;
    NInventory::CCategory& x = *(NInventory::CCategory*)c;

    items[2][1] = 2; c[8] = 2; c[9] = 2; ((char*)def)[0x45] = 0; ((char*)def)[0x44] = ((char*)def)[0x46] = 1; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); END; CHECK(c[8] == 2 && c[9] == 2 && items[2][1] == 1 && def[1] == 1);
    FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); WAS 'N', (long)c, 0); END; CHECK(c[8] == -1 && c[9] == 33 && def[1] == 1);
    items[2][1] = 1; items[0][1] = 4; c[8] = 2; c[9] = 1; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); END; CHECK(c[8] == -1 && c[9] == 0);
    items[2][1] = 5; c[8] = 2; c[9] = 3; def[1] = 0; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); WAS 'r', (long)def); WAS 'N', (long)c, 3); END; CHECK(c[8] == 2 && c[9] == 33); c[9] = 3; def[1] = 1;
    ((char*)def)[0x45] = 1; ((char*)def)[0x44] = ((char*)def)[0x46] = 0; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); END; CHECK(c[9] == 3);
    if (g_bad) { printf("005bf24a FAIL\n"); return 1; }
    printf("005bf24a_TEST PASS\n");
    return 0;
}
