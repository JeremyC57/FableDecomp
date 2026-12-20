// CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset(NHitLocations::CPhysicalPrimitiveBase*) -- drop the shared count block (destroying the object on last reference), then adopt the new object
// Leaf: ?Reset@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067FC10, oracle length 103 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Intrusive-count smart pointer {object, count block}: the 12-byte count block holds the
// reference count, the per-type destroy function (0x0067F650, called with the object in ecx)
// and the object. Reset() decrements the old block (re-reading it after the decrement: the count
// is touched through a reference), destroys + frees it on zero, then adopts the new object by
// allocating a fresh block (operator new @ 0x00BFEA1A, null-checked; delete @ 0x00BFE9BC).
// One of 74 bodies of this shape.
// Naming (NF282, 2026-11-22): the count block's deleter 0x0067F650 now binds its PDB spelling ?DeleteData@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@SIXPAX@Z (FableWin.pdb name set;
//   retail stores 0x0067F650 as the count block's DeleteFunc here), declared by the shared engine/CCountedPointer.h under FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (only its
//   address is stored here, T is only declared); was the free stand-in ?Destroy_0067f650@@YIXPAX@Z. Object otherwise unchanged.
// Names (CX1 CX1_CPTR_2, link-first group 1): FableWin.pdb ?Reset@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@@Z
//   (one PDB); its retail caller 0x0067F810 CPhysicalPrimitiveInit::SetPPrimitiveFromType calls it (PPrimitive is CCountedPointer<NHitLocations::
//   CPhysicalPrimitiveBase>, Ego_r CPhysicalPrimitiveInit), and the count block stores DeleteData 0x0067F650 of the same T. Was the stand-in
//   CCountedPointer_0067f650::Reset on a local count-block model.
// Form: the shared engine/CCountedPointer.h member, explicitly instantiated. The plain `template void ...::Reset` (the sibling rows' form, e.g.
//   0x004452E0) also emits ReleaseData's in-class body as a pick-any COMDAT: its /O2 bytes (53) differ from the size-form ReleaseData home
//   0x0044F3B2 (44), a new differing definer of a proven spelling. Coordinator ruling (2026-12-20, one-row pilot): the guarded opt-in
//   FABLE_RETAIL_CCOUNTEDPOINTER_RESET_OWN_RELEASE writes the default release in Reset's body (fitted text: retail most likely wrote the plain
//   ReleaseData() call), with ReleaseData declared only (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY). Same expanded bytes.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_OWN_RELEASE
#include "engine/CCountedPointer.h"
namespace NHitLocations { class CPhysicalPrimitiveBase; }

template void CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset(NHitLocations::CPhysicalPrimitiveBase*);
