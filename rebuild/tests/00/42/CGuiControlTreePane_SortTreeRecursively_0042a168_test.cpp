// Behaviour test for 0x0042A168 std::_List_base<long>::clear(), linked with the row's object: every node after the sentinel is freed once, in order,
// the next node being read before the free, and the sentinel is linked to itself.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { Node* next; Node* prev; long value; };
static void* g_freed[8]; static int g_frees = 0;
extern "C" void __cdecl free(void* block)
{
    if (g_frees < 8) g_freed[g_frees] = block;
    ++g_frees;
    if (block) ((Node*)block)->next = ((Node*)block)->prev = 0;       // the row may not read a node after its free
}
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: Node* _M_node; void clear(); };
}
int main()
{
    Node s, n[3];
    s.value = 77;
    s.next = &n[0]; n[0].next = &n[1]; n[1].next = &n[2]; n[2].next = &s;
    s.prev = &n[2]; n[2].prev = &n[1]; n[1].prev = &n[0]; n[0].prev = &s;
    std::_List_base<long, std::allocator<long> > list; list._M_node = &s;
    g_frees = 0; list.clear();
    int frees = g_frees;
    CHECK(frees == 3); CHECK(g_freed[0] == &n[0] && g_freed[1] == &n[1] && g_freed[2] == &n[2]);
    CHECK(list._M_node == &s && s.next == &s && s.prev == &s && s.value == 77);
    g_frees = 0; list.clear(); frees = g_frees;
    CHECK(frees == 0); CHECK(s.next == &s && s.prev == &s);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PASS_0042a168\n");
    return 0;
}
