// Behaviour test of 0x0056E5CA, run on the object of the row: the place goes up by one while it stays below the number
#define ROW "0056e5ca"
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
class CTCInventoryExperience;
namespace NInventory { class CTCInventoryBase; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CTCInventoryExperience { public: void IncrementStatIndicator();  friend int __cdecl ::main(); };
namespace NInventory { class CTCInventoryBase { public: virtual void ProcessInventoryInputDown(); public: void UpdateMenuDisplayList(std::vector<long, std::allocator<long> > & a0, long a1, long a2);  friend int __cdecl ::main(); }; }
void NInventory::CTCInventoryBase::ProcessInventoryInputDown() { }
void NInventory::CTCInventoryBase::UpdateMenuDisplayList(std::vector<long, std::allocator<long> > & a0, long a1, long a2) { }
int main()
{
    static long m[0x220 / 4]; CTCInventoryExperience* p = (CTCInventoryExperience*)m; long& pos = m[0x1bc / 4]; long& count = m[0x1c0 / 4]; count = 3;
    p->IncrementStatIndicator(); CHECK(pos == 1); p->IncrementStatIndicator(); CHECK(pos == 2); p->IncrementStatIndicator(); CHECK(pos == 2 && count == 3); count = 0; pos = -1; p->IncrementStatIndicator(); CHECK(pos == -1); pos = -2; p->IncrementStatIndicator(); CHECK(pos == -1);
    if (g_bad) { printf("0056e5ca FAIL\n"); return 1; }
    printf("0056e5ca_TEST PASS\n");
    return 0;
}
