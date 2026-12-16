#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class C3DAnimation2;
#include "engine/CCountedPointer.h"
typedef std::_Rb_tree<unsigned long, std::pair<const unsigned long, CCountedPointer<C3DAnimation2> >, std::_Select1st<std::pair<const unsigned long, CCountedPointer<C3DAnimation2> > >, std::less<unsigned long >, std::allocator<std::pair<const unsigned long, CCountedPointer<C3DAnimation2> > > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<const unsigned long, CCountedPointer<C3DAnimation2> >&, std::_Rb_tree_node_base*);
