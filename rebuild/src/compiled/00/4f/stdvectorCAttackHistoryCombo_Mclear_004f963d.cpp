// std::vector<CAttackHistoryCombo>::_M_clear() -- STLport: destroy [start, finish), then release the block
// Leaf: ?_M_clear@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F963D, 35 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
// Callees: __destroy_aux(start, finish, __false_type()) 0x004E41C0 (`__fastcall`, the empty tag by reference), then `if (start) free(start)` 0x00BFEA14.
// Callers: the same vector's _M_insert_overflow 0x006DCA50 and operator= 0x004F932C. The element is {vector<pair<EAttackHistoryType, EDamageAttribute> >
//   AttackCombo +0, float Multiplier +0x0C}, 16 bytes with the 12-byte STLport vector.
// Shape: STLport 4.x `_M_clear() { _Destroy(_M_start, _M_finish); _M_end_of_storage.deallocate(..); }`; _Destroy is forced inline (the size code otherwise keeps
//   it out of line), __destroy_aux is only declared. Both are switches of stlport/fable_containers.h.
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/CAttackHistoryCombo.h"
#pragma optimize("s", on)
template void std::vector<CAttackHistoryCombo>::_M_clear();
