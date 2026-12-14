// CPhysicsMesh::GetNumberOfNavigationLineLevels() const -- how many navigation line levels the mesh holds: the element count of
// NavigationLines (CArray<CArray<C2DLineF> >, one line list per level; STLport vector size, (finish - start) / 12)
// Leaf: ?GetNumberOfNavigationLineLevels@CPhysicsMesh@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A73CF0, 25 bytes, thiscall, plain `ret`; no callees.
// Identity (NF394, T3 nf391 q9): (1) Ego_r.pdb ?GetNumberOfNavigationLineLevels@CPhysicsMeshObject@@QBEJXZ 0x00B80500 (8 bytes, `mov ecx,
//   [ecx+4] ; jmp 0x00C12630`) tail-jumps to ?GetNumberOfNavigationLineLevels@CPhysicsMesh@@QBEJXZ 0x00C12630 (lib_physics_mesh_2_
//   navigation.obj); retail 0x00A127C0 is the same 8-byte forwarder and its jump target is this address (the only retail reference).
//   (2) FableWin.pdb 0x033C7680 ?GetNumberOfNavigationLineLevels@CPhysicsMesh@@QBEJXZ calls ?size@?$vector@V?$CArray@VC2DLineF@@@@..@@QBEIXZ
//   on the member; Ego_r.pdb types CPhysicsMesh::NavigationLines CArray<CArray<C2DLineF> >, which the shared header places at +0x48
//   (retail STLport 12-byte vectors), the offset this body reads. Both PDBs: public, const, returns long.
// NF394: was the propagated label "CWorldMap::DrawGetNoMaps" over a local CWorldMap model (?DrawGetNoMaps@CWorldMap@@QAEJXZ, also defined
//   by 0x004FB4B0; the PDB DrawGetNoMaps is the virtual ?DrawGetNoMaps@CWorldMap@@UBEJXZ). Model: the shared engine/CPhysicsMesh.h with
//   the NF394 opt-in FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS (the typed member + this declaration).
// Coordinator fix (pass 33 rows kit g13, route R-LNK2005-HEADER, 2026-12-14): a user that sees this body inline emits its out-of-line
//   copy as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x00A74180 (which needs the body: declared only it
//   DIFFERs) gave LNK2005 in the real link. The body now lives in the shared engine/CPhysicsMeshGetNumberOfNavigationLineLevels.h (0x00A74180's text, the same
//   statements as this row's), and this row emits the one pick-any COMDAT through an anonymous-namespace helper that names its own
//   leaf (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-11-20 / 2026-12-08 B12A 1: a self-address helper is allowed).
//   Was: the same body as a strong out-of-line definition (4 lines).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#include "engine/CPhysicsMesh.h"

#include "engine/CPhysicsMeshGetNumberOfNavigationLineLevels.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x00A73CF0 is that out-of-line copy). Internal to this TU; never called.
typedef long (CPhysicsMesh::*OwnerFn)() const;
OwnerFn ReferenceOwner() { return &CPhysicsMesh::GetNumberOfNavigationLineLevels; }
}
