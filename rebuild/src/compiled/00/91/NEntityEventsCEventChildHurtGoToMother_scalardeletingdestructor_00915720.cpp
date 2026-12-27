// NEntityEvents::CEventChildHurtGoToMother::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated destructor (PChild destroyed, then the inline NEntityEvents::CEventBase destructor's vtable store) and the flag-tested operator delete
// Leaf: ??_GCEventChildHurtGoToMother@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00915720, 39 bytes (+ int3 padding), thiscall `ret 4`, returns this.
// Identity (proven): NEntityEvents::CEventChildHurtGoToMother::`scalar deleting destructor'; evidence: it is slot 0 of vtable 0x0128FA80 (RTTI .?AVCEventChildHurtGoToMother@NEntityEvents@@,
//   bases .?AVCEventBase@NEntityEvents@@(+0)), it destroys PChild at +0x8 (Ego_r.pdb CIntelligentPointer<CThing const> PChild +0x8) and stores the
//   NEntityEvents::CEventBase vtable 0x0124F2C4 (RTTI .?AVCEventBase@NEntityEvents@@).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 on PChild (the implicit ~CIntelligentPointer<const CThing> inline), operator delete 0x00BFE9BC.
// Shape: NEntityEvents::CEventChildHurtGoToMother has no user-declared destructor (no own vtable store); NEntityEvents::CEventBase's `virtual ~CEventBase() { }` is inline
//   and stores its vtable; the vtable (and so this ??_G) is emitted by the construction helper below. Local classes, Review at landing.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE   // the copy constructor of the intelligent pointer is out of line in retail
#include "engine/NEntityEvents_CEventChildHurtGoToMother.h"
namespace {
// The compiler writes the class table and the deleting destructor in it where an object is made.
void* MakeOne(const NEntityEvents::CEventChildHurtGoToMother& event)   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
{
    return new NEntityEvents::CEventChildHurtGoToMother(event);
}
}
