// CEnvironmentSpellEffectInterpolator::`scalar deleting destructor'(unsigned int) -- non-virtual: the ScreenEffectPriorityStack member at +0x90 destroyed out of line, flag-tested delete
// Leaf: ??_GCEnvironmentSpellEffectInterpolator@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B55A0, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CTOR
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void Destroy_CEnvironmentSpellEffectInterpolator(CEnvironmentSpellEffectInterpolator* object)   // Fidelity: scaffolding, not retail; it makes the compiler write the deleting destructor
{
    delete object;
}
