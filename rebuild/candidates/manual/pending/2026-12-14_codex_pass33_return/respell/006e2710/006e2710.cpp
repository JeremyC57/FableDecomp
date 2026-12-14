// Leaf: ?Reset@?$CCountedPointer@VCParticleCreationParameters@CTCDParticleEmitter@@@@QAEXPAVCParticleCreationParameters@CTCDParticleEmitter@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PARTICLE_COUNTED_ELEMENT_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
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

template void CCountedPointer<CTCDParticleEmitter::CParticleCreationParameters>::Reset(element_type*);
