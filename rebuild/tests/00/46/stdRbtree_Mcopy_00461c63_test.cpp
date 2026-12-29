// Behaviour test of 0x00461C63, run on the object of the row: every node is made again with its key, its colour and new links; both sides are copied, the source stays as it is
#define ROW "00461c63"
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
static int Same(N* n, N* from, N* parent)               // the number of nodes, 0 and less when something differs
{
    if (!from) return n ? -100 : 0;
    if (!n || n == from || n->Parent != parent || n->Color != from->Color || n->Key != from->Key) return -100;
    return 1 + Same(n->Left, from->Left, n) + Same(n->Right, from->Right, n);
}
enum EWeaponClass { };
namespace std { template <class> struct _Identity; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Rb_tree_node; }
namespace std { template<> class _Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>, std::allocator<EWeaponClass> > { private: std::_Rb_tree_node<EWeaponClass> * _M_copy(std::_Rb_tree_node<EWeaponClass> * a0, std::_Rb_tree_node<EWeaponClass> * a1);  friend int __cdecl ::main(); }; }
int main()
{
    typedef std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>, std::allocator<EWeaponClass> > T; typedef std::_Rb_tree_node<EWeaponClass> Node; N top; memset(&top, 0, sizeof top); int side;
    for (int k = 0; k < 2; ++k) {
        Build(100 * k); a.Color = 0; c.Color = 0; f.Color = 0; b.Color = 7; Link(&g, &a, 0, 0, 12 + 100 * k); a.Right = &g; N* from[7] = { &a, &b, &c, &d, &e, &f, &g }; N was[7]; int i; for (i = 0; i < 7; ++i) was[i] = *from[i];
        N* n = (N*)((T*)g_tree)->_M_copy((Node*)&d, (Node*)&top); CHECK(Same(n, &d, &top) == 7); for (i = 0; i < 7; ++i) CHECK(!memcmp(&was[i], from[i], sizeof(N))); CHECK(top.Left == 0 && top.Right == 0);
        for (side = 0; side < 2; ++side) { Link(&d, &h, side ? 0 : &a, side ? &a : 0, 40); a.Right = 0; n = (N*)((T*)g_tree)->_M_copy((Node*)&d, (Node*)&top); CHECK(Same(n, &d, &top) == 2); }
    }
    if (g_bad) { printf("00461c63 FAIL\n"); return 1; }
    printf("00461c63_TEST PASS\n");
    return 0;
}
