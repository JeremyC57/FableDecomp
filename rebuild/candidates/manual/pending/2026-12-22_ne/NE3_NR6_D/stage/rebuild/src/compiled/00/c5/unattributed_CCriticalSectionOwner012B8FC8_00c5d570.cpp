// CSalMutex::~CSalMutex() -- delete the critical section
// Leaf: ??1CSalMutex@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D570.
// Name: GameCODA SDK, SalMutex.obj: ??1CSalMutex@@UAE@XZ is the same 17 bytes; class table 0x012B8FC8.

#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS     // the SDK class has it inline: retail emits the copy in several units
#include "engine/CSalOutputKS.h"
namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void Destroy(CSalMutex* object) { object->CSalMutex::~CSalMutex(); }
}
