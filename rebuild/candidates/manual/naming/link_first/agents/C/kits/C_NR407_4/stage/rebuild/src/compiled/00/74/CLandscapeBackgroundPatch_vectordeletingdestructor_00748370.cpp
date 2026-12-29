// std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (first at +0), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00748370, 30 bytes, thiscall, `ret 4`. Non-virtual form (a pair has no vftable); compiler-generated. No call, jump or
//   reference reaches it: a pick-any copy that the linker kept.
// Name: FableWin.pdb has this spelling (object debug/tc_stealth.obj, symbol 190); one PDB set is enough. The function stands in the tail of tc_stealth.obj (CTCStealth functions
//   before it), and the pair is the only class of that object in FableWin.pdb that is not polymorphic and has an intelligent pointer at +0: the element of CTCStealth's danger
//   vector. Its copy constructor is 0x00748570.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10, operator delete 0x00BFE9BC.
// Was the generated stand-in ?ScalarDeletingDestructor_00748370@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCStealth.h"
typedef std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> TSelf;

namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
