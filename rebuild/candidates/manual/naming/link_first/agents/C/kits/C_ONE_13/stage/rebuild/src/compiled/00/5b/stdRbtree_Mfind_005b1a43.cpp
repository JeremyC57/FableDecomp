// Leaf: ??$_M_find@PAVCComponent@NUISystem@@@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@ABQAVCComponent@NUISystem@@@Z
// std::_Rb_tree::_M_find(const key_type& k) const -- (map<NUISystem::CComponent*, NUISystem::CList*> (CTCInventoryTrade::SellListsByCategory / BuyListsByCategory)) STLport exact-key lookup over an unsigned 32-bit key: walk from the root keeping the last node whose key is not less than k, then return it unless it is the header or k is less than its key (then the header, i.e. end())
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B1A43, 54 bytes (unaligned entry, size-optimised TU), thiscall, `ret 4`;
//   returns the node pointer (header node pointer = end()).
// Identity (proven): map<NUISystem::CComponent*, NUISystem::CList*> (CTCInventoryTrade::SellListsByCategory / BuyListsByCategory); evidence: CTCInventoryTrade::ConstructNormalShopList / ConstructActualSellInventoryPC / ConstructActualBuyInventoryPC / SellItemPC / BuyItem call it on this+0x180 / +0x18C and read the node's +0x14 word as a pointer (the RefreshEntries rows on the map passed in): SellListsByCategory / BuyListsByCategory (Ego_r.pdb map<NUISystem::CComponent*, NUISystem::CList*> at +428 / +444; retail 0x180 / 0x18C / 0x198 then SpecialItemsToDelete 0x1A4 and the three pair<CWideString, long> maps 0x1B0.. 0x1C8).
// Label: the manifest's "std::set_FindLE" is propagated / behavioural (family H045: six byte-identical bodies, each its own
//   COMDAT: retail has no identical-code folding, so each address is one tree type).
// Shape: STLport 4.6 _tree.c `_Rb_tree::_M_find` (the out-of-line node lookup behind map::find), the landed G008 model
//   0x0042A879 with an unsigned key (`jb`/`jae` where the signed G008 keys give `jl`/`jge`).
// Node layout: color +0, parent +4, left +8, right +0xC, key at +0x10 (first word of the value); tree: header node
//   pointer +0, node count +4, comparator +8. Only the key is read; the mapped type only names the instantiation.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
typedef NUISystem::CComponent* CTreeKey;
typedef std::pair<const CTreeKey, NUISystem::CList* > CTreeValue;
typedef std::_Rb_tree<CTreeKey, CTreeValue, std::_Select1st<CTreeValue>, std::less<CTreeKey>, std::allocator<CTreeValue> > CTree;
template std::_Rb_tree_node<CTreeValue>* CTree::_M_find<CTreeKey>(const CTreeKey&) const;
