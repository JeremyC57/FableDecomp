// sort_heap<pair*> -- pop_heap until one element remains: swap the last into the front slot's value, copy the first to the back, __adjust_heap @ 0x0088CA20 from hole 0 (8-byte pairs with a user copy constructor, comparator by value)
// Leaf: ??$sort_heap@PAU?$pair@JPAVCAIStateGroupBase@@@std@@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@std@@YIXPAU?$pair@JPAVCAIStateGroupBase@@@0@0V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088CEA0, oracle length 96 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push ebp ; push esi ; push edi ; mov edi,ecx ; mov eax,edx ; sub eax,edi ; and eax,-8 ; cmp eax,8 ; jle R ; mov ebp,[pred] ; mov ebx,8 ; lea esi,[edx-8] ; sub ebx,edi ; L: mov eax,[edi] ; mov ecx,[esi] ; mov edx,[esi+4] ; mov [esi],eax ; mov eax,[edi+4] ; push ebp ; mov [esi+4],eax ; sub esp,8 ; mov eax,esp ; mov [eax],ecx ; lea ecx,[ebx+esi-8] ; sar ecx,3 ; mov [eax+4],edx ; push ecx ; xor edx,edx ; mov ecx,edi ; call _Adjust_heap ; sub esi,8 ; lea edx,[ebx+esi] ; and edx,-8 ; cmp edx,8 ; jg L ; R: pop edi ; pop esi ; pop ebp ; pop ebx ; ret 4
// STLport `sort_heap`: while more than one element remains, `__pop_heap` moves the last element's
// value aside (copied into the reserved argument slot: the pair has a user copy constructor),
// copies the front to the back and re-sifts from hole 0 through the out-of-line __fastcall
// `__adjust_heap` @ 0x0088CA20 (first in ecx, hole in edx, bottom count, the value, the
// comparator by value), then `--last`. The byte-count form (`and -8 ; cmp 8`) is VC's lowering
// of `1 < last - first`. The manifest label is propagated; the pair's members are modelled as
// dwords. One of 8 bodies of this shape.
// Fixed (rename1, 2026-10-24): comments only -- retail STL is STLport 4.x (`sort_heap` / `__pop_heap` /
//   `__adjust_heap`), not Dinkumware (`_Sort_heap` / `_Adjust_heap`); bytes unchanged.
// PLAN5 round 22 (agent B, kit P4B_R22A): the local element / comparator / heap-helper models are retired. The row is the STLport
//   4.6 sort_heap template by explicit instantiation on the shared headers (STLP_SORT_HEAP_BODY: __pop_heap / __pop_heap_aux / pop_heap inline over the out-of-line __fastcall __adjust_heap (declared only)),
//   as the NF87 row 0x00AF3770; its own spelling is the ??$ template one its partial_sort caller binds. Leaf COMDAT equal to HEAD.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#include "stlport/fable_containers.h"
#include "engine/CKeyPairCompareGreater.h"
class CAIStateGroupBase;
template void __fastcall std::sort_heap(std::pair<long,CAIStateGroupBase* >*,std::pair<long,CAIStateGroupBase* >*,CKeyPairCompareGreater<long,CAIStateGroupBase* >);
