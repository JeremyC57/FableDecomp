// Leaf: ?GetPreferabilityCost@CNavSwitchableLeafNode@@UBEEXZ
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_RTTI_DECLS
#include "engine/CNavSwitchableLeafNode.h"


unsigned char CNavSwitchableLeafNode::GetPreferabilityCost() const
{ if(!Blocked) return PreferabilityCost; return (unsigned char)0xFF; }
