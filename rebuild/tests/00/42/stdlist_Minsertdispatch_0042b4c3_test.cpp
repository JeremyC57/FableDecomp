// Behaviour test of 0x0042B4C3, run on the object of the row: the values from first up to last go in front of the place in their order, the source stays as it is
#define ROW "0042b4c3"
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

struct L { L* Next; L* Prev; long Value; };
static L* Ring() { L* n = (L*)malloc(sizeof(L)); n->Next = n->Prev = n; n->Value = 0x55555555; return n; }
static L* Add(L* ring, long value) { L* n = (L*)malloc(sizeof(L)); n->Value = value; n->Next = ring; n->Prev = ring->Prev; ring->Prev->Next = n; ring->Prev = n; return n; }
static bool Holds(L* ring, int count, long a = 0, long b = 0, long c = 0, long d = 0, long e = 0)    // these values in this order, both ways, and no more
{
    long v[5] = { a, b, c, d, e }; L* n = ring->Next; int i; for (i = 0; i < count; ++i, n = n->Next) if (n == ring || n->Value != v[i] || n->Next->Prev != n || n->Prev->Next != n) return false;
    return n == ring && ring->Value == 0x55555555;
}
namespace NUISystem { class CComponent; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _List_iterator; }
namespace std { template <class> struct _Const_traits; }
namespace std { struct __false_type; }
namespace std { template<> struct _List_iterator<NUISystem::CComponent *, std::_Nonconst_traits<NUISystem::CComponent *> > {  public: void* Node; _List_iterator(void* node) : Node(node) { } _List_iterator(const _List_iterator& other) : Node(other.Node) { } friend int __cdecl ::main(); }; }
namespace std { template<> struct _List_iterator<NUISystem::CComponent *, std::_Const_traits<NUISystem::CComponent *> > {  public: void* Node; _List_iterator(void* node) : Node(node) { } _List_iterator(const _List_iterator& other) : Node(other.Node) { } friend int __cdecl ::main(); }; }
namespace std { template<> class list<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > { public: template <class A0> void _M_insert_dispatch(std::_List_iterator<NUISystem::CComponent *, std::_Nonconst_traits<NUISystem::CComponent *> > a0, std::_List_iterator<NUISystem::CComponent *, std::_Const_traits<NUISystem::CComponent *> > a1, std::_List_iterator<NUISystem::CComponent *, std::_Const_traits<NUISystem::CComponent *> > a2, std::__false_type const & a3);  friend int __cdecl ::main(); }; }
int main()
{
    typedef NUISystem::CComponent* E; typedef std::_List_iterator<NUISystem::CComponent *, std::_Nonconst_traits<NUISystem::CComponent *> > I; typedef std::_List_iterator<NUISystem::CComponent *, std::_Const_traits<NUISystem::CComponent *> > CI; L* from = Ring(); L* first = Add(from, 0x101); Add(from, 0x102); L* last = Add(from, 0x103); L* ring = Ring(); Add(ring, 0x201); L* place = Add(ring, 0x202); long list[1] = { (long)ring };
#define PUT(at, a, b) ((std::list<E>*)list)->_M_insert_dispatch<CI>(I(at), CI(a), CI(b), *(const std::__false_type*)0)
    PUT(place, first, first); CHECK(Holds(ring, 2, 0x201, 0x202)); PUT(place, first, last); CHECK(Holds(ring, 4, 0x201, 0x101, 0x102, 0x202)); PUT(ring, last, from); CHECK(Holds(ring, 5, 0x201, 0x101, 0x102, 0x202, 0x103)); CHECK(Holds(from, 3, 0x101, 0x102, 0x103) && list[0] == (long)ring);
    if (g_bad) { printf("0042b4c3 FAIL\n"); return 1; }
    printf("0042b4c3_TEST PASS\n");
    return 0;
}
