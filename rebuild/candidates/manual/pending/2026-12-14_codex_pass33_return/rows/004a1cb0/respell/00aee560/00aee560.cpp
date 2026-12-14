// Flags: /O2 /Oy /W3
// Leaf: ?PreparePrimitives@CParticleEmitter@NParticleEngine@@QAEXMABVCEnginePrimitivePrepareInfo@@@Z
#define FABLE_RETAIL_PARTICLE_EMITTER_VISIBILITY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_PARTICLE_SYSTEM_SCENE_QUERY_PASS32
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_ADDTOBOUNDS
#define FABLE_RETAIL_PARTICLE_EMITTER_CURRENT_POS
#define FABLE_RETAIL_KEYFRAME_MATRIX_ROWS_PASS29
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_PREPAREPRIMITIVES_PASS24
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"


#include "engine/CParticleSystem.h"
#include "engine/CIEngine.h"

enum EEngine2DLayer;
#include "engine/CEnginePrimitiveParticleGroup.h"


class CEnginePrimitive2DParticleGroup : public CEnginePrimitive { public:
    EEngine2DLayer Layer;                              // +0x0c
    bool       ScreenDisplacement;                 // +0x10
    bool       ReadZBuffer;                        // +0x11
    CMatrix3x4 Transform;                          // +0x14
    C2DVector  Position;                           // +0x44
    CEnginePrimitive2DParticleGroup(EEngine2DLayer layer, const CMatrix3x4& transform, const C2DVector& position, bool screenDisplacement, bool readZBuffer)
        : CEnginePrimitive(ENGINE_PRIMITIVE_2D_PARTICLE_GROUP, ENGINE_INTERPOLATION_SET_DEFAULT), Layer(layer), ScreenDisplacement(screenDisplacement), ReadZBuffer(readZBuffer), Transform(transform), Position(position) {}   // out of line at 0x00AF0880
};



inline __declspec(noinline) CEnginePrimitiveParticleGroup::CEnginePrimitiveParticleGroup(float dist_from_cam,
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

namespace NParticleEngine {
typedef CVectorMap<EPSCType, CComponentInstance, CKeyPairCompareLess<EPSCType, CComponentInstance> > ComponentMap;

inline __declspec(noinline) void CParticleSystem::PreparePrimitives(float interpolate, const CEnginePrimitivePrepareInfo& info,
                                        CEnginePrimitiveHandle& emitter_group_prim)
{
    for (ComponentMap::const_iterator it_component = Components.begin(); it_component != Components.end(); ++it_component) {
        const CComponentInstance& comp_inst = it_component->second;
        if (comp_inst.Enabled)
            comp_inst.Component->PreparePrimitives(interpolate, info, *this, UpdateParameters, emitter_group_prim);
    }
}

}

namespace NParticleEngine {
void CParticleEmitter::PreparePrimitives(float distance, const CEnginePrimitivePrepareInfo& info)
{
    if (IsSleeping())
        return;
    if (Is2DEmitter()) {
        CMatrix3x4 inverse;
        inverse.SetInverse(Transform);
        info.Engine.SetPersistentPrimitive(PrimitiveGroupHandle,
            CEnginePrimitive2DParticleGroup(static_cast<EEngine2DLayer>(Emitter2DLayer), inverse,
                C2DVector(PositionInterpolator.StartPosition.X, PositionInterpolator.StartPosition.Y),
                IsScreenDisplacement, ReadZBuffer), 0x42);
    } else {
        EEngineEffectWaterStage stage;
        if (PreWaterEffect)
            stage = ENGINE_EFFECT_PRE_WATER;
        else
            stage = WaterEffect ? ENGINE_EFFECT_WATER : ENGINE_EFFECT_POST_WATER;
        info.Engine.SetPersistentPrimitive(PrimitiveGroupHandle,
            CEnginePrimitiveParticleGroup(DistanceToCam, BSphere, IsScreenDisplacement, ReadZBuffer, stage,
                ZBufferWriteable, ClipEffectToWeatherMask, EnableDithering), 2);
    }
    for (std::vector<CCountedPointer<CParticleSystem> >::iterator it = ParticleSystems.begin(); it != ParticleSystems.end(); ++it) {
        CParticleSystem* system = it->Get();
        if (system->Visible)
            system->PreparePrimitives(distance, info, PrimitiveGroupHandle);
    }
    ClearedParticles = false;
    ClearedDecals = false;
}
}