// Flags: /O2 /Oy /W3
// Leaf: ??0CEnginePrimitiveParticleGroup@@QAE@MABVC3DBoundingSphere@@_N1W4EEngineEffectWaterStage@@111@Z
#include "engine/CEnginePrimitiveParticleGroup.h"

CEnginePrimitiveParticleGroup::CEnginePrimitiveParticleGroup(float dist_from_cam,
        const C3DBoundingSphere& bsphere, bool screen_displace, bool read_z_buffer,
        EEngineEffectWaterStage water_stage, bool z_buffer_writeable, bool clip_effect_to_weather_mask,
        bool enable_dithering)
    : CEnginePrimitive(ENGINE_PRIMITIVE_PARTICLE_GROUP, ENGINE_INTERPOLATION_SET_DEFAULT),
      DistanceFromCam(dist_from_cam), ScreenDisplacement(screen_displace),
      ReadZBuffer(read_z_buffer), WaterStage(water_stage), ZBufferWritable(z_buffer_writeable),
      ClipEffectToWeatherMask(clip_effect_to_weather_mask), EnableDithering(enable_dithering),
      BSphere(bsphere)
{
}
