// NEntityEvents::CEventTalkedToAnyone::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated destructor (PThingTalkedTo destroyed, then the inline NEntityEvents::CEventBase destructor's vtable store) and the flag-tested operator delete
// Leaf: ??_GCEventTalkedToAnyone@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084B150, 39 bytes (+ int3 padding), thiscall `ret 4`, returns this.
// Identity (proven): NEntityEvents::CEventTalkedToAnyone::`scalar deleting destructor'; evidence: it is slot 0 of vtable 0x01274270 (RTTI .?AVCEventTalkedToAnyone@NEntityEvents@@,
//   bases .?AVCEventBase@NEntityEvents@@(+0)), it destroys PThingTalkedTo at +0x8 (Ego_r.pdb CIntelligentPointer<CThing> PThingTalkedTo +0x8) and stores the
//   NEntityEvents::CEventBase vtable 0x0124F2C4 (RTTI .?AVCEventBase@NEntityEvents@@).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 on PThingTalkedTo (the implicit ~CIntelligentPointer<CThing> inline), operator delete 0x00BFE9BC.
// Shape: NEntityEvents::CEventTalkedToAnyone has no user-declared destructor (no own vtable store); NEntityEvents::CEventBase's `virtual ~CEventBase() { }` is inline
//   and stores its vtable; the vtable (and so this ??_G) is emitted by the construction helper below. Local classes, Review at landing.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE   // the copy constructor of the intelligent pointer is out of line in retail
#include "engine/NEntityEvents_CEventTalkedToAnyone.h"
namespace {
// The compiler writes the class table and the deleting destructor in it where an object is made.
void* MakeOne(const NEntityEvents::CEventTalkedToAnyone& event)   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
{
    return new NEntityEvents::CEventTalkedToAnyone(event);
}
}
