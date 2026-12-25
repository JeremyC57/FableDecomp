// std::_List_base<CCountedPointer<CVillageTaskPatrol> >::clear() -- destroy every node's value (@ 0x0065D507), free the node, re-link the head to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FE9A, oracle length 49 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,ecx ; mov eax,[edi] ; mov esi,[eax] ; cmp esi,eax ; je E ; push ebx ; L: mov ebx,esi ; mov esi,[esi] ; lea ecx,[ebx+0x8] ; call ~CCountedPointer 0x0065D507 ; push ebx ; call free ; cmp esi,[edi] ; pop ecx ; jne L ; pop ebx ; E: mov eax,[edi] ; mov [eax],eax ; mov edi,[edi] ; mov [edi+4],edi ; pop edi ; pop esi ; ret
// It walks from head->next to the head (re-read from
// `this` each iteration), advancing the cursor before the old node's value is destroyed
// (@ 0x0065D507) and the node freed (free @ 0x00BFEA14, the argument popped into ecx: a size
// TU), then links the head to itself.
// Naming (NF180, 2026-11-20): the node value is the shared CCountedPointer<CVillageTaskPatrol>
//   (engine/CCountedPointer.h, FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY: the destructor called out of line), so the call binds
//   ??1?$CCountedPointer@VCVillageTaskPatrol@@@@QAE@XZ, the spelling the self row 0x0065D507 defines (FableWin.pdb).
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x0065FE69 of the same function)
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#pragma optimize("s",on)
class CVillageTaskPatrol;
template void std::_List_base<CCountedPointer<CVillageTaskPatrol>, std::allocator<CCountedPointer<CVillageTaskPatrol> > >::clear();
