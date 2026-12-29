// Behaviour test of 0x0056EC8C, run on the object of the row: in the list of items the base handles it; at the indicators the place goes down, the list and the screen follow
#define ROW "0056ec8c"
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
static void __fastcall Slot29(void* self, int) { Did('v', (long)self); }
class CTCInventoryExperience;
namespace NInventory { class CTCInventoryBase; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CTCInventoryExperience { public: virtual void ProcessInventoryInputUp(); public: void DecrementStatIndicator();  friend int __cdecl ::main(); };
namespace NInventory { class CTCInventoryBase { public: virtual void ProcessInventoryInputUp(); public: void UpdateMenuDisplayList(std::vector<long, std::allocator<long> > & a0, long a1, long a2);  friend int __cdecl ::main(); }; }
void NInventory::CTCInventoryBase::ProcessInventoryInputUp() { Did('b', (long)this); }
void NInventory::CTCInventoryBase::UpdateMenuDisplayList(std::vector<long, std::allocator<long> > & a0, long a1, long a2) { Did('u', (long)this, (long)&a0, a1, a2); }
void CTCInventoryExperience::DecrementStatIndicator() { Did('d', (long)this); --((long*)this)[0x1bc / 4]; }
int main()
{
    static long m[0x220 / 4]; static void* table[64]; table[29] = (void*)Slot29; m[0] = (long)table; CTCInventoryExperience* p = (CTCInventoryExperience*)m; m[0x1bc / 4] = 2; m[0x1c0 / 4] = 3;
    p->CTCInventoryExperience::ProcessInventoryInputUp(); WAS 'b', (long)m); END; m[0x1c / 4] = 1; p->CTCInventoryExperience::ProcessInventoryInputUp(); WAS 'd', (long)m); WAS 'u', (long)m, (long)m + 0x208, 1, 3); WAS 'v', (long)m); END; m[0x1c / 4] = 2; p->CTCInventoryExperience::ProcessInventoryInputUp(); END;
    if (g_bad) { printf("0056ec8c FAIL\n"); return 1; }
    printf("0056ec8c_TEST PASS\n");
    return 0;
}
