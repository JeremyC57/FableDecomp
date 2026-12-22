// CAnimateThing::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0070BA90, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAnimateThing@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070BB60, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_animation_complex.obj, symbol 11); one PDB set is enough.
// Callees: ??1CAnimateThing@@QAE@XZ 0x0070BA90, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CANIMATETHING_DTOR_DECL
#include "engine/CAnimateThing.h"

namespace {
void EmitCAnimateThingDeletingDestructor(CAnimateThing* p)
{
    p->~CAnimateThing();
}
}
