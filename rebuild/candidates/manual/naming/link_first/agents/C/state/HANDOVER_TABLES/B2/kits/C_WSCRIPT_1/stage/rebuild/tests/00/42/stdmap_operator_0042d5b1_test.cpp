// Behaviour test of 0x0042D5B1, run on the object of the row: a key that is there gives its value; any other key gets a default value at the place of the lower bound, and that value is the answer; the keys are unsigned
#define ROW "0042d5b1"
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

struct N { unsigned char Color; unsigned char Pad[3]; N* Parent; N* Left; N* Right; long Key; long Value[11]; };
static N h, a, b, c, d, e, f, g;                      // the header and the nodes 10 20 30 40 50 60; g is spare
static long g_tree[2];                                // the header pointer and the number of nodes
static void Link(N* n, N* parent, N* left, N* right, long key) { memset(n, 0, sizeof *n); n->Color = 1; n->Parent = parent; n->Left = left; n->Right = right; n->Key = key; }
static void Build(long bias)
{
    Link(&h, &d, &a, &f, 0x55555555); h.Color = 0; Link(&d, &h, &b, &f, 40 + bias); Link(&b, &d, &a, &c, 20 + bias); Link(&a, &b, 0, 0, 10 + bias);
    Link(&c, &b, 0, 0, 30 + bias); Link(&f, &d, &e, 0, 60 + bias); Link(&e, &f, 0, 0, 50 + bias); Link(&g, 0, 0, 0, 0); g_tree[0] = (long)&h; g_tree[1] = 6;
}
static void Empty() { Link(&h, 0, &h, &h, 0x55555555); h.Color = 0; g_tree[0] = (long)&h; g_tree[1] = 0; }
static N* g_bound; static long g_made, g_copy;
namespace NUISystem { class CUIState; }
namespace std { template <class> struct less; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class> class map; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { template <class> struct _Rb_tree_node; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > {  public: void* Node; _Rb_tree_iterator(void* node = 0) : Node(node) { } friend int __cdecl ::main(); }; }
namespace NUISystem { class CUIState { public: CUIState(NUISystem::CUIState const & a0); public: CUIState();  friend int __cdecl ::main(); }; }
namespace std { template<> class map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > { public: NUISystem::CUIState & operator[](unsigned long const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > { public: std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > insert_unique(std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > a0, std::pair<unsigned long const, NUISystem::CUIState> const & a1); private: std::_Rb_tree_node<std::pair<unsigned long const, NUISystem::CUIState> > * _M_lower_bound(unsigned long const & a0) const;  friend int __cdecl ::main(); }; }
NUISystem::CUIState::CUIState(NUISystem::CUIState const & a0) { g_copy = (long)this; Did('y', (long)this, (long)&a0); }
NUISystem::CUIState::CUIState() { g_made = (long)this; Did('k', (long)this); }
std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > >::insert_unique(std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > a0, std::pair<unsigned long const, NUISystem::CUIState> const & a1) { Did('u', (long)this, (long)a0.Node, (long)&a1, *(const long*)&a1); return std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > >(&g); }
std::_Rb_tree_node<std::pair<unsigned long const, NUISystem::CUIState> > * std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > >::_M_lower_bound(unsigned long const & a0) const { Did('l', (long)this, (long)&a0); return (std::_Rb_tree_node<std::pair<unsigned long const, NUISystem::CUIState> >*)g_bound; }
int main()
{
    typedef std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > M; static const long bias[2] = { 0, (long)0x80000000 - 45 }; int k;
    for (k = 0; k < 2; ++k) {
        Build(bias[k]); unsigned long key = 30 + bias[k]; g_bound = &c; CHECK((void*)&(*(M*)g_tree)[key] == c.Value); WAS 'l', (long)g_tree, (long)&key); END;
        N* const at[3] = { &a, &e, &h }; static const long ask[3] = { 5, 45, 65 };
        for (int i = 0; i < 3; ++i) {
            key = ask[i] + bias[k]; g_bound = at[i]; CHECK((void*)&(*(M*)g_tree)[key] == g.Value); WAS 'l', (long)g_tree, (long)&key); WAS 'k', g_made); WAS 'y', g_copy, g_made); WAS 'u', (long)g_tree, (long)at[i], g_copy - 4, (long)key); END; CHECK(g_made != 0 && g_copy != 0 && g_copy != g_made);
        }
    }
    if (g_bad) { printf("0042d5b1 FAIL\n"); return 1; }
    printf("0042d5b1_TEST PASS\n");
    return 0;
}
