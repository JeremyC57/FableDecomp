// std::vector<CDefPointer<const CHeroAbilityDef> >::push_back(const CDefPointer<const CHeroAbilityDef>& x) -- STLport append: add-ref copy into the spare slot, else grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@QAEXABV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FA3A5, 56 bytes, `ret 4`; callers: four sites in
//   CTCInventoryAbilities::GetPrioritisedAbilityDefs 0x005F4B30 (landed; it declares this push_back at 0x005FA3A5).
// Callee: _M_insert_overflow(position, x, const __false_type&, fill_len, atend) 0x005FA10A (this chunk).
// Shape: the header's STLport push_back, explicitly instantiated; size TU that keeps the frame pointer; _M_insert_overflow is declared only.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
#pragma optimize("y", off)
#pragma optimize("s", on)
template void std::vector<CDefPointer<const CHeroAbilityDef> >::push_back(const CDefPointer<const CHeroAbilityDef>&);
