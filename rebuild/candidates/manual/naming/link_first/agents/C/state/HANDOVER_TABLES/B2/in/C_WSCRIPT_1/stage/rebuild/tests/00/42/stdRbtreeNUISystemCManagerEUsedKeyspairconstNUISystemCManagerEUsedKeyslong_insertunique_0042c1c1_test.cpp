// Behaviour test of 0x0042C1C1, run on the object of the row: a hint that brackets the new key puts it there, the key of the hint gives the hint, any other goes to the insert without a hint; the order is that of the signed keys
#define ROW "0042c1c1"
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
namespace NUISystem { class CManager; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { struct _Rb_tree_node_base; }
namespace NUISystem { class CManager { public: enum EUsedKeys { };  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > > {  public: void* Node; _Rb_tree_iterator(void* node = 0) : Node(node) { } friend int __cdecl ::main(); }; }
namespace std { template<> class pair<std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > >, bool> {  public: std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > > first; bool second; pair(void* node, bool fresh) : first(node), second(fresh) { } friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<NUISystem::CManager::EUsedKeys, std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Select1st<std::pair<NUISystem::CManager::EUsedKeys const, long> >, std::less<NUISystem::CManager::EUsedKeys>, std::allocator<std::pair<NUISystem::CManager::EUsedKeys const, long> > > { public: std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > > insert_unique(std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > > a0, std::pair<NUISystem::CManager::EUsedKeys const, long> const & a1); private: std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<NUISystem::CManager::EUsedKeys const, long> const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > > std::_Rb_tree<NUISystem::CManager::EUsedKeys, std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Select1st<std::pair<NUISystem::CManager::EUsedKeys const, long> >, std::less<NUISystem::CManager::EUsedKeys>, std::allocator<std::pair<NUISystem::CManager::EUsedKeys const, long> > >::_M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<NUISystem::CManager::EUsedKeys const, long> const & a2, std::_Rb_tree_node_base * a3) { Did('i', (long)this, (long)a0, (long)a1, (long)&a2); Did('w', (long)a3); return std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > >(&g); }
int main()
{
    typedef std::_Rb_tree<NUISystem::CManager::EUsedKeys, std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Select1st<std::pair<NUISystem::CManager::EUsedKeys const, long> >, std::less<NUISystem::CManager::EUsedKeys>, std::allocator<std::pair<NUISystem::CManager::EUsedKeys const, long> > > T; typedef std::pair<NUISystem::CManager::EUsedKeys const, long> const V; static const long bias[3] = { 0, -45, -31 }; long value[12]; memset(value, 0, sizeof value); int k, i;
    enum { PUT, SAME, SEARCH };  // put it at X, Y, W; the hint itself; the insert without a hint
    struct SCase { N* Hint; long Key; int What; N* X; N* Y; N* W; };
    static const SCase table[] = {
        { &a, 5, PUT, &a, &a, 0 }, { &a, 10, SAME }, { &a, 15, PUT, 0, &a, &a }, { &a, 20, SEARCH }, { &a, 25, SEARCH },
        { &h, 65, PUT, 0, &f, &h }, { &h, 60, SEARCH }, { &h, 5, SEARCH },
        { &d, 35, PUT, 0, &c, &c }, { &d, 45, PUT, &e, &e, 0 }, { &d, 40, SAME }, { &d, 30, SEARCH }, { &d, 50, SEARCH }, { &d, 5, SEARCH }, { &d, 65, SEARCH },
        { &e, 45, PUT, &e, &e, 0 }, { &e, 40, SEARCH }, { &c, 35, PUT, 0, &c, &c }, { &c, 40, SEARCH }, { &c, 25, PUT, &c, &c, 0 }, { &c, 20, SEARCH }, { &c, 30, SAME },
        { &b, 15, PUT, 0, &a, &a }, { &b, 25, PUT, &c, &c, 0 }, { &f, 55, PUT, 0, &e, &e }, { &f, 65, PUT, 0, &f, &f }, { &f, 60, SAME }, { &f, 50, SEARCH } };
#define ASK(node, key) value[0] = (key) + bias[k]; std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > > got = ((T*)g_tree)->insert_unique(std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long> > >(node), *(const V*)value)
    for (k = 0; k < 3; ++k) {
        for (i = 0; i < (int)(sizeof table / sizeof table[0]); ++i) {
            const SCase& q = table[i]; Build(bias[k]); ASK(q.Hint, q.Key); int had = g_bad;
            if (q.What == SAME) { END; CHECK(got.Node == q.Hint); }
            else if (q.What == SEARCH) { N* const there[13] = { 0, &a, 0, &b, 0, &c, 0, &d, 0, &e, 0, &f, 0 }; N* const below[13] = { &a, 0, &a, 0, &c, 0, &c, 0, &e, 0, &e, 0, &f }; int n = q.Key / 5 - 1;   // keys 5 to 65
                if (there[n]) { END; CHECK(got.Node == there[n]); } else { WAS 'i', (long)g_tree, (long)(n ? 0 : &a), (long)below[n], (long)value); WAS 'w', 0); END; CHECK(got.Node == &g); } }
            else { WAS 'i', (long)g_tree, (long)q.X, (long)q.Y, (long)value); WAS 'w', (long)q.W); END; CHECK(got.Node == &g); }
            if (g_bad != had) printf("bias %d case %d\n", k, i);
        }
        { Build(bias[k]); Link(&g, &a, 0, 0, 12 + bias[k]); a.Right = &g; ASK(&a, 11); WAS 'i', (long)g_tree, (long)&g, (long)&g, (long)value); WAS 'w', 0); END; CHECK(got.Node == &g); }
        { Build(bias[k]); Link(&g, &a, 0, 0, 12 + bias[k]); a.Right = &g; ASK(&g, 11); WAS 'i', (long)g_tree, (long)&g, (long)&g, (long)value); WAS 'w', 0); END; CHECK(got.Node == &g); }   // the node before the hint has a right side and no left one
        { Build(bias[k]); Link(&h, &d, &d, &d, 0x55555555); h.Color = 0; Link(&d, &h, 0, 0, 40 + bias[k]); g_tree[1] = 1; ASK(&d, 45); WAS 'i', (long)g_tree, 0, (long)&d, (long)value); WAS 'w', (long)&d); END; CHECK(got.Node == &g); }
        { Empty(); ASK(&h, 5); WAS 'i', (long)g_tree, (long)&h, (long)&h, (long)value); WAS 'w', 0); END; CHECK(got.Node == &g); }
    }
    if (g_bad) { printf("0042c1c1 FAIL\n"); return 1; }
    printf("0042c1c1_TEST PASS\n");
    return 0;
}
