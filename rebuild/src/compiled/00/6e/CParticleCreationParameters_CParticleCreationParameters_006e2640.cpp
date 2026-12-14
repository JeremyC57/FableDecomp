// CTCDParticleEmitter::CParticleCreationParameters::CTCDParticleEmitter::CParticleCreationParameters(long, long, float, const CRightHandedSet&) -- interpolated creation record: InterpolatingParticle set, the particle-ID range and interpolation factor stored, RHSet copied, empty update parameters
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E2640, length 127 bytes (padded to 128).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Callees: CBaseClass::CBaseClass() @ 0x0099A2D0 (base of NParticleEngine::CParticleUpdateParameters, vtable 0x0125FFDC).
// Layout: as 0x006E25C0 (retail UpdateParameters 0x24 bytes at +0x28).
// Shape: initialiser list in declaration order (the compiler schedules the three argument stores first); the RHSet
// is copied through ecx/edx by C3DVector's memberwise user copy constructor.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006e2640 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
