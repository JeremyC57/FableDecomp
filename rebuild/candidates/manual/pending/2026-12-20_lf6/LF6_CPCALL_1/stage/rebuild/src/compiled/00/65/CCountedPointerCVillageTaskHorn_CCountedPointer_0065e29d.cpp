#pragma optimize("s",on)
// Leaf: ??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z
// Inline-budget: #pragma optimize("s",on) -- kept from the HEAD row (not new in this kit): retail emits the size-optimised 62-byte body; the /O2 instantiation is 78 bytes (DIFFER(78v62), LF2_CPTRCTOR_1 probe), so the TU keeps its size mode.
// CCountedPointer<CVillageTaskHorn>::CCountedPointer(T*) -- adopt the object: null-checked count block with the per-type destroy function
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065E29D, oracle length 62 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
// Constructor of the intrusive-count smart pointer {object, count block}: stores the object,
// then for a non-null object allocates the 12-byte block {1, destroy fn 0x0065D29B, object}
// (operator new @ 0x00BFEA1A, null-checked), else leaves the block pointer null. Named like the
// Reset family (unique manifest label, else the destroy function). One of 15 bodies.
// Naming (MC3_DELDATA_2): the count block's deleter 0x0065D29B binds its PDB spelling ?DeleteData@?$CCountedPointer@VCVillageTaskHorn@@@@SIXPAX@Z (now a landed row),
//   declared by the shared engine/CCountedPointer.h under FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (only its address is stored here, T is only
//   declared); was the free stand-in ?Destroy_0065d29b@@YIXPAX@Z. Same pattern as the landed 0x0065E198. Object otherwise unchanged.
// Respell (LF6_CPCALL_1, prepared in LF2_CPTRCTOR_1): was the stand-in self ??0CCountedPointer_0065d29b@@QAE@PAX@Z (a local {object, block} model). Now the in-class
//   (T*) constructor of the shared engine/CCountedPointer.h, explicitly instantiated for T = CVillageTaskHorn (pick-any COMDAT, `ret 4`).
// T = CVillageTaskHorn, proven by: (1) the count block stores 0x0065D29B, the landed row ?DeleteData@?$CCountedPointer@VCVillageTaskHorn@@@@SIXPAX@Z,
//   which only CCountedPointer<CVillageTaskHorn>::CCountedPointer(T*) stores; (2) Ego_r.pdb 0x0069F5CC + FableWin.pdb 0x0216DCCE names ??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CVillageTaskHorn;
template CCountedPointer<CVillageTaskHorn>::CCountedPointer(CVillageTaskHorn*);
