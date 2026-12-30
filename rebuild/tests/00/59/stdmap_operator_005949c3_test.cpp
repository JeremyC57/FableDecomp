// Behaviour test of 0x005949C3, run on the object of the row: the value of the key; an absent key is inserted with 0 at the place that the lower bound gave
#define ROW "005949c3"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
static long* g_bound; static long* g_made;
namespace NUISystem { class CComponent; }
namespace std { template <class> struct less; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class> class map; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { template <class> struct _Rb_tree_node; }
namespace std { template<> class map<long, NUISystem::CComponent *, std::less<long>, std::allocator<std::pair<long const, NUISystem::CComponent *> > > { public: NUISystem::CComponent *& operator[](long const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<long, std::pair<long const, NUISystem::CComponent *>, std::_Select1st<std::pair<long const, NUISystem::CComponent *> >, std::less<long>, std::allocator<std::pair<long const, NUISystem::CComponent *> > > { public: std::_Rb_tree_iterator<std::pair<long const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<long const, NUISystem::CComponent *> > > insert_unique(std::_Rb_tree_iterator<std::pair<long const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<long const, NUISystem::CComponent *> > > a0, std::pair<long const, NUISystem::CComponent *> const & a1); private: std::_Rb_tree_node<std::pair<long const, NUISystem::CComponent *> > * _M_lower_bound(long const & a0) const;  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<long const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<long const, NUISystem::CComponent *> > > {  public: void* Node; _Rb_tree_iterator(void* node) : Node(node) { } friend int __cdecl ::main(); }; }
std::_Rb_tree_iterator<std::pair<long const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<long const, NUISystem::CComponent *> > > std::_Rb_tree<long, std::pair<long const, NUISystem::CComponent *>, std::_Select1st<std::pair<long const, NUISystem::CComponent *> >, std::less<long>, std::allocator<std::pair<long const, NUISystem::CComponent *> > >::insert_unique(std::_Rb_tree_iterator<std::pair<long const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<long const, NUISystem::CComponent *> > > a0, std::pair<long const, NUISystem::CComponent *> const & a1) { Did('i', (long)a0.Node, ((const long*)&a1)[0], ((const long*)&a1)[1]); return std::_Rb_tree_iterator<std::pair<long const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<long const, NUISystem::CComponent *> > >(g_made); }
std::_Rb_tree_node<std::pair<long const, NUISystem::CComponent *> > * std::_Rb_tree<long, std::pair<long const, NUISystem::CComponent *>, std::_Select1st<std::pair<long const, NUISystem::CComponent *> >, std::less<long>, std::allocator<std::pair<long const, NUISystem::CComponent *> > >::_M_lower_bound(long const & a0) const { Did('l', (long)this, a0); return (std::_Rb_tree_node<std::pair<long const, NUISystem::CComponent *> >*)g_bound; }
int main()
{
    g_read = g_did = 0;
    typedef std::map<long, NUISystem::CComponent*, std::less<long>, std::allocator<std::pair<long const, NUISystem::CComponent*> > > M; long head[8], node[8], made[8]; long map[3] = { (long)head, 1, 0 }; node[4] = 40; node[5] = 0x777; g_bound = node; g_made = made; long key = 40;
    CHECK((void*)&(*(M*)map)[key] == node + 5); WAS 'l', (long)map, 40); END; key = 39; CHECK((void*)&(*(M*)map)[key] == made + 5); WAS 'l', (long)map, 39); WAS 'i', (long)node, 39, 0); END;
    key = -7; CHECK((void*)&(*(M*)map)[key] == made + 5); g_read = 2; END; key = 41; CHECK((void*)&(*(M*)map)[key] == node + 5); g_read = 1; END;   // a key above the found node cannot come: only the lower side is asked
    g_bound = head; head[4] = -100; key = 40; CHECK((void*)&(*(M*)map)[key] == made + 5); WAS 'l', (long)map, 40); WAS 'i', (long)head, 40, 0); END; CHECK(node[5] == 0x777);
    if (g_bad) { printf("005949c3 FAIL\n"); return 1; }
    printf("005949c3_TEST PASS\n");
    return 0;
}
