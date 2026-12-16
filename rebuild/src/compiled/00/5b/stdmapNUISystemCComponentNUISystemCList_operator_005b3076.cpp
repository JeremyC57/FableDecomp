// std::map<NUISystem::CComponent*, NUISystem::CList*>::operator[](NUISystem::CComponent* const& __k) -- the value for k, inserting a zero value when missing
// Leaf: ??A?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@std@@QAEAAPAVCList@NUISystem@@ABQAVCComponent@3@@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B3076, 69 bytes, thiscall, `ret 4`, ebp frame.
// Identity (proven): its lower bound 0x005B1DA0 is bound ?_M_lower_bound@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@...; callers CTCInventoryTrade::ConstructNormalShopList / ConstructActual{Sell,Wanted,Buy}InventoryPC / SellItemPC / BuyItem -- Ego_r.pdb CTCInventoryTrade::{Sell,Buy,Wanted}ListsByCategory are map<NUISystem::CComponent*, NUISystem::CList*>.
// Callees: _Rb_tree<...>::_M_lower_bound(const key_type&) const 0x005B1DA0, map::insert(iterator, const value_type&) 0x005B2E8A
//   (out of line; the iterator by value, the result through a hidden pointer).
// Shape (family M152, representative 0x005B3076): STLport 4.6 `iterator __i = lower_bound(__k); if (__i == end() ||
//   key_comp()(__k, (*__i).first)) __i = insert(__i, value_type(__k, _Tp())); return (*__i).second;` -- the pair temporary in
//   the 8-byte frame, the hint iterator copy-constructed in its argument slot, the result homed in the dead k slot.
//   `optimize("s", on)`.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; class CList; }
namespace std {
template NUISystem::CList*& map<NUISystem::CComponent*, NUISystem::CList* >::operator[](NUISystem::CComponent* const&);
}
