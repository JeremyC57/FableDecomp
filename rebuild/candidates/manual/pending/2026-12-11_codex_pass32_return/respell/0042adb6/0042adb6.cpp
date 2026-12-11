#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#include "stlport/fable_map.h"
#pragma optimize("s",on)
#include <cstdlib>

struct MapEraseState
{
    std::_Rb_tree_node_base* allocatorBase;
    long count;
    void BinarySearchTree_EraseNode(unsigned long node);
};



void MapEraseState::BinarySearchTree_EraseNode(unsigned long node)
{
    std::_Rb_tree_node_base* base = allocatorBase;
    void* memory = std::_Rb_global<bool>::_Rebalance_for_erase(reinterpret_cast<std::_Rb_tree_node_base*>(node), base->_M_parent, base->_M_left, base->_M_right);
    if (memory != 0)
        std::free(memory);
    --count;
}