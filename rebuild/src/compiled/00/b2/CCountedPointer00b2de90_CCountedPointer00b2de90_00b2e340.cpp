// Leaf: ??0?$CCountedPointer@VCGraphicBankStateBlock@@@@QAE@PAVCGraphicBankStateBlock@@@Z
// CCountedPointer<CGraphicBankStateBlock>::CCountedPointer(T*) -- adopt the object: null-checked count block with the per-type destroy function
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2E340, oracle length 78 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
// Constructor of the intrusive-count smart pointer {object, count block}: stores the object,
// then for a non-null object allocates the 12-byte block {1, destroy fn 0x00B2DE90, object}
// (operator new @ 0x00BFEA1A, null-checked), else leaves the block pointer null. Named like the
// Reset family (unique manifest label, else the destroy function). One of 21 bodies.
// Naming (MC3_DELDATA_2): the count block's deleter 0x00B2DE90 binds its PDB spelling ?DeleteData@?$CCountedPointer@VCGraphicBankStateBlock@@@@SIXPAX@Z (now a landed row),
//   declared by the shared engine/CCountedPointer.h under FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (only its address is stored here, T is only
//   declared); was the free stand-in ?Destroy_00b2de90@@YIXPAX@Z. Same pattern as the landed 0x0065E198. Object otherwise unchanged.
// Respell (LF2_CPTRCTOR_1): was the stand-in self ??0CCountedPointer_00b2de90@@QAE@PAX@Z (a local {object, block} model). Now the in-class
//   (T*) constructor of the shared engine/CCountedPointer.h, explicitly instantiated for T = CGraphicBankStateBlock (pick-any COMDAT, `ret 4`).
// T = CGraphicBankStateBlock, proven by: (1) the count block stores 0x00B2DE90, the landed row ?DeleteData@?$CCountedPointer@VCGraphicBankStateBlock@@@@SIXPAX@Z,
//   which only CCountedPointer<CGraphicBankStateBlock>::CCountedPointer(T*) stores; (2) FableWin.pdb 0x02D8ED80 names ??0?$CCountedPointer@VCGraphicBankStateBlock@@@@QAE@PAVCGraphicBankStateBlock@@@Z.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CGraphicBankStateBlock;
template CCountedPointer<CGraphicBankStateBlock>::CCountedPointer(CGraphicBankStateBlock*);
