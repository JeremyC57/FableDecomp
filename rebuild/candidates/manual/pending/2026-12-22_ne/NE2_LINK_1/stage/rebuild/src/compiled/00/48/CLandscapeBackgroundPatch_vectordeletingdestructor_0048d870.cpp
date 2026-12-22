// CHeroLogBook::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0048D7C0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCHeroLogBook@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D870, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/player.obj, symbol 539); one PDB set is enough.
// Callees: ??1CHeroLogBook@@QAE@XZ 0x0048D7C0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL
#include "engine/CHeroLogBook.h"

namespace {
void EmitCHeroLogBookDeletingDestructor(CHeroLogBook* p)
{
    p->~CHeroLogBook();
}
}
