// std::_List_base<CCountedPointer<CVillageTaskHorn> >::clear() -- destroy every node's counted pointer (~CCountedPointer @ 0x0065D5A0, out
//   of line), free the node, re-link the head to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FE69, oracle length 49 bytes.
// Retail bytes:  push esi ; push edi ; mov edi,ecx ; mov eax,[edi] ; mov esi,[eax] ; cmp esi,eax ; je E ; push ebx ; L: mov ebx,esi ; mov esi,[esi] ; lea ecx,[ebx+0x8] ; call ~CCountedPointer<CVillageTaskHorn> ; push ebx ; call free ; cmp esi,[edi] ; pop ecx ; jne L ; pop ebx ; E: mov eax,[edi] ; mov [eax],eax ; mov edi,[edi] ; mov [edi+4],edi ; pop edi ; pop esi ; ret
// STLport 4.6 _list.c _List_base::clear (the head re-read from `this` each iteration, the cursor advanced before the old node's value
// is destroyed, free @ 0x00BFEA14 with the argument popped into ecx: a size TU), then the head linked to itself.
// wfr3 C02 (u33): was the stand-in ?clear@CRetailList_CValue_0065d5a0@@QAEXXZ over local list / 4-byte value models. Identity: the value
//   destructor 0x0065D5A0 is Ego_r.pdb ??1?$CCountedPointer@VCVillageTaskHorn@@@@QAE@XZ (the tracker's PDB spelling of that target, the
//   landed 0x0065D5A0 self). Shape: the header's STLport _List_base::clear, visible but kept out of line (FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE),
//   explicitly instantiated; the element destructor stays out of line through a declaration-only explicit specialization.
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#pragma optimize("s",on)
class CVillageTaskHorn;
template<> CCountedPointer<CVillageTaskHorn>::~CCountedPointer();   // 0x0065D5A0
template void std::_List_base<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn> > >::clear();
