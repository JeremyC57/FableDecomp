// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@2@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString,C2DVector> RegionExitOffset;
typedef std::_Rb_tree<CCharString,RegionExitOffset,std::_Select1st<RegionExitOffset>,std::less<CCharString>,std::allocator<RegionExitOffset> > RegionExitTree;
template void RegionExitTree::_M_erase(std::_Rb_tree_node<RegionExitOffset>*);
