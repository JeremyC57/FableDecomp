// NHitLocations::CPhysicalPrimitiveMesh::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCPhysicalPrimitiveMesh@NHitLocations@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067F7B0, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0125B9B0, RTTI .?AVCPhysicalPrimitiveMesh@NHitLocations@@, the only RTTI class table that points here; the spelling is in Ego_r.pdb (FableWin.pdb has the ??_E alias).
//   RTTI bases: .?AVCPhysicalPrimitiveBase@NHitLocations@@.
// Shape: only CPhysicalPrimitiveBase has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0125B97C; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit OWNNAMES_DELDTOR_1): the self was ??_GCPhysicalPrimitiveBase@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; never called.
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace {
// Fidelity: scaffolding, not retail.
void EmitMeshDeletingDestructor(const NHitLocations::CPhysicalPrimitiveMesh* p)
{
    delete new NHitLocations::CPhysicalPrimitiveMesh(*p);
}
}
