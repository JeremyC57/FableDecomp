// Behaviour test for 0x00579300, linked with the row object: erase(iterator) of the tree of std::map<EHeroTrainableStatType, NUISystem::CComponent*>.
// It hands the node and the header's parent, left and right links to _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (a stub here), frees the node
// that comes back, once and after the call, frees nothing for a null node, and takes one off the count.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
namespace NUISystem { class CComponent; }
#include <stdio.h>

typedef std::pair<EHeroTrainableStatType const, NUISystem::CComponent*> CValue;
typedef std::_Rb_tree<EHeroTrainableStatType, CValue, std::_Select1st<CValue>, std::less<EHeroTrainableStatType>, std::allocator<CValue> > CTree;
typedef std::_Rb_tree_node<CValue> CNode;

static CNode g_header, g_node, g_spare;
static std::_Rb_tree_node_base* g_back = 0;                     // what the stub hands back
static int g_order = 0, g_rebalance = 0, g_free = 0, g_wrong = 0;
static void* g_freed = 0;

namespace std {
template <> void CTree::erase(CTree::iterator position);        // the row
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_Rebalance_for_erase(_Rb_tree_node_base* node, _Rb_tree_node_base*& root,
    _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost)
{
    g_rebalance = ++g_order;
    if (node != &g_node || &root != &g_header._M_parent || &leftmost != &g_header._M_left || &rightmost != &g_header._M_right) ++g_wrong;
    return g_back;
}
}
extern "C" void __cdecl free(void* block)
{
    if (block == &g_node || block == &g_spare) { g_free = ++g_order; g_freed = block; }
}

static bool Erase(std::_Rb_tree_node_base* back, unsigned long count)
{
    struct { CNode* Header; unsigned long Count; unsigned long Rest; } tree = { &g_header, count, 0x5A5A5A5A };
    g_back = back; g_order = g_rebalance = g_free = g_wrong = 0; g_freed = 0;
    reinterpret_cast<CTree*>(&tree)->erase(CTree::iterator(&g_node));
    return g_wrong == 0 && g_rebalance == 1 && g_freed == back && g_free == (back ? 2 : 0) && g_order == (back ? 2 : 1)
        && tree.Header == &g_header && tree.Count == count - 1 && tree.Rest == 0x5A5A5A5A;
}

int main()
{
    int bad = 0;
    if (!Erase(&g_node, 3)) bad |= 1;
    if (!Erase(&g_spare, 1)) bad |= 2;                          // the node that comes back is the one to free
    if (!Erase(0, 7)) bad |= 4;
    if (bad) { printf("00579300_TEST FAIL %d\n", bad); return 1; }
    printf("MAP_ERASE_FAMILY_PASS\n");
    return 0;
}
