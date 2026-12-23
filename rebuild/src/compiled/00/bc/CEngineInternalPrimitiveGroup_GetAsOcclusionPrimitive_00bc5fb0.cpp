// CEngineInternalPrimitiveGroup::GetAsOcclusionPrimitive() -- a group is itself an occlusion primitive
// Leaf: ?GetAsOcclusionPrimitive@CEngineInternalPrimitiveGroup@@UAEPAVCEngineInternalPrimitiveOcclusionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC5FB0.
// Identity: slot 27 of CEngineInternalPrimitiveGroup's vftable 0x012A66E4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEGROUP
#include "engine/CEngineInternalPrimitiveGroup.h"
CEngineInternalPrimitiveOcclusionBase* CEngineInternalPrimitiveGroup::GetAsOcclusionPrimitive()
{
    return this;
}
