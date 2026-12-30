// Behaviour test of 0x00594946, run on the object of the row: a value below the first one goes to the front, the others move up; any other goes on to the search from the end
#define ROW "00594946"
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
namespace std { template<> struct pair<long, CDefPointer<CContextSensitiveItemDef const> > {  public: long First; long* Second; pair() { ++g_live; } friend int __cdecl ::main(); }; }
class CContextSensitivePriorityCompare { public: bool operator()(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a1) const;  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2> void __fastcall __linear_insert(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a1, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a2, CContextSensitivePriorityCompare a3); }
namespace std { template <class A0, class A1, class A2> void __fastcall __unguarded_linear_insert(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a1, CContextSensitivePriorityCompare a2); }
namespace std { template<> void __fastcall __unguarded_linear_insert<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, std::pair<long, CDefPointer<CContextSensitiveItemDef const> >, CContextSensitivePriorityCompare>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > * a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > a1, CContextSensitivePriorityCompare a2) { Did('u', (long)a0, a1.First); } }
bool CContextSensitivePriorityCompare::operator()(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a0, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > const & a1) const { Did('<', a0.First, a1.First); return a0.First < a1.First; }
int main()
{
    typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > E; static CContextSensitivePriorityCompare cmp; E v[6]; int i; for (i = 0; i < 6; ++i) { static const long key[6] = { 5, 3, 9, 1, 7, 4 }; v[i].First = key[i]; v[i].Second = 0; }

    E x; x.Second = 0; x.First = 2; std::__linear_insert<E*, E, CContextSensitivePriorityCompare>(v, v + 4, x, cmp); WAS '<', 2, 5); END; CHECK(v[0].First == 2 && v[1].First == 5 && v[2].First == 3 && v[3].First == 9 && v[4].First == 1 && v[5].First == 4);
    CHECK(g_live == 7); x.First = 2; std::__linear_insert<E*, E, CContextSensitivePriorityCompare>(v, v + 4, x, cmp); WAS '<', 2, 2); WAS 'u', (long)(v + 4), 2); END; CHECK(v[0].First == 2 && v[1].First == 5 && g_live == 7);
    if (g_bad) { printf("00594946 FAIL\n"); return 1; }
    printf("00594946_TEST PASS\n");
    return 0;
}
