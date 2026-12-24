// CNavSwitchableLeafNode::GetRegionID() const -- the ID of the leaf's region; 0 while it is blocked or has none.
// Leaf: ?GetRegionID@CNavSwitchableLeafNode@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A75BE0, 20 bytes; slot 5 of the table 0x0129DE04. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CNAVSWITCHABLELEAFNODE
#include "engine/CNavSwitchableLeafNode.h"
#include "engine/CNavRegion.h"

long CNavSwitchableLeafNode::GetRegionID() const
{
    if (!Blocked) {
        if (PRegion)
            return PRegion->RegionID;
    }
    return 0;
}
