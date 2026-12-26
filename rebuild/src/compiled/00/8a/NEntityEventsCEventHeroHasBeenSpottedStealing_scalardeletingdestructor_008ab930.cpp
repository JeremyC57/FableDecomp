// NEntityEvents::CEventHeroHasBeenSpottedStealing::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CEventHeroHasBeenSpottedStealing inlined (PSpotter then PTarget, then CEventBase's inline destructor) and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCEventHeroHasBeenSpottedStealing@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AB930, 47 bytes (+ int3 padding), thiscall, `ret 4`; reached only through vtable slot 0.
// Identity (proven): NEntityEvents::CEventHeroHasBeenSpottedStealing::`scalar deleting destructor'; evidence: slot 0 of vtable 0x012781E0 (RTTI
//   .?AVCEventHeroHasBeenSpottedStealing@NEntityEvents@@ : CEventBase@NEntityEvents), the vtable the J108 constructor 0x008AB8D0 stores.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer() 0x00A01C10 (Ego_r.pdb ??1CBaseIntelligentPointer@@UAE@XZ;
//   each CIntelligentPointer<CThing> member's implicit destructor is its base's, called directly), operator delete 0x00BFE9BC.
// Shape: no vtable store for CEventHeroHasBeenSpottedStealing (its destructor is implicit: VC7.1 resets the vptr only in user-written destructors);
//   the members are destroyed in reverse order, then CEventBase's user-written inline destructor stores 0x0124F2C4 (RTTI
//   .?AVCEventBase@NEntityEvents@@). The deleting destructor is emitted with the vtable in a TU that constructs the class:
//   MakeOne is that construction (a modelling device; the constructor is J108's).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE   // the copy constructor of the intelligent pointer is out of line in retail
#define FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE
#include "engine/NEntityEvents_CEventHeroHasBeenSpottedStealing.h"
namespace {
// The compiler writes the class table and the deleting destructor in it where an object is made.
void* MakeOne(const NEntityEvents::CEventHeroHasBeenSpottedStealing& event)   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
{
    return new NEntityEvents::CEventHeroHasBeenSpottedStealing(event);
}
}
