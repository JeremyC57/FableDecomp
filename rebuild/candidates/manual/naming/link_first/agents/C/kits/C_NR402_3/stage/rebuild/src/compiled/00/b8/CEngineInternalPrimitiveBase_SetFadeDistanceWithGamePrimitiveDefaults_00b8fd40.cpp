// Leaf: ?SetFadeDistanceWithGamePrimitiveDefaults@CEngineInternalPrimitiveBase@@IAEXM@Z
// CEngineInternalPrimitiveBase::SetFadeDistanceWithGamePrimitiveDefaults(float distance) -- a non-positive distance is replaced by GamePrimitiveDefaultFadeStart of the engine definition; the fade-begin distance is stored and the max draw distance is made with GamePrimitiveDefaultFadeRangeRatio
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8FD40, length 59 bytes.
// Callees: none. Globals: GPEngineDef @ 0x01436E20 (GamePrimitiveDefaultFadeStart +0x4c, GamePrimitiveDefaultFadeRangeRatio +0x50). Constants 0.0 (0x0122DEDC), 1.0 (0x0122DED8).
// Shape: `fcomp 0.0 ; test ah,41h ; jp` is the `d <= 0` test (even parity = `d > 0` skips the replacement) (the replacement is written back into the argument slot), then the two stores; the max draw
// distance is `(ratio + 1.0f) * distance`. engine/CEngineInternalPrimitiveBase.h (PDB): FadeDistance.FadeBeginDistance +0x14, FadeDistance.MaxDrawDistance +0x18.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEDEF_CLASS
#include "engine/CEngineDef.h"
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS
#include "engine/CEngineInternalPrimitiveBase.h"

namespace NEngineInternal { extern const CEngineDef* GPEngineDef; }   // 0x01436E20

void CEngineInternalPrimitiveBase::SetFadeDistanceWithGamePrimitiveDefaults(float distance)
{
    if (distance <= 0.0f)                          // `fcomp ; test ah,41h ; jp` (jump when neither C0 nor C3: d > 0)
        distance = NEngineInternal::GPEngineDef->GamePrimitiveDefaultFadeStart;
    FadeDistance.FadeBeginDistance = distance;
    FadeDistance.MaxDrawDistance = (NEngineInternal::GPEngineDef->GamePrimitiveDefaultFadeRangeRatio + 1.0f) * distance;
}
