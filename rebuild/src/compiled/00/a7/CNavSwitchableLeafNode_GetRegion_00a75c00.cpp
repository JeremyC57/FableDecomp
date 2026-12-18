// Leaf: ?GetRegion@CNavSwitchableLeafNode@@UBEPBVCNavRegion@@XZ
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_SELFROWS_PL_A2_1
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_RTTI_DECLS
#include "engine/CNavSwitchableLeafNode.h"


class CNavRegion const * CNavSwitchableLeafNode::GetRegion() const
{ if(!Blocked) return (const CNavRegion*)PRegion; return 0; }
