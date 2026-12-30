// Links the row's object: CGameScriptInterface::GetTimer looks the timer up in the map at +0x3C. Expected: its time, 0 for a number that the map does not have.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" long __fastcall Row(const void* self, int, long timer);
#pragma comment(linker, "/alternatename:@Row@12=?GetTimer@CGameScriptInterface@@UBEJJ@Z")
static long g_self[0x20], g_header[8], g_node[8]; static long g_key; static bool g_found;
namespace std {                                                       // the callee is a member template: its name is spelled by the compiler
template <class A, class B> struct pair; template <class T> struct _Select1st; template <class T> struct less; template <class T> class allocator; template <class V> struct _Const_traits;
template <class V, class Traits> struct _Rb_tree_iterator { void* Node; _Rb_tree_iterator(void* node) : Node(node) { } };
template <class K, class V, class Of, class Compare, class A> class _Rb_tree { public: template <class KT> _Rb_tree_iterator<V, _Const_traits<V> > find(const KT& key) const; };
template <class K, class V, class Of, class Compare, class A> template <class KT> _Rb_tree_iterator<V, _Const_traits<V> > _Rb_tree<K, V, Of, Compare, A>::find(const KT& key) const
{ CHECK((const void*)this == g_self + 0x3C / 4); g_key = key; return g_found ? g_node : g_header; }
typedef pair<const long, long> Pair; template _Rb_tree_iterator<Pair, _Const_traits<Pair> > _Rb_tree<long, Pair, _Select1st<Pair>, less<long>, allocator<Pair> >::find(const long&) const;
}
int main()
{
    long i; for (i = 0; i < 8; ++i) { g_header[i] = 1000 + i; g_node[i] = 2000 + i; } g_self[0x3C / 4] = (long)g_header; g_self[0x40 / 4] = (long)g_node;
    for (i = -3; i < 4; ++i) {
        g_found = true; g_node[5] = 77 * i; CHECK(Row(g_self, 0, i) == 77 * i); CHECK(g_key == i);
        g_found = false; CHECK(Row(g_self, 0, i + 9) == 0); CHECK(g_key == i + 9);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CGameScriptInterface_006e7710_TEST PASS\n");
    return 0;
}
