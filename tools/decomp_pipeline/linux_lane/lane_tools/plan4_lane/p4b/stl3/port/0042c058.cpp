#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::pair<NUISystem::CComponent* const, NUISystem::CComponent*> CComponentPair;
typedef std::_Rb_tree<NUISystem::CComponent*, CComponentPair, std::_Select1st<CComponentPair>, std::less<NUISystem::CComponent*>,
                      std::allocator<CComponentPair> > CComponentMapTree;
template std::pair<CComponentMapTree::iterator, CComponentMapTree::iterator> CComponentMapTree::equal_range(NUISystem::CComponent* const&);
