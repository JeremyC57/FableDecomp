// NEntityEvents::CEventHeroHasBeenSpottedPickpocketing::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CEventHeroHasBeenSpottedPickpocketing inlined (PSpotter then PTarget, then CEventBase's inline destructor) and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCEventHeroHasBeenSpottedPickpocketing@NEntityEvents@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AB810, 47 bytes (+ int3 padding), thiscall, `ret 4`; reached only through vtable slot 0.
// Identity (proven): NEntityEvents::CEventHeroHasBeenSpottedPickpocketing::`scalar deleting destructor'; evidence: slot 0 of vtable 0x012781B0 (RTTI
//   .?AVCEventHeroHasBeenSpottedPickpocketing@NEntityEvents@@ : CEventBase@NEntityEvents), the vtable the J108 constructor 0x008AB7B0 stores.
// Label: the manifest's "`scalar_deleting_destructor'" is propagated (family J109: deleting destructors of byte-identical shape; retail has no
//   identical-code folding).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer() 0x00A01C10 (Ego_r.pdb ??1CBaseIntelligentPointer@@UAE@XZ;
//   each CIntelligentPointer<CThing> member's implicit destructor is its base's, called directly), operator delete 0x00BFE9BC.
// Shape: no vtable store for CEventHeroHasBeenSpottedPickpocketing (its destructor is implicit: VC7.1 resets the vptr only in user-written destructors);
//   the members are destroyed in reverse order, then CEventBase's user-written inline destructor stores 0x0124F2C4 (RTTI
//   .?AVCEventBase@NEntityEvents@@). The deleting destructor is emitted with the vtable in a TU that constructs the class:
//   MakeOne is that construction (a modelling device; the constructor is J108's).
// Model: local, as J108 (no engine headers for the event classes).
#define FABLE_RETAIL_CCLASS
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CBaseObjectPointer;
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CThing.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
namespace NEntityEvents {
class CEventBase {                                          // Ego_r.pdb 8 bytes, vtable 0x0124F2C4
public:
    CEventBase() : WorldFrame(0) { }
    virtual ~CEventBase() { }
    long WorldFrame;                                        // +0x04
};
class CEventHeroHasBeenSpottedPickpocketing : public CEventBase {   // Ego_r.pdb 24 bytes, vtable 0x012781B0
public:
    CEventHeroHasBeenSpottedPickpocketing(CThing* a, CThing* b) : PTarget(a), PSpotter(b) { }   // J108 (0x008AB7B0)
    CIntelligentPointer<CThing> PTarget;                  // +0x08
    CIntelligentPointer<CThing> PSpotter;                  // +0x10
};
}   // namespace NEntityEvents
// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXPAVCThing@@0@Z that 4 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne(CThing* a, CThing* b)
{
    return new NEntityEvents::CEventHeroHasBeenSpottedPickpocketing(a, b);
}
}
