// CNavSwitchableLeafNode::IsSwitchableOn(unsigned __int64 unique_id) const -- true when the leaf has an entry for this unique ID.
// Leaf: ?IsSwitchableOn@CNavSwitchableLeafNode@@UBE_N_K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A84E40, 64 bytes; slot 10 of the table 0x0129DE04. Name: Ego_r.pdb and FableWin.pdb.
// Callee: the const CVectorMap<unsigned __int64, bool>::LowerBound 0x00A84E80. The map's Find is expanded.
#define FABLE_RETAIL_VT_CNAVSWITCHABLELEAFNODE
#include "engine/CNavSwitchableLeafNode.h"

bool CNavSwitchableLeafNode::IsSwitchableOn(unsigned __int64 unique_id) const
{
    return UniqueIDsOpen.Find(unique_id) != UniqueIDsOpen.end();
}
