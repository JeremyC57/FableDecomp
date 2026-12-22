// CReverbConstants::~CReverbConstants() -- store the class table
// Leaf: ??1CReverbConstants@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C53AD0.
// Name: GameCODA SDK, FloatReverbEngine.obj: ??1CReverbConstants@@UAE@XZ is the same 7 bytes and stores ??_7CReverbConstants.

#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR   // the SDK class has both inline: retail emits the copy in several units
#include "engine/CReverbConstants.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void Destroy(CReverbConstants* object) { object->CReverbConstants::~CReverbConstants(); }
}
