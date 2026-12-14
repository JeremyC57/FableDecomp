#define FABLE_TEST_WITH_TRADE_TREE
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#ifndef FABLE_TEST_WITH_TRADE_TREE
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#endif
#include "stlport/fable_map.h"

namespace std {
typedef pair<const long,long> Value;
typedef _Rb_tree<long,Value,_Select1st<Value>,less<long>,allocator<Value> > TradeTree;
template<> long& map<long,long>::operator[](long const&);
#ifndef FABLE_TEST_WITH_TRADE_TREE
template _Rb_tree_node_base* TradeTree::_M_lower_bound(long const&) const;
template TradeTree::iterator TradeTree::insert_unique(TradeTree::iterator, const Value&);
#else
template TradeTree::iterator TradeTree::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const Value&, _Rb_tree_node_base*);
template pair<TradeTree::iterator,bool> TradeTree::insert_unique(const Value&);
#endif
// The fixture needs ordinary search-tree insertion and traversal, with at most eight keys.
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* n, _Rb_tree_node_base*& root)
{
    assert(n && root);
    n->_M_color = true;
}
}

int main()
{
    const long key[8] = {0, LONG_MIN, LONG_MAX, -12, 7, -1, 1, 1234567};
    for (unsigned seed=0; seed<8192; ++seed) {
        std::map<long,long> values;
        long* seen[8] = {0};
        unsigned stride = 1 + 2*((seed >> 3) % 4);
        unsigned count = 1 + seed%8;
        for (unsigned i=0; i<count; ++i) {
            unsigned j = ((seed>>5) + stride*i) % 8;
            long& v = values[key[j]];
            assert(!v && values.size() == i+1);
            seen[j] = &v;
            v = long(seed)*17 + j - 37;
        }
        for (unsigned j=0; j<8; ++j) {
            if (!seen[j]) continue;
            long& ref = values[key[j]];
            assert(&ref == seen[j] && ref == long(seed)*17 + j - 37);
            ++ref;
            assert(values.size() == count && values[key[j]] == ref);
        }
    }
    puts("005b30bb_TEST PASS 8192 signed key sets, mutable references, insertion orders and repeated hits");
    return 0;
}
