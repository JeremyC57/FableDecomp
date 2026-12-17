// CEngineInternalPrimitiveWeatherMask::Update(const CEnginePrimitive&, unsigned long): vftable slot 5 of CEngineInternalPrimitiveWeatherMask
// (retail RTTI); stores the flags word (+0x0C), copies the weather-mask primitive's BSphere / BBox / InvTransform / Scale / Flags into the
// internal primitive's own members (Ego_r.pdb names, +0x48 .. +0xA4), then applies the game-primitive fade defaults (distance 0).
// Leaf: ?Update@CEngineInternalPrimitiveWeatherMask@@UAEXABVCEnginePrimitive@@K@Z
// Naming (PLAN5 agent A, E3): was a stand-in member (?U@C@@QAEXAAUP@@K@Z) on a local model; now the member on a local model of the retail
// class (no engine header for CEngineInternalPrimitiveWeatherMask) derived from engine/CEngineInternalPrimitiveBase.h, reading
// engine/CEnginePrimitiveWeatherMask.h, and calling ?SetFadeDistanceWithGamePrimitiveDefaults@CEngineInternalPrimitiveBase@@IAEXM@Z
// (opt-in FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS).
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEnginePrimitiveWeatherMask.h"

class CEngineInternalPrimitiveWeatherMask : public CEngineInternalPrimitiveBase { public:
    virtual void Update(const CEnginePrimitive& primitive, unsigned long flags);
    C3DBoundingSphere BSphere;                               // +0x48
    C3DBoundingBox    BBox;                                  // +0x58
    CMatrix3x4        InvTransform;                          // +0x70
    float             Scale;                                 // +0xA0
    unsigned long     Flags;                                 // +0xA4
};

void CEngineInternalPrimitiveWeatherMask::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    EnginePrimitiveFlags = flags;
    const CEnginePrimitiveWeatherMask& mask = static_cast<const CEnginePrimitiveWeatherMask&>(primitive);
    BSphere = mask.BSphere;
    BBox = mask.BBox;
    InvTransform = mask.InvTransform;
    Scale = mask.Scale;
    Flags = mask.Flags;
    SetFadeDistanceWithGamePrimitiveDefaults(0.0f);
}
