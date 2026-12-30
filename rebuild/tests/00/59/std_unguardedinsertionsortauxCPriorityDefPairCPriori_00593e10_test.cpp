// Behaviour test of 0x00593E10, run on the object of the row: every element from the first on is handed to the search from its own place
#define ROW "00593e10"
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
namespace std { template <class A0, class A1, class A2> void __fastcall __unguarded_insertion_sort_aux(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a2, CContextSensitivePriorityCompare a3); }
namespace std { template <class A0, class A1, class A2> void __fastcall __unguarded_linear_insert(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a1, CContextSensitivePriorityCompare a2); }
namespace std { template<> void __fastcall __unguarded_linear_insert<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, std::pair<long, CDefPointer<CContextSensitiveItemDef const> >, CContextSensitivePriorityCompare>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a1, CContextSensitivePriorityCompare a2) { Did('u', (long)a0, a1.First); } }
int main()
{
    typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > E; static CContextSensitivePriorityCompare cmp; E v[6]; int i; for (i = 0; i < 6; ++i) { static const long key[6] = { 5, 3, 9, 1, 7, 4 }; v[i].First = key[i]; v[i].Second = 0; }
    static long item[3][2]; for (i = 0; i < 3; ++i) { item[i][1] = 1; v[i + 1].Second = item[i]; }
    std::__unguarded_insertion_sort_aux<E*, E, CContextSensitivePriorityCompare>(v, v, 0, cmp); END; std::__unguarded_insertion_sort_aux<E*, E, CContextSensitivePriorityCompare>(v + 1, v + 4, 0, cmp); WAS 'u', (long)(v + 1), 3); WAS 'u', (long)(v + 2), 9); WAS 'u', (long)(v + 3), 1); END; for (i = 0; i < 3; ++i) CHECK(item[i][1] == 2);   // each value handed over counts its item
    if (g_bad) { printf("00593e10 FAIL\n"); return 1; }
    printf("00593e10_TEST PASS\n");
    return 0;
}
