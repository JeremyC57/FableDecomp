// std::deque<ETutorialCategory>::_M_push_back_aux_v(const ETutorialCategory& value) -- STLport deque push_back slow path: grow the map if no slot is left past the finish node, allocate the next 0x80-byte node, construct the value at the old finish and move finish to the new node
// Leaf: ?_M_push_back_aux_v@?$deque@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@IAEXABW4ETutorialCategory@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004127E0, 101 bytes. Callees: deque::_M_reallocate_map(1,
// false) 0x00411630 (manifest Std_Deque_Resize_WithGap), malloc 0x00BFEA0E (the node allocator:
// 0x80 bytes = 32 four-byte elements).
//
// Retail bytes:  mov eax,[value] ; push esi ; mov esi,ecx ; mov ecx,[esi+0x1c] ; mov edx,[esi+0x24] ;
//   push edi ; mov edi,[eax] ; sub ecx,[esi+0x20] ; sar ecx,2 ; sub edx,ecx ; cmp edx,2 ; jae K ;
//   push 0 ; push 1 ; mov ecx,esi ; call _M_reallocate_map ; K: push 0x80 ; call malloc ;
//   mov ecx,[esi+0x1c] ; mov [ecx+4],eax ; mov eax,[esi+0x10] ; add esp,4 ; test eax,eax ; je N ;
//   mov [eax],edi ; N: <_M_set_node(node + 1): node, first, last = first + 0x80> ;
//   mov edx,[esi+0x14] ; pop edi ; mov [esi+0x10],edx ; pop esi ; ret 4
// STLport 4.x `_M_push_back_aux_v`: `value_type t_copy = t; _M_reserve_map_at_back(); *(_M_finish._M_node
// + 1) = _M_allocate_node(); _Construct(_M_finish._M_cur, t_copy); _M_finish._M_set_node(_M_finish._M_node
// + 1); _M_finish._M_cur = _M_finish._M_first;` (no EH frame: the TU has no /EHsc, so the
// _STLP_TRY/_STLP_UNWIND pair is empty). _M_reserve_map_at_back(1) is inlined here (`nodes + 1 >
// _M_map_size - (_M_finish._M_node - _M_map)` -> `cmp edx,2 ; jae`), unlike the size-TU twin
// CDwordDeque::_M_push_back_aux_v 0x0059B576 which calls it. The element is ETutorialCategory: the
// only direct caller is CUserProfileManager::GiveTutorialForCategory (0x0040BB16), whose inline
// push_back fast path writes the deque at CUserProfileManager+0x98 (PendingTutorialCategories);
// 0x004129E0 / 0x00412C00 tail-jump here. The manifest name Std_Deque_PushBack_ChunkAlloc is descriptive.
// Naming (PLAN7 Q2 PILOT-T2): was a row-local CRetailDeque<ETutorialCategory> model. Now the shared stlport/fable_deque.h deque (the
//   0x0059B576 recipe: FABLE_STLPORT_DEQUE_PUSH_BACK + _AUX_NOINLINE), so the self is the protected STLport member that the landed
//   caller 0x0040B790 already binds (?_M_push_back_aux_v@?$deque@..@std@@IAEXABW4ETutorialCategory@@@Z), and the callee is the protected
//   _M_reallocate_map of 0x00411630.
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_STLPORT_DEQUE_PUSH_BACK_AUX_NOINLINE
#include "stlport/fable_deque.h"
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26                 // the Ego_d enum (no other definition of ETutorialCategory)
#include "engine/ETutorialCategory.h"

template void std::deque<ETutorialCategory>::_M_push_back_aux_v(const ETutorialCategory& t);
