// Leaf: ??0CParticleCreationParameters@CTCDParticleEmitter@@QAE@JABVCRightHandedSet@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_CTOR_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE_PASS33
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDParticleEmitter.h"

CTCDParticleEmitter::CParticleCreationParameters::CParticleCreationParameters(
    long id, const CRightHandedSet& axes)
    : InterpolatingParticle(false), ParticleCreationDisabled(false),
      UpdateParametersSet(false), AlwaysUpdateFlag(false), StartParticleID(id),
      EndParticleID(0), Interpolate(0.0f), RHSet(axes)
{
}
