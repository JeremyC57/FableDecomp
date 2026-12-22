// CSalMutex::CSalMutex() -- store the class table, then initialise the critical section at +4
// Leaf: ??0CSalMutex@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D550, length 32 bytes.
// Name: GameCODA SDK, SalMutex.obj: ??0CSalMutex@@QAE@XZ has the same two references. It stores the class table 0x012B8FC8, slot 0 of which is
//   ??_GCSalMutex 0x00C5D5B0; HEAD's class CFireEffectCreationSet has another table (its label was propagated).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS     // the SDK class has it inline: retail emits the copy in several units
#include "engine/CSalOutputKS.h"
namespace {   // Fidelity: scaffolding, not retail: the array form takes the constructor's address, so that this object emits it; never called
void MakeTwo() { CSalMutex mutexes[2]; }
}
