// CTCDParticleEmitter::CParticleCreationParameters::CTCDParticleEmitter::CParticleCreationParameters(long, const CRightHandedSet&) -- single-particle creation record: flags clear, StartParticleID = id, EndParticleID/Interpolate zero, RHSet copied, empty update parameters
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E25C0, length 118 bytes (padded to 128).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Callees: CBaseClass::CBaseClass() @ 0x0099A2D0 (base of NParticleEngine::CParticleUpdateParameters, vtable 0x0125FFDC).
// Layout: Ego_r.pdb CTCDParticleEmitter::CParticleCreationParameters (four bools +0..+3, StartParticleID +4, EndParticleID +8, Interpolate
// +0xc, RHSet +0x10, UpdateParameters +0x28); the retail CVectorMaps are 16 bytes (12-byte vector, Compare, Dirty),
// so UpdateParameters is 0x24 bytes (VectorParams +4, UpdateParams +0x14).
// Shape: everything in the initialiser list (one shared zero register, the float zero stored as an integer); the RHSet
// is copied word by word through ecx/edx because C3DVector has a memberwise user copy constructor (the implicit one
// goes through `lea ecx` + eax); the update parameters' inline ctor: CBase out of line, vtable, then each map's vector
// (three zero words) and Dirty byte -- the empty comparator stores nothing.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006e25c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
