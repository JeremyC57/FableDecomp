// CCountedPointer<NEntityEvents::CEventBase>::`scalar deleting destructor'(unsigned int) -- ~CCountedPointer 0x004D78ED, then operator delete when bit 0 of the flags is set
// Leaf: ??_G?$CCountedPointer@VCEventBase@NEntityEvents@@@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBE1D; nothing refers to it (VC7.1 writes it beside an explicit destructor call, as for the list node in 0x004DFB5E).
// Name: the class of the destructor it calls, as the twin 0x004DBEE7. Was the stand-in ScalarDeletingDestructor_004dbe1d.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NEntityEvents { class CEventBase; }
namespace {
// Fidelity: scaffolding, not retail; never called, its `delete` makes the compiler write the deleting destructor.
void DeleteOne(CCountedPointer<NEntityEvents::CEventBase>* p) { delete p; }
}
