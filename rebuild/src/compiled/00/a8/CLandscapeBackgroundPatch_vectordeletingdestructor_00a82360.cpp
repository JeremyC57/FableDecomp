// CNavConnectorNode::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00A780B0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCNavConnectorNode@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A82360, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_nav_quad_tree.obj, symbol 705); one PDB set is enough. No other deleting destructor calls
//   that destructor.
// Callees: ??1CNavConnectorNode@@QAE@XZ 0x00A780B0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavConnectorNode.h"

namespace {
void EmitCNavConnectorNodeDeletingDestructor(CNavConnectorNode* p)
{
    p->~CNavConnectorNode();
}
}
