// Behaviour test of 0x006604D1, run on the object of the row: every value goes in at the end, as a copy
#define ROW "006604d1"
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
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
class CThingBuilding;
template <class> class CIntelligentPointer;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
template<> class CIntelligentPointer<CThingBuilding> { public: CIntelligentPointer(CIntelligentPointer<CThingBuilding> const & a0);  friend int __cdecl ::main(); };
namespace std { template<> class list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > > { public: void push_back(CIntelligentPointer<CThingBuilding> const & a0);  friend int __cdecl ::main(); }; }
CIntelligentPointer<CThingBuilding>::CIntelligentPointer(CIntelligentPointer<CThingBuilding> const & a0) { Did('c', (long)this, (long)&a0); ((long*)this)[0] = 7; }
int main()
{
    long head[4], self = (long)head; head[0] = head[1] = (long)head; long a[2] = { 0, 0x111 }, b[2] = { 0, 0x222 };
    (Dirty(), ((std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >*)&self))->push_back(*(CIntelligentPointer<CThingBuilding>*)a); long* first = (long*)head[0]; WAS 'c', (long)(first + 2), (long)a); END; CHECK(first != head && head[1] == (long)first && first[0] == (long)head && first[1] == (long)head && first[2] == 7);
    (Dirty(), ((std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >*)&self))->push_back(*(CIntelligentPointer<CThingBuilding>*)b); long* last = (long*)head[1]; WAS 'c', (long)(last + 2), (long)b); END; CHECK(last != first && first[0] == (long)last && last[1] == (long)first && last[0] == (long)head && head[0] == (long)first && last[2] == 7); free(first); free(last);
    if (g_bad) { printf("006604d1 FAIL\n"); return 1; }
    printf("LISTPUSH_006604d1_PASS\n");
    return 0;
}
