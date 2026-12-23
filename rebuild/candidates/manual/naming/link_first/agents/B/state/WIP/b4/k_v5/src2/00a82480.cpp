// Leaf: ?_M_insert_overflow@?$vector@U?$pair@_KPAVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@_KPAVCANavQuadTreeNode@@@std@@@2@@std@@IAEXPAU?$pair@_KPAVCANavQuadTreeNode@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CANavQuadTreeNode.h"
template void std::vector<std::pair<unsigned __int64, CANavQuadTreeNode *>, std::allocator<std::pair<unsigned __int64, CANavQuadTreeNode *> > >::_M_insert_overflow(std::pair<unsigned __int64, CANavQuadTreeNode *> *, std::pair<unsigned __int64, CANavQuadTreeNode *> const &, std::__false_type const &, unsigned int, bool);
