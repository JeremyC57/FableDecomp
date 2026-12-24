// Leaf: ?Map_EraseNode@MapEraseState@@QAEXK@Z
#pragma optimize("s",on)
#include <cstdlib>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY   // _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, declared only
#include "stlport/fable_map.h"

struct MapEraseState
{
    std::_Rb_tree_node_base* allocatorBase;
    long count;
    void Map_EraseNode(unsigned long node);
};


void MapEraseState::Map_EraseNode(unsigned long node)
{
    std::_Rb_tree_node_base* base = allocatorBase;
    void* memory = std::_Rb_global<bool>::_Rebalance_for_erase(reinterpret_cast<std::_Rb_tree_node_base*>(node), base->_M_parent, base->_M_left, base->_M_right);
    if (memory != 0)
        std::free(memory);
    --count;
}
