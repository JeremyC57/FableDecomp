// Behaviour test of 0x005BEC40, run on the object of the row: type, number and price are kept; an item with data of its own gets a copy of them
#define ROW "005bec40"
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
static long g_block[9]; static void* g_memory;
namespace NInventory { class CItem; }
namespace NInventory { class CPerItemData; }
template <class> class CCountedPointer;
namespace NInventory { class CItem { public: CItem(long a0, long a1, NInventory::CPerItemData const * a2, long a3);  friend int __cdecl ::main(); }; }
namespace NInventory { class CPerItemData { public: CPerItemData(NInventory::CPerItemData const & a0);  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NInventory::CPerItemData> { public: void Reset(NInventory::CPerItemData * a0);  friend int __cdecl ::main(); };
void __cdecl operator delete(void * a0) { }
void CCountedPointer<NInventory::CPerItemData>::Reset(NInventory::CPerItemData * a0) { Did('r', (long)this, (long)a0); }
NInventory::CPerItemData::CPerItemData(NInventory::CPerItemData const & a0) { Did('c', (long)this, (long)&a0); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); return g_memory; }
int main()
{
    using namespace NInventory; long m[6]; const CPerItemData* data = (CPerItemData*)0x40; long self = (long)m; int i;
    for (i = 0; i < 3; ++i) {
        memset(m, 0x55, sizeof m); g_memory = i == 2 ? 0 : g_block; new (m) CItem(1, 2, i ? data : 0, 3); if (i) WAS 'n', 0x24); if (i == 1) WAS 'c', (long)g_block, 0x40); if (i) WAS 'r', self + 8, i == 1 ? (long)g_block : 0); END;
        CHECK(m[0] == 1 && m[1] == 2 && m[2] == 0 && m[3] == 0 && m[4] == 3 && m[5] == 0x55555555);
    }
    if (g_bad) { printf("005bec40 FAIL\n"); return 1; }
    printf("005bec40_TEST PASS\n");
    return 0;
}
