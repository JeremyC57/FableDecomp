// CTCLightningNode::CLightningBranch::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x007F2360, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCLightningBranch@CTCLightningNode@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F3DC0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_lightning_orb.obj, symbol 59); one PDB set is enough. No other deleting destructor calls
//   that destructor.
// Callees: ??1CLightningBranch@CTCLightningNode@@QAE@XZ 0x007F2360, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCLIGHTNINGNODE_FRAMEUPDATE
#define FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCLightningNode.h"

namespace {
void EmitCLightningBranchDeletingDestructor(CTCLightningNode::CLightningBranch* p)
{
    p->~CLightningBranch();
}
}
