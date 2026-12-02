#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#include "engine/EWeaponClass.h"
#include "stlport/fable_map.h"

#include <stdio.h>
#include <stdlib.h>

typedef std::_Rb_tree_node<EWeaponClass> Node;
typedef std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>,
                      std::less<EWeaponClass>, std::allocator<EWeaponClass> > WeaponTree;

// Unbalanced and balanced trees have the same lookup contract. Vary both shape
// and membership, with no insert/erase implementation participating in a case.
static void Build(std::_Rb_tree_node_base* header, Node (&nodes)[4], unsigned int mask, unsigned int order)
{
    header->_M_parent = 0;
    header->_M_left = header->_M_right = header;
    for (unsigned int step = 0; step < 4; ++step) {
        const unsigned int key = (step * ((order & 4) ? 3 : 1) + (order & 3)) % 4;
        if (!(mask & (1u << key))) continue;
        Node& node = nodes[key];
        node._M_value_field = static_cast<EWeaponClass>(key);
        node._M_left = node._M_right = 0;
        node._M_color = false;
        std::_Rb_tree_node_base* parent = header;
        std::_Rb_tree_node_base** link = &header->_M_parent;
        while (*link) {
            parent = *link;
            link = key < static_cast<Node*>(parent)->_M_value_field ? &parent->_M_left : &parent->_M_right;
        }
        node._M_parent = parent;
        *link = &node;
        if (header->_M_left == header || key < static_cast<Node*>(header->_M_left)->_M_value_field)
            header->_M_left = &node;
        if (header->_M_right == header || key > static_cast<Node*>(header->_M_right)->_M_value_field)
            header->_M_right = &node;
    }
}

int main()
{
    unsigned int cases = 0;
    Node nodes[4];
    std::less<EWeaponClass> compare;
    std::allocator<EWeaponClass> allocator;
    const WeaponTree tree(compare, allocator);
    std::_Rb_tree_node_base* header = tree.end()._M_node;

    for (unsigned int mask = 0; mask < 16; ++mask) {
        for (unsigned int order = 0; order < 8; ++order) {
            Build(header, nodes, mask, order);
            for (unsigned int key = 0; key < 4; ++key) {
                const EWeaponClass query = static_cast<EWeaponClass>(key);
                const bool present = (mask & (1u << key)) != 0;
                if (tree.find(query)._M_node != (present ? &nodes[key] : header)) return 1;

                ++cases;
            }
        }
    }
    header->_M_parent = 0;
    header->_M_left = header->_M_right = header;
    printf("00738bb0_TEST PASS (%u cases)\n", cases);
    return 0;
}
