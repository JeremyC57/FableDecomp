#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
typedef std::_Rb_tree<long, std::pair<const long, std::pair<long, long> >, std::_Select1st<std::pair<const long, std::pair<long, long> > >, std::less<long >, std::allocator<std::pair<const long, std::pair<long, long> > > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<const long, std::pair<long, long> >&, std::_Rb_tree_node_base*);
