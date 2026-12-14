// CTCMapwho::OnDie  0x006e26f0  __fastcall void(CTCMapwho*)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006e26f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteData@?$CCountedPointer@VCParticleCreationParameters@CTCDParticleEmitter@@@@SIXPAX@Z
// Flags: /O2 /Oy /W3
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

template void __fastcall CCountedPointer<CTCDParticleEmitter::CParticleCreationParameters>::DeleteData(void*);
