#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString,C2DVector> RegionExitOffset;
typedef std::_Rb_tree<CCharString,RegionExitOffset,std::_Select1st<RegionExitOffset>,std::less<CCharString>,std::allocator<RegionExitOffset> > RegionExitTree;
typedef std::_Rb_tree_node<RegionExitOffset> ExitNode;
template ExitNode* RegionExitTree::_M_copy(ExitNode*, ExitNode*);
