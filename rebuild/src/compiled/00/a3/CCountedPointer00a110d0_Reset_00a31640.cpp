// CCountedPointer<CContainmentVolume>::Reset(CContainmentVolume* data) -- drop the shared count block (destroying the object on last reference), then adopt the new object
// Leaf: ?Reset@?$CCountedPointer@VCContainmentVolume@@@@QAEXPAVCContainmentVolume@@@Z
// Name fix (PLAN3 S2_CVR, as 0x00A2E9A0 binds it): FableWin.pdb Debug\lib_3d_mesh_stats.obj proc 73 is
//   ?Reset@?$CCountedPointer@VCContainmentVolume@@@@QAEXPAVCContainmentVolume@@@Z, and Ego_r.pdb Release\lib_3d_mesh_stats.obj proc 43 is the
//   undecorated "CCountedPointer<CContainmentVolume>::Reset" in the same object (its decorated column names another instantiation,
//   ?Reset@?$CCountedPointer@VCEnginePrimitiveManagerWeatherMask@@@@..., a folded body). Was the stand-in CCountedPointer_00a110d0::Reset(void*) with a local
//   count-block model. Now engine/CCountedPointer.h's default Reset, explicitly instantiated (the 0x00AECCC0 recipe: ReleaseData expanded,
//   Data = data, the count block re-reads Data through `this`; a failed new leaves Info 0), a pick-any COMDAT byte- and relocation-identical
//   to the copy 0x00A2E9A0 emits from the same header text. FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the ReleaseData COMDAT this TU
//   also emits equal its home 0x00824390 (the Reset bytes do not change); DELETEDATA_DECL_ONLY leaves the stored deleter 0x00A110D0 external.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A31640, oracle length 103 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Intrusive-count smart pointer {object, count block}: the 12-byte count block holds the
// reference count, the per-type destroy function (0x00A110D0, called with the object in ecx)
// and the object. Reset() decrements the old block (re-reading it after the decrement: the count
// is touched through a reference), destroys + frees it on zero, then adopts the new object by
// allocating a fresh block (operator new @ 0x00BFEA1A, null-checked; delete @ 0x00BFE9BC). The
// instantiation is named from the manifest label when unique, else from the destroy function.
// One of 121 bodies of this shape (the batch note; the body is now the shared header's).
// Naming (NF282, 2026-11-22): the count block's deleter 0x00A110D0 now binds its PDB spelling ?DeleteData@?$CCountedPointer@VCContainmentVolume@@@@SIXPAX@Z (FableWin.pdb name set;
//   retail stores 0x00A110D0 as the count block's DeleteFunc here), declared by the shared engine/CCountedPointer.h under FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (only its
//   address is stored here, T is only declared); was the free stand-in ?Destroy_00a110d0@@YIXPAX@Z. Object otherwise unchanged.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CContainmentVolume;

template void CCountedPointer<CContainmentVolume>::Reset(CContainmentVolume*);
