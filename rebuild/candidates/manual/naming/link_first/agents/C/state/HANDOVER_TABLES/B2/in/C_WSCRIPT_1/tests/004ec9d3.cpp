// Behaviour test of 0x004EC9D3, run on the object of the row: a new key goes to its place below the right node, a key that is there gives its node; the order is that of the signed keys
#define ROW "004ec9d3"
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
enum EObjectAugmentationType { };
class CObjectAugmentationParticleSet;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { struct _Rb_tree_node_base; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > > {  public: void* Node; _Rb_tree_iterator(void* node = 0) : Node(node) { } friend int __cdecl ::main(); }; }
namespace std { template<> struct pair<std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > >, bool> {  public: std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > > first; bool second; pair(void* node, bool fresh) : first(node), second(fresh) { } friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Select1st<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > > { public: std::pair<std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > >, bool> insert_unique(std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> const & a0); private: std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > > std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Select1st<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > >::_M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> const & a2, std::_Rb_tree_node_base * a3) { Did('i', (long)this, (long)a0, (long)a1, (long)&a2); Did('w', (long)a3); return std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > >(&g); }
int main()
{
    typedef std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Select1st<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > > T; typedef std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> const V; static const long bias[3] = { 0, -45, -1000 }; long value[12]; memset(value, 0, sizeof value);
    struct SCase { long Key; N* X; N* Y; N* Found; }; static const SCase table[13] = { { 5, &a, &a, 0 }, { 10, 0, 0, &a }, { 15, 0, &a, 0 }, { 20, 0, 0, &b }, { 25, 0, &c, 0 }, { 30, 0, 0, &c }, { 35, 0, &c, 0 }, { 40, 0, 0, &d }, { 45, 0, &e, 0 }, { 50, 0, 0, &e }, { 55, 0, &e, 0 }, { 60, 0, 0, &f }, { 65, 0, &f, 0 } };
    for (int k = 0; k < 3; ++k) for (int i = 0; i < 13; ++i) {
        const SCase& q = table[i]; Build(bias[k]); value[0] = q.Key + bias[k]; std::pair<std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > >, bool> got = ((T*)g_tree)->insert_unique(*(const V*)value);
        if (q.Found) { END; CHECK(got.first.Node == q.Found && !got.second); } else { WAS 'i', (long)g_tree, (long)q.X, (long)q.Y, (long)value); WAS 'w', 0); END; CHECK(got.first.Node == &g && got.second); }
        CHECK(g_tree[0] == (long)&h && g_tree[1] == 6 && h.Left == &a && h.Right == &f && a.Right == 0 && f.Right == 0);
    }
    Empty(); value[0] = 7; std::pair<std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, std::_Nonconst_traits<std::pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > >, bool> got = ((T*)g_tree)->insert_unique(*(const V*)value); WAS 'i', (long)g_tree, (long)&h, (long)&h, (long)value); WAS 'w', 0); END; CHECK(got.first.Node == &g && got.second);
    if (g_bad) { printf("004ec9d3 FAIL\n"); return 1; }
    printf("004ec9d3_TEST PASS\n");
    return 0;
}
