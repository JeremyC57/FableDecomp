// NEntityEvents::CEventCutSceneAnimEvent::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated destructor (EventName destroyed, then the inline NEntityEvents::CEventBase destructor's vtable store) and the flag-tested operator delete
// Leaf: ??_GCEventCutSceneAnimEvent@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006957E0, 39 bytes (+ int3 padding), thiscall `ret 4`, returns this.
// Identity (proven): NEntityEvents::CEventCutSceneAnimEvent::`scalar deleting destructor'; evidence: it is slot 0 of vtable 0x0125C1CC (RTTI .?AVCEventCutSceneAnimEvent@NEntityEvents@@,
//   bases .?AVCEventBase@NEntityEvents@@(+0)), it destroys EventName at +0x8 (Ego_r.pdb CCharString EventName +0x8) and stores the
//   NEntityEvents::CEventBase vtable 0x0124F2C4 (RTTI .?AVCEventBase@NEntityEvents@@).
// Callees: CCharString::~CCharString 0x0099EAE0 on EventName, operator delete 0x00BFE9BC.
// Shape: NEntityEvents::CEventCutSceneAnimEvent has no user-declared destructor (no own vtable store); NEntityEvents::CEventBase's `virtual ~CEventBase() { }` is inline
//   and stores its vtable; the vtable (and so this ??_G) is emitted by the construction helper below. Local classes, Review at landing.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NEntityEvents_CEventCutSceneAnimEvent.h"
namespace {
// The compiler writes the class table and the deleting destructor in it where an object is made.
void* MakeOne(const NEntityEvents::CEventCutSceneAnimEvent& event)   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
{
    return new NEntityEvents::CEventCutSceneAnimEvent(event);
}
}
