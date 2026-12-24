// CContainmentVolume::RelocateData(long, void* old_base, void* new_base, long) -- moves the plane pointer along with its block
// Leaf: ?RelocateData@CContainmentVolume@@UAEXJPAX0J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A755A0.
// Identity: slot 1 of CContainmentVolume's vftable 0x0129DC94 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CCONTAINMENTVOLUME
#include "engine/CContainmentVolume.h"
void CContainmentVolume::RelocateData(long, void* oldBase, void* newBase, long)
{
    if (ContainmentPlanes)
        ContainmentPlanes = (CPlane*)((char*)ContainmentPlanes - (char*)oldBase + (char*)newBase);
}
