// std::__unguarded_linear_insert over (priority, state group)
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@JPAVCAIStateGroupBase@@@std@@U12@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@std@@YIXPAU?$pair@JPAVCAIStateGroupBase@@@0@U10@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088C780, length 52 bytes (+ int3 padding), `ret 0Ch`.
// Identity: one caller, 0x0088CD88 in the __linear_insert 0x0088CD30 of the same 8-byte sort family as the landed
//   __push_heap 0x0088C7C0, _Adjust_heap 0x0088CA20, __insertion_sort 0x0088CE60 and sort 0x0088D130 (CVectorMap Sort
//   0x0088D1B0). The catalog label "RBTree_InsertBefore" is wrong. Element and comparator follow the landed 0x0088C7C0
//   model (descriptive names): a { long key, dword value } pair under a SIGNED greater-key comparator.
// Shape: STLport 4.x `__unguarded_linear_insert(last, val, comp)` in a /Gr TU (`__fastcall`: last in ecx, the 8-byte
//   value and the empty comparator by value on the stack, `ret 0Ch`); val.key stays in edx (`cmp edx,[next] ; jle`),
//   each shifted pair goes through esi, val.m_value is read from its slot for the final store.
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "stlport/fable_containers.h"
#include "engine/CKeyPairCompareGreater.h"
class CAIStateGroupBase;
typedef std::pair<long, CAIStateGroupBase*> TElem;
typedef CKeyPairCompareGreater<long, CAIStateGroupBase*> TGreater;
template void __fastcall std::__unguarded_linear_insert(TElem*, TElem, TGreater);
