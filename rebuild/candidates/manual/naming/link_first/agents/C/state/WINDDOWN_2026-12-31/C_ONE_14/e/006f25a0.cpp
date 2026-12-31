// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __true_type&, size_type fill_len, bool atend) -- (vector<CUnprovenElement_006f25a0*>) STLport POD growth insert: allocate size + max(size, fill_len) elements, memmove the head, write fill_len copies of x, memmove the tail unless atend, free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@PAVCProng@CDefendingCombatantInfo@@V?$allocator@PAVCProng@CDefendingCombatantInfo@@@std@@@std@@IAEXPAPAVCProng@CDefendingCombatantInfo@@ABQAV34@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F25A0, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CUnprovenElement_006f25a0*` -- DESCRIPTIVE element type: `CUnprovenElement_006f25a0*` is a placeholder for an unidentified 4-byte pointer element; evidence: callers (CCombatManager::GetPreferredPos 0x006EA770's helper 0x006EAA90, CMusicManager::ResetMusicEntriesOffsets, a tree helper) do not name the element.
//   Family F005 (40 byte-identical bodies, each its own COMDAT next to the TU that first instantiated it): the manifest
//   label "Vector_InsertN" is propagated and behavioural. STLport 4.6 `vector<_Tp>::_M_insert_overflow(pos, x,
//   const __true_type&, fill_len, atend)` (the protected POD overload, defined in the class body) verbatim.
// Callees: malloc 0x00BFEA0E (allocator::allocate), memmove 0x00BFEAE6 (__copy_trivial, head and tail), free 0x00BFEA14
//   (_M_clear's deallocate behind its null test).
// Shape: speed TU (the fill loop head aligned with `lea esp,[esp]`): `(max)` through its references (`lea ecx,[esp+20h]` /
//   `jb` / `lea ecx,[esp+0Ch]`), new_start homed in the dead fill_len slot and len in the pushed-ecx local, the fill
//   re-reading x through its reference each pass, then `_M_clear()` and `_M_set()`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CDefendingCombatantInfo.h"
#include "stlport/fable_containers.h"
template void std::vector<CDefendingCombatantInfo::CProng*>::_M_insert_overflow(CDefendingCombatantInfo::CProng**, CDefendingCombatantInfo::CProng* const&, const std::__true_type&, unsigned int, bool);
