// CTCActivationReceptorBase::CTCActivationReceptorBase(CThing& owner) -- CTCBase(owner), not activated, an empty trigger vector, logic type 1, deactivate after a set time with the global default frame count (150), last activation frame 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F7710, length 62 bytes.
// Leaf: ??0CTCActivationReceptorBase@@QAE@AAVCThing@@@Z
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800. Vtable 0x01271F7C = CTCActivationReceptorBase (rtti-vtables.tsv). The
// default frames-to-deactivate is the long global @ 0x0138448C (initialised data, 150).
// Model: the shared engine/CTCActivationReceptorBase.h (opt-ins below: 12-byte retail std::vector at +0x10, LogicType +0x1c); was a row-local copy.
// Shape: the plain bool initialiser is scheduled before the vtable store; the vector is a member object with an inline
// constructor (its zeroes follow the vtable store) and the later initialisers keep member order, the global's load
// pushing its store after the zero of +0x28.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_CTOR_DTOR
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ONSERIALISE
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_VSLOTS
#include "engine/CTCActivationReceptorBase.h"
extern unsigned long g_defaultFramesToDeactivate;   // 0x0138448C

CTCActivationReceptorBase::CTCActivationReceptorBase(CThing& thing)
    : CTCBase(thing), Activated(false), LogicType(LOGIC_TYPE_AND), DeactivateAfterSetTime(true),
      FramesAfterActivationToDeactivate(g_defaultFramesToDeactivate), FrameAtLastActivation(0)
{
}
