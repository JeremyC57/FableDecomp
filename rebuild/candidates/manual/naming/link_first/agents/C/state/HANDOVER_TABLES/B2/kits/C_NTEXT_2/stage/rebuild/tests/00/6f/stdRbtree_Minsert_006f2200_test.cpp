// Behaviour test of 0x006F2200, run on the object of the row: a new node goes left or right of its parent as key, place and hint say, the key without a sign; the ends of the tree and the count follow; the tree is balanced after it
#define ROW "006f2200"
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
class CThingCreatureBase;
class CAttackingCombatantInfo;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> struct _Nonconst_traits; }
namespace std { template <class, class> struct _Rb_tree_iterator; }
namespace std { struct _Rb_tree_node_base; }
namespace std { template <class> class _Rb_global; }
namespace std { template<> class _Rb_tree<CThingCreatureBase *, std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *>, std::_Select1st<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> >, std::less<CThingCreatureBase *>, std::allocator<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> > > { private: std::_Rb_tree_iterator<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *>, std::_Nonconst_traits<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> > > _M_insert(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base * a1, std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> const & a2, std::_Rb_tree_node_base * a3);  friend int __cdecl ::main(); }; }
namespace std { template<> struct _Rb_tree_iterator<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *>, std::_Nonconst_traits<std::pair<CThingCreatureBase *const, CAttackingCombatantInfo *> > > {  public: void* Node; _Rb_tree_iterator(void* node) : Node(node) { } ~_Rb_tree_iterator() { } friend int __cdecl ::main(); }; }
namespace std { template<> class _Rb_global<bool> { public: static void __cdecl _Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1);  friend int __cdecl ::main(); }; }
void __cdecl std::_Rb_global<bool>::_Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1) { Did('b', (long)a0, (long)&a1); }
int main()
{
    g_read = g_did = 0;
    typedef std::pair<CThingCreatureBase* const, CAttackingCombatantInfo*> V; typedef std::_Rb_tree<CThingCreatureBase*, V, std::_Select1st<V>, std::less<CThingCreatureBase*>, std::allocator<V> > T; typedef std::_Rb_tree_node_base N; typedef std::_Rb_tree_iterator<V, std::_Nonconst_traits<V> > I; int c;
    //            parent key, new key, x, w, parent is: 0 the head, 1 first and last, 2 neither; left
    struct SCase { long Parent, Key; int X, W, Ends, Left; } cases[] = { { 0, 5, 0, 0, 0, 1 }, { 10, 5, 0, 0, 1, 1 }, { 10, 15, 0, 0, 1, 0 }, { 10, 10, 0, 0, 1, 0 }, { 10, 9, 0, 0, 2, 1 }, { 10, 11, 0, 0, 2, 0 }, { 10, 15, 1, 0, 2, 1 }, { 10, 5, 0, 1, 2, 0 }, { 10, 5, 1, 1, 1, 0 }, { 10, 0x90000000, 0, 0, 2, 0 } };
    for (c = 0; c < 10; ++c) {
        long head[4] = { 0x55, 0x51, 0x52, 0x53 }, parent[8], tree[3] = { (long)head, 7, 0x55 }, value[2] = { cases[c].Key, 0x66 + c }; memset(parent, 0x55, sizeof parent); parent[4] = cases[c].Parent; long* y = cases[c].Ends ? parent : head; if (cases[c].Ends == 1) head[2] = head[3] = (long)parent;
        { void* old = malloc(0x18); memset(old, 0x5a, 0x18); free(old); } FILL; I it = ((T*)tree)->_M_insert(cases[c].X ? (N*)0x40 : 0, (N*)y, *(const V*)value, cases[c].W ? (N*)0x41 : 0); long* n = (long*)it.Node;
        WAS 'b', (long)n, (long)(head + 1)); END; CHECK(n[4] == cases[c].Key && n[5] == 0x66 + c && n[1] == (long)y && n[2] == 0 && n[3] == 0 && tree[1] == 8 && tree[0] == (long)head && tree[2] == 0x55);
        if (!cases[c].Ends) CHECK(head[1] == (long)n && head[2] == (long)n && head[3] == (long)n); else { CHECK(parent[2] == (cases[c].Left ? (long)n : 0x55555555) && parent[3] == (cases[c].Left ? 0x55555555 : (long)n) && head[1] == 0x51);
            CHECK(head[2] == (cases[c].Ends == 2 ? 0x52 : cases[c].Left ? (long)n : (long)parent) && head[3] == (cases[c].Ends == 2 ? 0x53 : cases[c].Left ? (long)parent : (long)n)); } free(n);
    }
    if (g_bad) { printf("006f2200 FAIL\n"); return 1; }
    printf("006f2200_TEST PASS\n");
    return 0;
}
