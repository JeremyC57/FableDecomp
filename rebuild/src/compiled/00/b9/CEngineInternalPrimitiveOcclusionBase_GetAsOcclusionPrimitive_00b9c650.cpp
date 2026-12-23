// CEngineInternalPrimitiveOcclusionBase::GetAsOcclusionPrimitive() -- the occlusion part of a primitive that has one: itself
// Leaf: ?GetAsOcclusionPrimitive@CEngineInternalPrimitiveOcclusionBase@@UAEPAV1@XZ
// Identity: slot 27 of CEngineInternalPrimitiveOcclusionBase's vftable 0x012A3ED4, inherited by its derived classes' tables; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#include "engine/CEngineInternalPrimitiveOcclusionBase.h"
CEngineInternalPrimitiveOcclusionBase* CEngineInternalPrimitiveOcclusionBase::GetAsOcclusionPrimitive()
{
    return this;
}
