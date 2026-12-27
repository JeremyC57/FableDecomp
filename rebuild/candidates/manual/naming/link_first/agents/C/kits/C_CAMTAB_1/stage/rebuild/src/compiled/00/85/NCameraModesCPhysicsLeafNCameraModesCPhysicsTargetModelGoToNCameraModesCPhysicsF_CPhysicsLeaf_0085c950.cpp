// NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo,NCameraModes::CPhysicsForceModelRigid,NCameraModes::CPhysicsCoordRigid>::CPhysicsLeaf(NCameraModes::CBase&, const CGameCameraManager&) -- camera physics leaf: bind owner and camera manager, then create its force model and coordinate model on the owner's go-to state
// Leaf: ??0?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelRigid@2@VCPhysicsCoordRigid@2@@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085C950, 172 bytes (+4 int3 padding), `__fastcall`, `ret 8`. FableWin.pdb:
//   ??0?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelRigid@2@VCPhysicsCoordRigid@2@@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@@Z.
// Callees: operator new @ 0x00BFEA1A (x2), CPhysicsForceModelBase(CBase&, const CGameCameraManager&, CPhysicsState&) @ 0x00850410,
//   ~CPhysicsForceModelBase @ 0x00850360 (non-virtual, out of line), operator delete @ 0x00BFE9BC. Callers: 0x0085C7EC ...
// Vtables: leaf 0x01276AEC, CPhysicsForceModelRigid 0x01276AC8, CPhysicsCoordRigid 0x01276AC0. Label: the catalog names the GotoOutsideSimple/Cartesian instantiation; the vtables (rtti-vtables.tsv: CPhysicsForceModelRigid 0x01276AC8, CPhysicsCoordRigid 0x01276AC0) make it the Rigid/Rigid one.
// Layout (Ego_r.pdb, 20 bytes): CSubComponentBase {vptr, Owner +4, CameraManager +8}, scoped_ptr<CPhysicsForceModelBase>
//   OurForce +0xC, scoped_ptr<CPhysicsCoordModelBase> OurCoords +0x10. The force model is 0xAC bytes in retail (its own
//   ctor is inline: the base ctor call, then its vtable store); the coordinate model is 16 bytes {vptr, state +4,
//   owner +8, manager +0xC} built inline. The state both models follow is the owner's member at +0x54 (retail offset;
//   the PDB's NCameraModes::CBase places GoTo at +0x68), read back through this->Owner once.
// Shape: the root base's two stores come before the leaf's vtable store (the root's own vtable store is dead), the
//   scoped pointers' inline ctors zero them; reset(p) is `T* old = ptr; ptr = p; delete old;` -- the force model's
//   delete is null test + dtor + operator delete, the coordinate model (trivial dtor) is a bare operator delete.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_DECL_PASS30
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_ATTRACTORS
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_POTENTIAL_OUT_OF_CLASS
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CPhysicsForceModelRigid.h"
#include "engine/NCameraModes_CPhysicsCoordRigid.h"
#include "engine/NCameraModes_CPhysicsLeaf.h"

template NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelRigid,
    NCameraModes::CPhysicsCoordRigid>::CPhysicsLeaf(NCameraModes::CBase&, const CGameCameraManager&);

namespace {
// Scaffolding, not retail: with this explicit call the compiler emits the destructor and expands it in the deleting destructor.
// Internal to this file; never called.
typedef NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelRigid, NCameraModes::CPhysicsCoordRigid> CLeaf;
void ReferenceDestructor(CLeaf& a) { a.CLeaf::~CLeaf(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
