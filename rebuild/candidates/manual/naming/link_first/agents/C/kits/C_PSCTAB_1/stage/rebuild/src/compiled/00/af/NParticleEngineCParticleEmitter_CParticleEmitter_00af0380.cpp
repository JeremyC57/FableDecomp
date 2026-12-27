// NParticleEngine::CParticleEmitter::CParticleEmitter() -- default emitter: empty particle-system list and update parameters, null primitive handle, identity transforms, default orientation and zero position interpolation, the default spawn/draw distances and fades, and its flags (ReadZBuffer, DieIfOffscreen, EnableDithering, ClearedParticles, ClearedDecals set; the rest clear, layer 74)
// Leaf: ??0CParticleEmitter@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF0380, 656 bytes, plain `ret` (returns this).
// Callees: CBaseObject() 0x0099A380, CBaseClass() 0x0099A2D0, CCharString() 0x0099E4B0, CRightHandedSet::SetIdentity 0x00AF07A0,
//   the default-distance getters 0x00AEAA60 / 0x00AEAA50 / 0x00AEAA20 / 0x00AEAA30 / 0x00AEAA40 (static, float in st0).
// Layout: Ego_r.pdb CParticleEmitter minus 0x0c (retail STLport 12-byte vectors, 16-byte CVectorMaps):
//   ParticleSystems +0x08, UpdateParameters +0x14 (vtable 0x0125FFDC), PrimitiveGroupHandle +0x38 (vtable 0x0122F598),
//   flag words +0x40 / +0x42 and bytes +0x44 / +0x45, OldPos +0x46, Velocity +0x52, OrientationInterpolator +0x60 (vtable
//   0x01239824), PositionInterpolator +0x94 (vtable 0x0123981C), Transform +0xb0, InverseTransform +0xe0, EndTransform
//   +0x110, Name +0x140, BSphere +0x144, distances +0x154..+0x168. The emitter's own vtable is 0x0129F348.
// Class (account C, 2026-12-27): engine/CParticleEmitter.h with its typed members; the object writes the class table 0x0129F348 (2 slots) and the
//   deleting destructors 0x00AF10C0 and 0x006E2550.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SETIDENTITY
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CParticleEmitter.h"

namespace NParticleEngine {

CParticleEmitter::CParticleEmitter()
{
    IsScreenDisplacement = false;
    ReadZBuffer = true;
    Dead = false;
    ParticleCreationDisabled = false;
    WaitingToSleep = false;
    Sleeping = false;
    Transform.SetIdentity();
    InverseTransform.SetIdentity();
    EndTransform.SetIdentity();
    Emitter2DLayer = 74;
    ContinuousEmitter = false;
    Emitter2D = false;
    PreWaterEffect = false;
    WaterEffect = false;
    ZBufferWriteable = false;
    AlwaysUpdate = false;
    DieIfOffsceen = true;
    OffscreenUpdate = false;
    ClipEffectToWeatherMask = false;
    EnableDithering = true;
    CalcBoundingSphereOnceOnly = false;
    BoundingSphereValid = false;
    MaxSpawnDistance = GetMaxSpawnDistance();
    MaxDrawDistance = GetMaxDrawDistance();
    FadeOutStart = GetFadeOutStartDistance();
    FadeInEnd = GetFadeInEndDistance();
    FadeInStart = GetFadeInStartDistance();
    Priority = 0;
    Initialised = false;
    OrientationInterpolator.StartOrientation.SetIdentity();
    OrientationInterpolator.EndOrientation.SetIdentity();
    PositionInterpolator.StartPosition = C3DVector(0.0f, 0.0f, 0.0f);
    PositionInterpolator.EndPosition = C3DVector(0.0f, 0.0f, 0.0f);
    Velocity = C3DVector(0.0f, 0.0f, 0.0f);
    OldPos = C3DVector(0.0f, 0.0f, 0.0f);
    Visible = false;
    ClearedParticles = true;
    ClearedDecals = true;
}
}