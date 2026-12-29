// Behaviour test for 0x00450747, _M_erase of the map<long, CBlendedParticleEffectSet>'s tree, linked with the row object: it frees every node of the
// subtree exactly once, the right part of a node first, then the node, then on to the left; a null subtree frees nothing. `free` is a recorder here.
#include <cstdio>

static void* g_freed[16]; static int g_count = 0;
static bool g_on = false;                                           // the run-time library frees too, before and after
extern "C" void __cdecl free(void* p) { if (!g_on) return; if (g_count < 16) g_freed[g_count] = p; ++g_count; }

class CBlendedParticleEffectSet { public: long Particle1Index; float Particle1Value; long Particle2Index; float Particle2Value; };
class Probe;
namespace std {
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class T> struct _Select1st;
template <class T> struct less;
template <class T> class allocator;
struct _Rb_tree_node_base { bool _M_color; _Rb_tree_node_base* _M_parent; _Rb_tree_node_base* _M_left; _Rb_tree_node_base* _M_right; };
template <class T> struct _Rb_tree_node : _Rb_tree_node_base { char _M_value_field[sizeof(long) + sizeof(CBlendedParticleEffectSet)]; };
template <class K, class V, class KeyOfValue, class Compare, class A> class _Rb_tree {
    friend class ::Probe;
    void _M_erase(_Rb_tree_node<V>* x);                             // the row
    void* _M_header; unsigned int _M_node_count;
};
}
typedef std::pair<const long, CBlendedParticleEffectSet> Value;
typedef std::_Rb_tree<long, Value, std::_Select1st<Value>, std::less<long>, std::allocator<Value> > Tree;
typedef std::_Rb_tree_node<Value> Node;
class Probe { public: static void Erase(Tree& t, Node* x) { t._M_erase(x); } };

static void Link(Node& n, Node* left, Node* right) { n._M_color = true; n._M_parent = 0; n._M_left = left; n._M_right = right; }

int main()
{
    //        n[0]
    //    n[1]    n[2]
    //  n[3] n[4]     n[5]
    static Node n[7]; static Tree t;
    Link(n[0], &n[1], &n[2]); Link(n[1], &n[3], &n[4]); Link(n[2], 0, &n[5]); Link(n[3], 0, 0); Link(n[4], 0, 0); Link(n[5], 0, 0); Link(n[6], &n[0], 0);
    static const int order[6] = { 5, 2, 0, 4, 1, 3 };
    g_on = true;
    Probe::Erase(t, 0);
    bool ok = g_count == 0;
    Probe::Erase(t, &n[0]);
    ok = ok && g_count == 6;
    for (int i = 0; ok && i < 6; ++i) ok = g_freed[i] == &n[order[i]];
    g_on = false;
    printf(ok ? "LTextTreeWalkThrough_00450747_TEST PASS\n" : "00450747_TEST FAIL\n");
    return ok ? 0 : 1;
}
