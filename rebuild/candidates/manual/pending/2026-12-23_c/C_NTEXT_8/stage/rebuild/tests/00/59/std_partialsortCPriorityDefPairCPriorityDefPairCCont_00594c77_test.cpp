// Behaviour test of 0x00594C77, run on the object of the row: a heap of the first part, every later value below its top is taken in from its place, then the first part is sorted; a value counts its definition
#define ROW "00594c77"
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
namespace std { template<> struct pair<long, CDefPointer<CContextSensitiveItemDef const> > {  public: long First; long* Second; friend int __cdecl ::main(); }; }
class CContextSensitivePriorityCompare { public: bool operator()(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a1) const;  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> void __fastcall __partial_sort(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a3, CContextSensitivePriorityCompare a4); }
namespace std { template <class A0, class A1> void __fastcall sort_heap(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2); }
namespace std { template<> void __fastcall sort_heap<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, CContextSensitivePriorityCompare>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2) { Did('s', (long)a0, (long)a1); } }
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __pop_heap(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a3, CContextSensitivePriorityCompare a4, int * a5); }
namespace std { template<> void __fastcall __pop_heap<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, std::pair<long, CDefPointer<CContextSensitiveItemDef const> >, CContextSensitivePriorityCompare, int>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a2, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a3, CContextSensitivePriorityCompare a4, int * a5) { Did('p', (long)a0, (long)a1, (long)a2, a3.First); CHECK(a5 == 0); } }
bool CContextSensitivePriorityCompare::operator()(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a1) const { Did('<', a0.First, a1.First); return a0.First < a1.First; }
namespace std { template <class A0, class A1> void __fastcall make_heap(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2); }
namespace std { template<> void __fastcall make_heap<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, CContextSensitivePriorityCompare>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, CContextSensitivePriorityCompare a2) { Did('m', (long)a0, (long)a1); } }
int main()
{
    typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > E; static CContextSensitivePriorityCompare cmp; long def[2] = { 0, 10 }, v[5][2] = { { 5, 0 }, { 4, 0 }, { 6, 0 }, { 3, (long)def }, { 5, 0 } }; E* f = (E*)v;
#define SORT std::__partial_sort<E*, E, CContextSensitivePriorityCompare>
    SORT(f, (E*)v[2], (E*)v[5], 0, cmp); WAS 'm', (long)v, (long)v[2]); WAS '<', 6, 5); WAS '<', 3, 5); WAS 'p', (long)v, (long)v[2], (long)v[3], 3); WAS '<', 5, 5); WAS 's', (long)v, (long)v[2]); END; CHECK(def[1] == 11);
    SORT(f, (E*)v[2], (E*)v[2], 0, cmp); WAS 'm', (long)v, (long)v[2]); WAS 's', (long)v, (long)v[2]); END;
    if (g_bad) { printf("00594c77 FAIL\n"); return 1; }
    printf("00594c77_TEST PASS\n");
    return 0;
}
