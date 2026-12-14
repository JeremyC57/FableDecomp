#include <cassert>
#include <cstdio>
#define FABLE_RETAIL_SPEECH_CTOR_DECL26
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

typedef std::pair<const long,long> Entry;
typedef std::allocator<Entry> Alloc;
typedef std::less<long> Order;
typedef std::_Rb_tree_base<Entry,Alloc> Base;
typedef std::_Rb_tree<long,Entry,std::_Select1st<Entry>,Order,Alloc> Tree;

// Only empty trees are constructed here. Their destructor must see an empty sentinel.
template<> inline void Tree::clear()
{
    assert(size() == 0);
    assert(begin()._M_node == end()._M_node);
}
struct EmptyTreeStorage : Tree {
    EmptyTreeStorage() : Tree(Order(), Alloc()) {}
    const void* header() const {
        const std::_Rb_tree_node<Entry>* node = _M_header._M_data;
        assert(node && !node->_M_color && !node->_M_parent);
        assert(node->_M_left == node && node->_M_right == node);
        assert(size() == 0);
        return node;
    }
};

int main()
{
    assert(sizeof(std::_Rb_tree_node<Entry>) == 24);
    for (unsigned i = 0; i < 8192; ++i) {
        EmptyTreeStorage first;
        assert(first.header());
        const void* original = first.header();
        {
            EmptyTreeStorage second;
            assert(second.header() && original != second.header());
        }
        assert(first.header() == original);
    }
    puts("8192 independent integer-map sentinel pairs PASS");
    return 0;
}
