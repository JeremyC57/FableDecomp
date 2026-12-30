// Behaviour test of 0x0056D130, run on the object of the row: the node with the number, or the head of the tree when there is none
#define ROW "0056d130"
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
namespace NUISystem { class CMenuEntry; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { template<> class _Rb_tree<long, std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Select1st<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > >, std::less<long>, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > { public: template <class A0> std::_Rb_tree_iterator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Nonconst_traits<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > find(long const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Nonconst_traits<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > {  public: long* Node; _Rb_tree_iterator(long* node) : Node(node) { } friend int __cdecl ::main(); }; }
int main()
{
    // nodes are {colour, parent, left, right, number}; 40 is the root
    static long head[4], n[6][8]; static const long key[6] = { 40, 20, 60, 10, 30, 50 }; for (int i = 0; i < 6; ++i) n[i][4] = key[i]; head[1] = (long)n[0]; n[0][1] = (long)head; n[0][2] = (long)n[1]; n[0][3] = (long)n[2]; n[1][1] = n[2][1] = (long)n[0]; n[1][2] = (long)n[3]; n[1][3] = (long)n[4]; n[3][1] = n[4][1] = (long)n[1]; n[2][2] = (long)n[5]; n[5][1] = (long)n[2]; head[2] = (long)n[3]; head[3] = (long)n[2]; long tree[3] = { (long)head, 6, 0 }; typedef std::_Rb_tree<long, std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >, std::_Select1st<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > >, std::less<long>, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > > > TTree;
    for (long k = 0; k < 75; k += 5) { long* want = head; for (int i = 0; i < 6; ++i) if (key[i] == k) want = n[i]; CHECK((Dirty(), ((TTree*)tree))->find<long>(k).Node == want); } long k = 40; n[0][4] = -40; head[1] = 0; CHECK((Dirty(), ((TTree*)tree))->find<long>(k).Node == head); head[1] = (long)n[3]; n[3][4] = -7; k = -7; CHECK((Dirty(), ((TTree*)tree))->find<long>(k).Node == n[3]); k = -8; CHECK((Dirty(), ((TTree*)tree))->find<long>(k).Node == head);
    if (g_bad) { printf("0056d130 FAIL\n"); return 1; }
    printf("0056d130_TEST PASS\n");
    return 0;
}
