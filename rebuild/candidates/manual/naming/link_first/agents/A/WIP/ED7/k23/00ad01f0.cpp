#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_SMINIMUM
#include "stlport/fable_map.h"
typedef std::pair<const unsigned long, float> TGroupWeight;
typedef std::_Rb_tree<unsigned long, TGroupWeight, std::_Select1st<TGroupWeight>, std::less<unsigned long>, std::allocator<TGroupWeight> > TGroupTree;
template std::_Rb_tree_node<TGroupWeight>* TGroupTree::_S_minimum(std::_Rb_tree_node<TGroupWeight>*);
