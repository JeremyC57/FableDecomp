// CEngineInternalPrimitiveBase::GetFadeDistance() const -- returns the member FadeDistance (+0x14) by value
// Leaf: ?GetFadeDistance@CEngineInternalPrimitiveBase@@UBE?AVCEngineFadeDistance@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3A990.
// Identity: slot 13 of vftable 0x012A3D7C, RTTI .?AVCEngineInternalPrimitiveBase@@.
// Name: the spelling is in Ego_r.pdb and FableWin.pdb. Was the stand-in ?CEngineInternalPrimitiveBase_GetFadeDistance@@YIPAUPair@@PAUFD@@HPAU1@@Z (GEN5, 2026-12-22, kit GEN_GDEL_2).
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEngineInternalPrimitiveBase.h"

CEngineFadeDistance CEngineInternalPrimitiveBase::GetFadeDistance() const
{
    return FadeDistance;
}
