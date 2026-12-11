#ifndef FABLE_ENGINE_CENGINEPRIMITIVEPARTICLEGROUP_H
#define FABLE_ENGINE_CENGINEPRIMITIVEPARTICLEGROUP_H

#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEnginePrimitive.h"
#include "engine/C3DBoundingSphere.h"
enum EEngineEffectWaterStage {
    ENGINE_EFFECT_PRE_WATER = 0,
    ENGINE_EFFECT_WATER = 1,
    ENGINE_EFFECT_POST_WATER = 2
};

// Original Ego_r class layout, 44 bytes including the twelve-byte CEnginePrimitive base.
class CEnginePrimitiveParticleGroup : public CEnginePrimitive {
public:
    CEnginePrimitiveParticleGroup(float, const C3DBoundingSphere&, bool, bool,
                                  EEngineEffectWaterStage, bool, bool, bool);
    float DistanceFromCam;
    bool ScreenDisplacement;
    bool ReadZBuffer;
    EEngineEffectWaterStage WaterStage;
    bool WaterEffect;
    bool ZBufferWritable;
    bool ClipEffectToWeatherMask;
    bool EnableDithering;
    C3DBoundingSphere BSphere;
};
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveParticleGroup) == 0x2c);
#endif
