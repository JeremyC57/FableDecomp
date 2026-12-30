// CParticleEmitter::Update() -- initialises the emitter on first use and does nothing while it sleeps; refreshes the velocity from the last position
//   once either of them is not near zero; allows new particles only while the emitter is not waiting to sleep and is 2D or within its draw distance
//   of the camera; updates every enabled particle system that is not dead, and kills the emitter when none is left
// Leaf: ?Update@CParticleEmitter@NParticleEngine@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEE9F0, 419 bytes, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Source: particle_emitter.cpp, lines 417 to 459 (FableWin.pdb).
// Callees: CParticleEmitter::Initialise 0x00AEE240, NParticleEngine::GetEnvironmentInteraction 0x00AEAB10, CAEnvironmentInteraction::GetCameraPos
//   (slot 6), GFWorld3DDistanceSmallerThan 0x006614F0 (__fastcall), CParticleSystem::Update 0x00AF59A0, CParticleEmitter::Kill 0x00AEE8C0.
//   Datum: DELTA_NOTIONAL_ZERO 0x0129BA3C.
// Layout: engine/CParticleEmitter.h (ParticleSystems +0x08, UpdateParameters +0x14, flag word +0x40, OldPos +0x46, Velocity +0x52, Transform +0xB0,
//   MaxDrawDistance +0x15C); engine/CParticleSystem.h (Enabled and Dead: bits 1 and 2 of +0x50).
// Shape: the calls and their order are those of FableWin.exe 0x02F08F70. GFWorld3DDistanceSmallerThan is an inline function of the shared header that
//   VC7.1 calls here; it sees the body, so the flag word read before the call is used again after it.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_PARTICLE_EMITTER_VISIBILITY
#define FABLE_RETAIL_CPARTICLEEMITTER_UPDATE
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_SETUPDATEPARAMETERS
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_PARTICLE_EMITTER_CURRENT_POS_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_NONZERO_SQUARED_XYZ
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_KEYFRAME_MATRIX_ROWS_PASS29
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_SPLINELENGTH
#define FABLE_RETAIL_CPARTICLESYSTEM_ISDEAD
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE_MEMBER
#define FABLE_RETAIL_CAENVIRONMENTINTERACTION_GET
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER
#include "engine/CParticleEmitter.h"
#include "engine/CParticleSystem.h"
#include "engine/CAEnvironmentInteraction.h"
#include "engine/GFWorldDistance.h"

namespace NParticleEngine {
void CParticleEmitter::Update()
{
    if (!Initialised)
        Initialise(0);
    if (IsSleeping())
        return;
    C3DVector pos = GetCurrentPos();
    if (OldPos.IsNonZero() || Velocity.IsNonZero()) {
        Velocity = pos - OldPos;
        OldPos = pos;
    } else
        OldPos = pos;
    C3DVector camera;
    GetEnvironmentInteraction().GetCameraPos(camera);
    long active = 0;
    SetParticleCreationDisabled(IsWaitingToSleep() || !(Is2DEmitter() || GFWorld3DDistanceSmallerThan(camera, pos, MaxDrawDistance)));
    for (std::vector<CCountedPointer<CParticleSystem> >::iterator it = ParticleSystems.begin(); it != ParticleSystems.end(); ++it) {
        CParticleSystem* system = it->Get();
        if (system->GetEnabled() && !system->IsDead()) {
            system->Update(UpdateParameters);
            ++active;
        }
    }
    if (active == 0)
        Kill();
}
}
