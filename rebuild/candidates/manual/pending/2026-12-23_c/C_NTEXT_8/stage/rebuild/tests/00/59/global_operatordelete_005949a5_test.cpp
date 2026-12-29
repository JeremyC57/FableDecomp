// Behaviour test of 0x005949A5, run on the object of the row: first and last are handed on
#define ROW "005949a5"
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
class CContextSensitiveItemDef;
template <class> class CDefPointer;
namespace std { template <class, class> struct pair; }
class CContextSensitivePriorityCompare;
class CContextSensitivePriorityCompare { public: long v; };
namespace std { template <class A0, class A1> void __fastcall make_heap(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2); }
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __make_heap(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a3, int * a4); }
namespace std { template<> void __fastcall __make_heap<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, CContextSensitivePriorityCompare, std::pair<long, CDefPointer<CContextSensitiveItemDef const> >, int>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a3, int * a4) { Did('m', (long)a0, (long)a1, (long)a3, (long)a4); } }
int main()
{
    typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > E; static CContextSensitivePriorityCompare cmp; std::make_heap<E*, CContextSensitivePriorityCompare>((E*)0x10, (E*)0x20, cmp); WAS 'm', 0x10, 0x20); END;
    if (g_bad) { printf("005949a5 FAIL\n"); return 1; }
    printf("DELETE_FORWARD_OK\n");
    return 0;
}
