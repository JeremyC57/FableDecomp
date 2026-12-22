// CEngineInternalPrimitive2DSprite::GetRenderLayerMask() const -- returns the base member RenderLayerMask (+0x30)
// Leaf: ?GetRenderLayerMask@CEngineInternalPrimitive2DSprite@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BACEB0.
// Identity: slot 28 of vftable 0x012A54BC, RTTI .?AVCEngineInternalPrimitive2DSprite@@.
// Name: the spelling is in Ego_r.pdb and FableWin.pdb. Was the stand-in ?CEngineInternalPrimitive2DSprite_GetRenderLayerMask@@YIHPBE@Z (GEN5, 2026-12-22, kit GEN_GDEL_2).
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DSPRITE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DSPRITE_VIRTUAL_MODEL
#include "engine/CEngineInternalPrimitive2DSprite.h"

unsigned long CEngineInternalPrimitive2DSprite::GetRenderLayerMask() const
{
    return RenderLayerMask;
}
