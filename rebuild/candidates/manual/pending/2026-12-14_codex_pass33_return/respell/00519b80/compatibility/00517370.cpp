// Leaf: ??4?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@@std@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString,C2DVector> RegionExitOffset;
typedef std::_Rb_tree<CCharString,RegionExitOffset,std::_Select1st<RegionExitOffset>,std::less<CCharString>,std::allocator<RegionExitOffset> > RegionExitTree;
template RegionExitTree& RegionExitTree::operator=(const RegionExitTree&);
