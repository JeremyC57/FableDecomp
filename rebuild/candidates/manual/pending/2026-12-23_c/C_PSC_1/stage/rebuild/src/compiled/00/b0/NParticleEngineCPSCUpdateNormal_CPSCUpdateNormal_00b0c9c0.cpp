// NParticleEngine::CPSCUpdateNormal::CPSCUpdateNormal() -- the particle "normal update" component: CPSCBase base, packed update flags (fade-out at 1000, particle life / system alpha fade / all attractors on), decal emitter name, the default lifetimes, unit scales, a Z rotation axis and the empty decal-emitter list
// Leaf: ??0CPSCUpdateNormal@NParticleEngine@@QAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming (naming wave 24): ~CBaseClassNonCopyable 0x0099A300 is protected virtual (Ego_r.pdb / FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ, engine/CBaseClassNonCopyable.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B0C9C0, 195 bytes. The catalog label "CHeroStatsDef" is propagated: the body stores
//   vtable 0x0129FC1C, which rtti-vtables.tsv names NParticleEngine::CPSCUpdateNormal, over the CPSCBase ctor.
// Callees: NParticleEngine::CPSCBase::CPSCBase @ 0x00AF2620, CCharString::CCharString() @ 0x0099E4B0, malloc @ 0x00BFEA0E
//   (the list sentinel).
// Layout (Ego_r.pdb CPSCUpdateNormal, 168 bytes; retail 0xA0 because the list is the 4-byte sentinel pointer):
//   +0x0c FadeInEndInteger:10 / FadeOutBeginInteger:10 / twelve 1-bit flags (one folded dword store 0x441FA000),
//   +0x10 six bool:1 flags (cleared with `and al,0C0h`), +0x14 DecalEmitterName, +0x18..+0x50 floats,
//   +0x54..+0x8c five C3DVectors, +0x90/+0x94 parameters (left unset), +0x98 LifeTimer, +0x9c DecalEmitterList.
// Shape: every member is an initialiser; VC folds the whole +0x0c word into one immediate, the +0x10 bits into one
//   read-modify-write, shares one zero register and one 1.0f register, and builds the list sentinel last
//   (`head = 0 ; node = malloc(16) ; node->next = node->prev = node ; head = node`).
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCUPDATENORMAL_CTOR
#define FABLE_RETAIL_CPSCUPDATENORMAL_DTOR_FORCEINLINE
#define FABLE_RETAIL_CPSCUPDATENORMAL_DTOR_INLINE                      // slot 0 is 0x00B0F990, which expands the destructor
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE                         // as 0x00B0F990: _List_base::clear is 0x00B0F630
#define FABLE_RETAIL_PERSONAL_SCRIPT_LIST_DTOR_PASS26                  // ~list with its clear and free expanded, as in 0x00B0F990
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#include "fable_compiler.h"
#include "engine/CPSCUpdateNormal.h"

namespace NParticleEngine {
CPSCUpdateNormal::CPSCUpdateNormal()
    : FadeInEndInteger(0)
    , FadeOutBeginInteger(1000)
    , UseParticleLifeSecs(1)
    , UseRandomRotationAxis(0)
    , UseRandomInitialRotation(0)
    , UseAccelerationParam(0)
    , StayWithEmitter(0)
    , UseSystemLifeSecs(0)
    , SystemAlphaFadeEnable(1)
    , EmissionFadeEnable(0)
    , ParticleCollideWithGround(0)
    , ParticleDieOnCollision(0)
    , UseAllAttractors(1)
    , RandomisePosEnable(0)
    , RandomisePosDistVaryEnable(false)
    , SetOrientationFromDirection(false)
    , SetOrientationFromGame(false)
    , ParticleCreateDecal(false)
    , ParticleCreateDecalEmitter(false)
    , ParticleCollideWithAnything(false)
    , SystemLifeSecs(60.0f)
    , ParticleLifeSecs(5.0f)
    , WindFactor(0.0f)
    , GravityFactor(0.0f)
    , AirResistance(0.0f)
    , ParticleAccelerationScale(1.0f)
    , InitialRotationX(0.0f)
    , InitialRotationY(0.0f)
    , InitialRotationZ(0.0f)
    , RotationMinAngleSpeed(0.0f)
    , RotationMaxAngleSpeed(0.0f)
    , ParticleBounce(0.5f)
    , SystemAlphaFadeMinimum(0.0f)
    , RandomisePosDistVaryScale(1.0f)
    , EmissionFadeMinimum(0.0f)
    , ParticleSystemOffset(0.0f, 0.0f, 0.0f)
    , ParticleAcceleration(0.0f, 0.0f, 0.0f)
    , RotationAxis(0.0f, 0.0f, 1.0f)
    , RandomisePosSpeed(0.0f, 0.0f, 0.0f)
    , RandomisePosScale(0.0f, 0.0f, 0.0f)
    , LifeTimer(0)
{
}
}