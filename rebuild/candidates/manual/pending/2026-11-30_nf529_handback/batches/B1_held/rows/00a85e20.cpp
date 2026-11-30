// CNavQuadTree::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCNavQuadTree@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A85E20, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129DE64, whose RTTI type
//   descriptor is .?AVCNavQuadTree@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): FableWin.pdb ??_GCNavQuadTree@@UAEPAXI@Z; Ego_r.pdb ??_ECNavQuadTree@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CNavQuadTree_scalar_deleting_destructor@@YIPAXPAVCNavQuadTree@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CNavQuadTree.h under the existing opt-in(s) FABLE_RETAIL_CNAVQUADTREE, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCNavQuadTreeDeletingDestructor()
{
    delete new CNavQuadTree;
}
}
