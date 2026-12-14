// Leaf: ??0CParticleCreationParameters@CTCDParticleEmitter@@QAE@JJMABVCRightHandedSet@@@Z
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
    long start, long end, float blend, const CRightHandedSet& axes)
    : InterpolatingParticle(true), ParticleCreationDisabled(false),
      UpdateParametersSet(false), AlwaysUpdateFlag(false), StartParticleID(start),
      EndParticleID(end), Interpolate(blend), RHSet(axes)
{
}
