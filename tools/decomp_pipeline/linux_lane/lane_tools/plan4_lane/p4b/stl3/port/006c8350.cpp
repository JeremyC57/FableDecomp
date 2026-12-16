#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
class COpinionDeed;
typedef std::pair<const long, COpinionDeed*> V;
typedef std::_Rb_tree<long, V, std::_Select1st<V>, std::less<long>, std::allocator<V> > CPortTree;
template std::pair<CPortTree::iterator, CPortTree::iterator> CPortTree::equal_range(const long&);
