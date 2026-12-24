// CNavSwitchableLeafNode::HasNeighbours() const -- only an unblocked leaf counts its neighbours.
// Leaf: ?HasNeighbours@CNavSwitchableLeafNode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76530, 21 bytes; slot 3 of the table 0x0129DE04. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_RTTI_DECLS
#include "engine/CNavSwitchableLeafNode.h"

bool CNavSwitchableLeafNode::HasNeighbours() const
{
    if (!Blocked)
        return Neighbours.Size != 0;
    return false;
}
