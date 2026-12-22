// CIntelligentPointer<CThingTrackNode>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit destructor
//   (a call of the out-of-line ~CBaseIntelligentPointer), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$CIntelligentPointer@VCThingTrackNode@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E17C, thiscall, `ret 4`.
// Name: slot 0 of the vftable 0x0125A89C, whose RTTI type descriptor is .?AV?$CIntelligentPointer@VCThingTrackNode@@@@.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, operator delete 0x00BFE9BC. Form of the landed 0x00945D60.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingTrackNode;
namespace {
// Fidelity: scaffolding, not retail: constructing one makes VC7.1 emit this instantiation's vftable and its scalar deleting destructor (the
// row's leaf). Internal to this TU; never called.
void EmitIntelligentPointerDeletingDestructor()
{
    delete new CIntelligentPointer<CThingTrackNode>;
}
}
