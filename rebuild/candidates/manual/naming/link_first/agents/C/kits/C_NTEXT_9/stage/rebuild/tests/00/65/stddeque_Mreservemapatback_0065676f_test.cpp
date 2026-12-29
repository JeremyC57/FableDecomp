// Links the row object: deque<pair<CCharString, long> >::_M_reserve_map_at_back: the map grows when fewer than n + 1 places are left behind the finish node.
#include <stdio.h>
#include <string.h>
class CCharString;
namespace std {
template<class A, class B> struct pair;
template<class T> class allocator;
template<class T, class A> class deque {
public:
    void Reserve(unsigned int nodes) { _M_reserve_map_at_back(nodes); }
protected:
    void _M_reserve_map_at_back(unsigned int nodes);
    void _M_reallocate_map(unsigned int nodes, bool front);
};
}
typedef std::deque<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > > TDeque;
static int g_calls; static const void* g_this; static unsigned int g_nodes; static int g_front;
template<> void TDeque::_M_reallocate_map(unsigned int nodes, bool front) { ++g_calls; g_this = this; g_nodes = nodes; g_front = front; }
#define CHECK(x) if (!(x)) { printf("0065676f_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    void* map[8]; unsigned long words[12];
    for (int i = 0; i < 12; ++i) words[i] = 0x100 + i;
    words[8] = (unsigned long)map; words[9] = 8;
    TDeque* deque = (TDeque*)words;
    words[7] = (unsigned long)&map[3]; deque->Reserve(1); CHECK(g_calls == 0)
    deque->Reserve(4); CHECK(g_calls == 0)
    deque->Reserve(5); CHECK(g_calls == 1 && g_this == deque && g_nodes == 5 && g_front == 0)
    words[7] = (unsigned long)&map[7]; deque->Reserve(1); CHECK(g_calls == 2 && g_nodes == 1 && g_front == 0)
    deque->Reserve(0); CHECK(g_calls == 2)
    printf("0065676f_TEST PASS\n");
    return 0;
}
