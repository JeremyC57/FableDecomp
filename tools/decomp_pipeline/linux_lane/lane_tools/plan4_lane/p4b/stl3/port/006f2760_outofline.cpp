#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
class CThingCreatureBase;
typedef std::pair<const unsigned __int64, CThingCreatureBase*> SCreatureByUID;
typedef std::_Rb_tree<unsigned __int64, SCreatureByUID, std::_Select1st<SCreatureByUID>, std::less<unsigned __int64>, std::allocator<SCreatureByUID> > CPortTree;
template std::pair<CPortTree::iterator, CPortTree::iterator> CPortTree::equal_range(const unsigned __int64&);
