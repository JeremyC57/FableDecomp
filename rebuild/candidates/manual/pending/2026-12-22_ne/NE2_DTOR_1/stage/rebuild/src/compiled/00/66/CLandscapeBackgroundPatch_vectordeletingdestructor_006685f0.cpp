// CCreatureInteraction::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x008631A0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureInteraction@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006685F0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/thing_creature_base.obj, symbol 497); one PDB set is enough. No other deleting destructor calls
//   that destructor.
// Callees: ??1CCreatureInteraction@@QAE@XZ 0x008631A0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL
#include "engine/CCreatureInteraction.h"

namespace {
void EmitCCreatureInteractionDeletingDestructor(CCreatureInteraction* p)
{
    p->~CCreatureInteraction();
}
}
