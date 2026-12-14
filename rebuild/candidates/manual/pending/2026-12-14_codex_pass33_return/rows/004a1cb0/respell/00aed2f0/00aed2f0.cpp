// Flags: /O2 /Oy /W3
// Leaf: ?IsVisible@CParticleEmitter@NParticleEngine@@QAE_NMABVCEnginePrimitivePrepareInfo@@@Z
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

namespace NParticleEngine {
typedef CVectorMap<EPSCType, CComponentInstance, CKeyPairCompareLess<EPSCType, CComponentInstance> > ComponentMap;

inline __declspec(noinline) bool CParticleSystem::GetBoundingSphereWorldSpace(C3DBoundingSphere& bsphere, float interp,
                                const CParticleUpdateParameters<unsigned long, unsigned long>& params)
{
    bsphere.Radius = 0.0f;
    bool valid = false;
    for (ComponentMap::const_iterator it_component = Components.begin(); it_component != Components.end(); ++it_component) {
        const CComponentInstance& comp_inst = it_component->second;
        if (comp_inst.Enabled)
            valid |= comp_inst.Component->AddToBoundingSphere(bsphere, interp, *this, UpdateParameters);
    }
    return valid;
}
inline __declspec(noinline) C3DVector CParticleEmitter::GetCurrentPos() const { return Transform.GetTranslation(); }

inline float CParticleEmitter::GetFadeAlpha(float distance) const
{
    if (distance < FadeInStart || distance > MaxDrawDistance)
        return 0.0f;
    if (distance < FadeInEnd)
        return (distance - FadeInStart) / (FadeInEnd - FadeInStart);
    if (distance < FadeOutStart)
        return 1.0f;
    return 1.0f - (distance - FadeOutStart) / (MaxDrawDistance - FadeOutStart);
}


bool CParticleEmitter::IsVisible(float distance, const CEnginePrimitivePrepareInfo& info)
{
    bool is2D = Emitter2D;
    float alpha = GetFadeAlpha(is2D ? 0.0f : DistanceToCam);
    Visible = false;
    if (IsSleeping())
        return Visible;
    if (is2D) {
        Visible = true;
        {
        for (std::vector<CCountedPointer<CParticleSystem> >::iterator it = ParticleSystems.begin(); it != ParticleSystems.end(); ++it) {
            CParticleSystem* system = it->Get();
            system->FadeAlpha = alpha;
            system->Visible = system->Enabled && !system->Dead && system->GlobalAlpha > 0.0f;
        }
        }
        return Visible;
    }
    if (DistanceToCam <= MaxDrawDistance && DistanceToCam >= FadeInStart && alpha > 0.0f) {
        if (CalcBoundingSphereOnceOnly && BoundingSphereValid) {
            Visible = info.Engine.ClipSphere(BSphere);
            {
        for (std::vector<CCountedPointer<CParticleSystem> >::iterator it = ParticleSystems.begin(); it != ParticleSystems.end(); ++it) {
            CParticleSystem* system = it->Get();
            system->FadeAlpha = alpha;
            system->Visible = system->Enabled && !system->Dead && system->GlobalAlpha > 0.0f;
        }
        }
            return Visible;
        }
        BSphere.Set(C3DVector(0.0f,0.0f,0.0f),0.0f);
                bool allValid = true;
        C3DBoundingSphere sphere;
        for (std::vector<CCountedPointer<CParticleSystem> >::iterator it = ParticleSystems.begin(); it != ParticleSystems.end(); ++it) {
            CParticleSystem* system = it->Get();
            bool visible = false;
            if (system->Enabled && !system->Dead && system->GlobalAlpha > 0.0f) {
                if (!system->GetBoundingSphereWorldSpace(sphere, distance, UpdateParameters)) {
                    sphere.Center = GetCurrentPos();
                    sphere.Radius = 0.1f;
                    allValid = false;
                }
                visible = info.Engine.ClipSphere(sphere);
            }
            Visible |= visible;
            system->Visible = visible;
            system->FadeAlpha = alpha;
            BSphere.AddToBounds(sphere.Center, sphere.Radius);
        }

        BoundingSphereValid = allValid & (BSphere.Radius > 0.0f);
    }
    return Visible;
}
}
