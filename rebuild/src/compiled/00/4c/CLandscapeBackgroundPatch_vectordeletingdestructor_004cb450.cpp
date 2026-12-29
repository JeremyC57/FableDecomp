// std::pair<CIntelligentPointer<CThing>, CTCBase*>::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (first at +0), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CB450, 30 bytes, thiscall, `ret 4`. Non-virtual form (a pair has no vftable); compiler-generated. No call, jump or
//   reference reaches it: a pick-any copy that the linker kept.
// Name: compiler-made, in no PDB; the class follows from the object. The function stands in the tail of thing.obj (CThing::ConstructFromLevelScript 0x004CAA00 before it, the deleting destructor of
//   NTCMessages::CMessageClearPrimitives 0x004CB780 behind it). The only class of thing.obj in FableWin.pdb that is not polymorphic and has an intelligent pointer at +0 is this pair
//   (symbol 99, public ??1?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@XZ, the element of CThing::TCsToBeRemoved, 0x013B8A24, the
//   list of the components to be removed; its dynamic initializer is symbol 585 of the same object).
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10, operator delete 0x00BFE9BC.
// Was the generated stand-in ?ScalarDeletingDestructor_004cb450@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CTCBase;
typedef std::pair<CIntelligentPointer<CThing>, CTCBase*> TSelf;

namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
