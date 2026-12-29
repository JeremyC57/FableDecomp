// Links the row object: deque<pair<CCharString, long> >::_M_push_back_aux_v: a copy first, room in the map, a new block of 128 bytes, the element, the finish in the new block.
#include <stdio.h>
#include <string.h>
class CCharString { public: ~CCharString(); long Text; };
static int g_gone, g_copies, g_reserve; static const void *g_goneAt, *g_from[2], *g_to[2], *g_reserveAt; static unsigned int g_nodes;
CCharString::~CCharString() { ++g_gone; g_goneAt = this; }
namespace std {
template<class A, class B> struct pair { A first; B second; pair(const pair& other); };
template<class T> class allocator;
template<class T, class A> class deque { public: void Push(const T& t) { _M_push_back_aux_v(t); } protected: void _M_push_back_aux_v(const T& t); void _M_reserve_map_at_back(unsigned int nodes); };
}
typedef std::pair<CCharString, long> TPair;
typedef std::deque<TPair, std::allocator<TPair> > TDeque;
template<> TPair::pair(const TPair& other) { if (g_copies < 2) { g_from[g_copies] = &other; g_to[g_copies] = this; } ++g_copies; first.Text = other.first.Text + 1; second = other.second; }
template<> void TDeque::_M_reserve_map_at_back(unsigned int nodes) { ++g_reserve; g_reserveAt = this; g_nodes = nodes; if (g_copies != 1) g_nodes = 99; }
#define CHECK(x) if (!(x)) { printf("006569da_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long source[2] = { 40, 1234 }, block[32]; unsigned long* map[4] = { 0, block, 0, 0 };
    unsigned long words[12];
    for (int i = 0; i < 12; ++i) words[i] = 0x100 + i;
    memset(block, 0, sizeof block);
    words[4] = (unsigned long)&block[30]; words[5] = (unsigned long)block; words[6] = (unsigned long)&block[32]; words[7] = (unsigned long)&map[1];
    ((TDeque*)words)->Push(*(const TPair*)source);
    CHECK(g_copies == 2 && g_from[0] == source && g_from[1] == g_to[0] && g_to[1] == &block[30] && block[30] == 42 && block[31] == 1234)
    CHECK(g_reserve == 1 && g_reserveAt == words && g_nodes == 1 && g_gone == 1 && g_goneAt == g_to[0])
    CHECK(map[2] != 0 && words[4] == (unsigned long)map[2] && words[5] == (unsigned long)map[2] && words[6] == (unsigned long)(map[2] + 32) && words[7] == (unsigned long)&map[2])
    CHECK(words[0] == 0x100 && words[3] == 0x103 && words[8] == 0x108 && words[9] == 0x109)
    words[4] = 0; words[7] = (unsigned long)&map[1]; g_copies = 0;            // no place to construct in: only the copy is made
    ((TDeque*)words)->Push(*(const TPair*)source);
    CHECK(g_copies == 1 && g_gone == 2)
    printf("006569da_TEST PASS\n");
    return 0;
}
