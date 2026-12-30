// Behaviour test of 0x00594706, run on the object of the row: a value for every parent, the last one first; nothing for less than two
#define ROW "00594706"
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
namespace std { template<> struct pair<long, CDefPointer<CContextSensitiveItemDef const> > {  public: long First; long* Second; pair() { } friend int __cdecl ::main(); }; }
class CContextSensitivePriorityCompare { public: long v; };
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __make_heap(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a3, int * a4); }
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __adjust_heap(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, int a1, int a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a3, CContextSensitivePriorityCompare a4); }
namespace std { template<> void __fastcall __adjust_heap<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, int, std::pair<long, CDefPointer<CContextSensitiveItemDef const> >, CContextSensitivePriorityCompare>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, int a1, int a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a3, CContextSensitivePriorityCompare a4) { Did('a', (long)a0, a1, a2, a3.First); } }
int main()
{
    typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > E; static CContextSensitivePriorityCompare cmp; E v[6]; int i; for (i = 0; i < 6; ++i) { static const long key[6] = { 5, 3, 9, 1, 7, 4 }; v[i].First = key[i]; v[i].Second = 0; }

#define MAKE std::__make_heap<E*, CContextSensitivePriorityCompare, E, int>
    MAKE(v, v, cmp, 0, 0); MAKE(v, v + 1, cmp, 0, 0); END; MAKE(v, v + 2, cmp, 0, 0); WAS 'a', (long)v, 0, 2, 5); END; MAKE(v, v + 5, cmp, 0, 0); WAS 'a', (long)v, 1, 5, 3); WAS 'a', (long)v, 0, 5, 5); END; MAKE(v, v + 4, cmp, 0, 0); WAS 'a', (long)v, 1, 4, 3); WAS 'a', (long)v, 0, 4, 5); END;
    if (g_bad) { printf("00594706 FAIL\n"); return 1; }
    printf("00594706_TEST PASS\n");
    return 0;
}
