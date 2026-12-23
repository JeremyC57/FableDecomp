// CEngineInternalPrimitive2DViewport::GetRenderLayerMask() const -- the 2D render layer bit
// Leaf: ?GetRenderLayerMask@CEngineInternalPrimitive2DViewport@@UBEKXZ
// Identity: slot 28 of CEngineInternalPrimitive2DViewport's vftable 0x012A7F14 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
#include "engine/CEngineInternalPrimitive2DViewport.h"
unsigned long CEngineInternalPrimitive2DViewport::GetRenderLayerMask() const
{
    return 0x80000000;
}
