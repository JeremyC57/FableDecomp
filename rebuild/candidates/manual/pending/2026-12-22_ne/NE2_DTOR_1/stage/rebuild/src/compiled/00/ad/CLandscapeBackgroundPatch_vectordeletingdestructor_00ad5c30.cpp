// QuadricOptimiserInternals::CUniqueVertex::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00AD4A70, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCUniqueVertex@QuadricOptimiserInternals@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD5C30, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_3d_quadric_optimiser_internals.obj, symbol 1390); one PDB set is enough. No other
//   deleting destructor calls that destructor.
// Callees: ??1CUniqueVertex@QuadricOptimiserInternals@@QAE@XZ 0x00AD4A70, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/QuadricOptimiserTypes.h"

namespace {
void EmitCUniqueVertexDeletingDestructor(QuadricOptimiserInternals::CUniqueVertex* p)
{
    p->~CUniqueVertex();
}
}
