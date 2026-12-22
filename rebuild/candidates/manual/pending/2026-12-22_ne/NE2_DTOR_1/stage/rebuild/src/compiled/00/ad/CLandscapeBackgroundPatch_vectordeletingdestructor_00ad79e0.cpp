// QuadricOptimiserInternals::COptimisedSubMesh::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00AD7260, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCOptimisedSubMesh@QuadricOptimiserInternals@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD79E0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_3d_quadric_optimiser_internals.obj, symbol 1394); one PDB set is enough. No other
//   deleting destructor calls that destructor.
// Callees: ??1COptimisedSubMesh@QuadricOptimiserInternals@@QAE@XZ 0x00AD7260, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#define FABLE_RETAIL_CCHARSTRING
#include "engine/COptimisedSubMesh.h"

namespace {
void EmitCOptimisedSubMeshDeletingDestructor(QuadricOptimiserInternals::COptimisedSubMesh* p)
{
    p->~COptimisedSubMesh();
}
}
