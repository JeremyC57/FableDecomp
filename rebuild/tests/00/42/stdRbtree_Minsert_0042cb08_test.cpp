// Behaviour test of 0x0042CB08, run on the object of the row: the new node carries the value, hangs left or right of its parent, the ends of the tree follow it, the count goes up and the tree is balanced from it; the order is that of the unsigned keys
#define ROW "0042cb08"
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
namespace NUISystem { class CUIState; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { struct _Rb_tree_node_base; }
namespace std { template <class> class _Rb_global; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > {  public: void* Node; _Rb_tree_iterator(void* node = 0) : Node(node) { } friend int __cdecl ::main(); }; }
namespace NUISystem { class CUIState { public: CUIState(NUISystem::CUIState const & a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > { private: std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<unsigned long const, NUISystem::CUIState> const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_global<bool> { public: static void __cdecl _Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1);  friend int __cdecl ::main(); }; }
NUISystem::CUIState::CUIState(NUISystem::CUIState const & a0) { Did('k', (long)this, (long)&a0); ((long*)this)[-3] = ((long*)this)[-2] = 0x55555555; }
void __cdecl std::_Rb_global<bool>::_Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1) { Did('b', (long)a0, (long)&a1); }
int main()
{
    typedef std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > T; typedef std::pair<unsigned long const, NUISystem::CUIState> const V; static const long bias[2] = { 0, (long)0x80000000 - 28 }; long value[12]; int k, i; for (i = 0; i < 12; ++i) value[i] = 0x100 + i;
#define B(node) (std::_Rb_tree_node_base*)(node)
    struct SCase { N* X; N* Y; long Key; N* W; bool Left; N* First; N* Last; };    // First, Last: 0 = the new node
    static const SCase table[] = { { 0, &a, 5, 0, true, 0, &f }, { &a, &a, 99, 0, true, 0, &f }, { 0, &a, 15, 0, false, &a, &f }, { 0, &a, 5, &a, false, &a, &f }, { 0, &c, 25, 0, true, &a, &f }, { 0, &c, 30, 0, false, &a, &f }, { 0, &c, 31, 0, false, &a, &f },
        { &c, &c, 99, 0, true, &a, &f }, { 0, &f, 65, 0, false, &a, 0 }, { 0, &f, 5, &h, false, &a, 0 }, { 0, &e, 45, 0, true, &a, &f }, { 0, &e, 55, 0, false, &a, &f } };
    for (k = 0; k < 2; ++k) for (i = 0; i < (int)(sizeof table / sizeof table[0]); ++i) {
        const SCase& q = table[i]; Build(bias[k]); N* left = q.Y->Left; N* right = q.Y->Right; value[0] = q.Key + bias[k];
        N* n = (N*)((T*)g_tree)->_M_insert(B(q.X), B(q.Y), *(const V*)value, B(q.W)).Node; CHECK(n != 0);
        WAS 'k', (long)n->Value, (long)(value + 1)); WAS 'b', (long)n, (long)&h.Parent); END; CHECK((q.Left ? q.Y->Left : q.Y->Right) == n && (q.Left ? q.Y->Right == right : q.Y->Left == left)); CHECK(n->Parent == q.Y && n->Left == 0 && n->Right == 0);
        CHECK(n->Key == value[0]); CHECK(g_tree[1] == 7 && h.Parent == &d && h.Left == (q.First ? q.First : n) && h.Right == (q.Last ? q.Last : n));
    }
    Empty(); value[0] = 7; N* n = (N*)((T*)g_tree)->_M_insert(B(&h), B(&h), *(const V*)value, 0).Node; WAS 'k', (long)n->Value, (long)(value + 1)); WAS 'b', (long)n, (long)&h.Parent); END; CHECK(h.Parent == n && h.Left == n && h.Right == n && n->Parent == &h && n->Left == 0 && n->Right == 0 && g_tree[1] == 1);
    if (g_bad) { printf("0042cb08 FAIL\n"); return 1; }
    printf("0042cb08_TEST PASS\n");
    return 0;
}
