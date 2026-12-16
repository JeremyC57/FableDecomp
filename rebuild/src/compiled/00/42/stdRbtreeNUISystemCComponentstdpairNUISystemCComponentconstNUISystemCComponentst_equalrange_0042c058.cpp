// std::_Rb_tree<NUISystem::CComponent*, pair<NUISystem::CComponent* const, NUISystem::CComponent*>, _Select1st<...>,
//   less<NUISystem::CComponent*>, allocator<...> >::equal_range(const key_type&) -- the [lower_bound, upper_bound) pair for a key
// Leaf: ?equal_range@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@U12@@2@ABQAVCComponent@NUISystem@@@Z
// Retail: Fable.exe @ 0x0042C058, 42 bytes, `ret 8` (hidden pair return slot + key). The body calls _M_upper_bound
// (0x0042AEB5) then _M_lower_bound (0x0042AE90) -- right-to-left argument evaluation of `pair(lower_bound(k),
// upper_bound(k))` -- and stores them as {first, second}. Both helpers compare the key unsigned (`jb` / `jae`) at node +0x10.
// Identity: the tree behind CTCInventoryTrade::ItemBuyLists / ItemSellLists (struct_layouts_egor: map<NUISystem::CComponent*,
// NUISystem::CComponent*>, retail +0x200 / +0x20C). The only caller is erase(const key_type&) 0x0042CDE0 (equal_range, the
// out-of-line distance 0x0042A8BD, then erase(first, last) 0x0042B854, whose whole-range path calls the landed clear
// 0x0042ADE5 of this tree); 0x0042CDE0 in turn is called only by the two thunks 0x0042D437 (this+0x20C) and 0x0042D44A
// (this+0x200). The real map<unsigned long, long> (CVertexGroupBlock::GroupToIndexMap) has its own equal_range 0x005D8676
// and bounds 0x005D8446 / 0x005D84F2, so this tree is not that one. Earlier landed as _Rb_tree<unsigned long, pair<const
// unsigned long, long> > (and the catalog's CBankFile::CompareDataOffset::operator() before that); same bytes.
// Opt: size TU (unaligned entry, `push dword ptr [esp+10h]`). Shape: STLport's _Rb_tree_iterator has a user copy
// constructor (its converting ctor from iterator); without it VC7.1 moves `pop edi` ahead of both pair stores.
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?equal_range@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@std@@U12@@2@ABQAVCComponent@NUISystem@@@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::pair<NUISystem::CComponent* const, NUISystem::CComponent*> CComponentPair;
typedef std::_Rb_tree<NUISystem::CComponent*, CComponentPair, std::_Select1st<CComponentPair>, std::less<NUISystem::CComponent*>,
                      std::allocator<CComponentPair> > CComponentMapTree;
template std::pair<CComponentMapTree::iterator, CComponentMapTree::iterator> CComponentMapTree::equal_range(NUISystem::CComponent* const&);
