// Behaviour test for 0x009F0E30, linked with the row object: std::map<CCharString, unsigned long>::erase(iterator) hands the node and the header's parent, left
// and right links to _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (a stub here), destroys the key of the node that comes back, frees that node, in this
// order, and takes one off the count.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include <stdio.h>

typedef std::map<CCharString, unsigned long> CMap;
typedef std::_Rb_tree_node<std::pair<CCharString const, unsigned long> > CNode;

static std::_Rb_tree_node_base g_header;
static unsigned char g_node[sizeof(CNode)], g_spare[sizeof(CNode)];   // plain memory: the key has no text
static unsigned char* g_back = 0;                               // what the stub hands back
static int g_order = 0, g_rebalance = 0, g_key = 0, g_free = 0, g_wrong = 0;

namespace std {
template <> void CMap::erase(CMap::iterator position);          // the row
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_Rebalance_for_erase(_Rb_tree_node_base* node, _Rb_tree_node_base*& root,
    _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost)
{
    g_rebalance = ++g_order;
    if ((void*)node != g_node || &root != &g_header._M_parent || &leftmost != &g_header._M_left || &rightmost != &g_header._M_right) ++g_wrong;
    return reinterpret_cast<_Rb_tree_node_base*>(g_back);
}
}
CCharString::~CCharString() { g_key = ++g_order; if ((void*)this != g_back + 0x10) ++g_wrong; }
extern "C" void __cdecl free(void* block)
{
    if (block == g_node || block == g_spare) { g_free = ++g_order; if (block != g_back) ++g_wrong; }
}

static bool Erase(unsigned char* back, unsigned long count)
{
    struct { std::_Rb_tree_node_base* Header; unsigned long Count; unsigned long Rest; } map = { &g_header, count, 0x5A5A5A5A };
    g_back = back; g_order = g_rebalance = g_key = g_free = g_wrong = 0;
    reinterpret_cast<CMap*>(&map)->erase(CMap::iterator(reinterpret_cast<CNode*>(g_node)));
    return g_wrong == 0 && g_rebalance == 1 && g_key == 2 && g_free == 3 && g_order == 3
        && map.Header == &g_header && map.Count == count - 1 && map.Rest == 0x5A5A5A5A;
}

int main()
{
    int bad = 0;
    if (!Erase(g_node, 2)) bad |= 1;
    if (!Erase(g_spare, 1)) bad |= 2;                           // the node that comes back is the one to destroy and free
    if (bad) { printf("009f0e30_TEST FAIL %d\n", bad); return 1; }
    printf("009f0e30_TEST PASS\n");
    return 0;
}
