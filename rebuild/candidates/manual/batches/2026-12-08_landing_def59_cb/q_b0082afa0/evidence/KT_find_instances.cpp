#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
typedef std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > CLongSetTree;
template CLongSetTree::const_iterator CLongSetTree::find<unsigned long>(const unsigned long&) const;
template CLongSetTree::const_iterator CLongSetTree::find<long>(const long&) const;
template CLongSetTree::const_iterator CLongSetTree::find<int>(const int&) const;
