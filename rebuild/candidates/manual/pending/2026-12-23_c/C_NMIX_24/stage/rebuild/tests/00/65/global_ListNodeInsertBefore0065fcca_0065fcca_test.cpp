// Behaviour test of 0x0065FCCA, run on the object of the row: the new node stands before the given one and comes back
#define ROW "0065fcca"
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
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _List_iterator; }
template<> class CIntelligentPointer<CThingBuilding> { public: CIntelligentPointer(CIntelligentPointer<CThingBuilding> const & a0);  friend int __cdecl ::main(); };
namespace std { template<> class list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > > { public: std::_List_iterator<CIntelligentPointer<CThingBuilding>, std::_Nonconst_traits<CIntelligentPointer<CThingBuilding> > > insert(std::_List_iterator<CIntelligentPointer<CThingBuilding>, std::_Nonconst_traits<CIntelligentPointer<CThingBuilding> > > a0, CIntelligentPointer<CThingBuilding> const & a1);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _List_iterator<CIntelligentPointer<CThingBuilding>, std::_Nonconst_traits<CIntelligentPointer<CThingBuilding> > > {  public: long* Node; _List_iterator(long* node) : Node(node) { } friend int __cdecl ::main(); }; }
CIntelligentPointer<CThingBuilding>::CIntelligentPointer(CIntelligentPointer<CThingBuilding> const & a0) { Did('c', (long)this, (long)&a0); ((long*)this)[0] = 7; }
int main()
{
    long head[4], self = (long)head; head[0] = head[1] = (long)head; typedef std::_List_iterator<CIntelligentPointer<CThingBuilding>, std::_Nonconst_traits<CIntelligentPointer<CThingBuilding> > > I;
    long* first = ((Dirty(), ((std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >*)&self))->insert(I(head), *(CIntelligentPointer<CThingBuilding>*)0x20)).Node; WAS 'c', (long)(first + 2), 0x20); END; CHECK(head[0] == (long)first && head[1] == (long)first && first[0] == (long)head && first[1] == (long)head);
    long* second = ((Dirty(), ((std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >*)&self))->insert(I(first), *(CIntelligentPointer<CThingBuilding>*)0x24)).Node; WAS 'c', (long)(second + 2), 0x24); END; CHECK(second != first && head[0] == (long)second && second[0] == (long)first && first[1] == (long)second && second[1] == (long)head && first[0] == (long)head); long* third = ((Dirty(), ((std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >*)&self))->insert(I(first), *(CIntelligentPointer<CThingBuilding>*)0x28)).Node;  WAS 'c', (long)(third + 2), 0x28); END; CHECK(third[0] == (long)first && third[1] == (long)second && second[0] == (long)third && first[1] == (long)third && head[0] == (long)second && head[1] == (long)first); free(third); free(first); free(second);
    if (g_bad) { printf("0065fcca FAIL\n"); return 1; }
    printf("LISTINSERT_0065fcca_PASS\n");
    return 0;
}
