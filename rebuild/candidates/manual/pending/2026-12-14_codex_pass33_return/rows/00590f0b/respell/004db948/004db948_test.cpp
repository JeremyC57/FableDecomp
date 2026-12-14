#include <cassert>
#include <cstdio>
#define FABLE_TEST_TREE_BASE_DECL_PASS33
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

struct EmptyTreeStorage : Base {
    EmptyTreeStorage() : Base(Alloc()) {}
    const void* header() const { return _M_header._M_data; }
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
