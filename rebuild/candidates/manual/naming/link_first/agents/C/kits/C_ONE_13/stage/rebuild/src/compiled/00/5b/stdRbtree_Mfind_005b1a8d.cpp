// Leaf: ??$_M_find@PAVCComponent@NUISystem@@@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@ABQAVCComponent@NUISystem@@@Z
// std::_Rb_tree::_M_find(const key_type& k) const -- (map<NUISystem::CComponent*, pair<CWideString, long> > (CTCInventoryTrade::NumBuyableThings / NumSellableThings)) STLport exact-key lookup over an unsigned 32-bit key: walk from the root keeping the last node whose key is not less than k, then return it unless it is the header or k is less than its key (then the header, i.e. end())
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B1A8D, 54 bytes (unaligned entry, size-optimised TU), thiscall, `ret 4`;
//   returns the node pointer (header node pointer = end()).
// Identity (proven): map<NUISystem::CComponent*, pair<CWideString, long> > (CTCInventoryTrade::NumBuyableThings / NumSellableThings); evidence: CTCInventoryTrade::FinalConstructSubtitles / FinalRefreshSubtitles(PC) / ConstructNormalShopList / RefreshBuyPossibilityNumbers(PC) / ConstructActual*InventoryPC / BuyItem call it on this+0x1B0 / +0x1BC: NumBuyableThings / NumSellableThings (Ego_r.pdb map<NUISystem::CComponent*, pair<CWideString, long> > at +492 / +508; the retail chain of 12-byte maps from SellListsByCategory 0x180).
// Label: the manifest's "std::set_FindLE_Duplicate" is propagated / behavioural (family H045: six byte-identical bodies, each its own
//   COMDAT: retail has no identical-code folding, so each address is one tree type).
// Shape: STLport 4.6 _tree.c `_Rb_tree::_M_find` (the out-of-line node lookup behind map::find), the landed G008 model
//   0x0042A879 with an unsigned key (`jb`/`jae` where the signed G008 keys give `jl`/`jge`).
// Node layout: color +0, parent +4, left +8, right +0xC, key at +0x10 (first word of the value); tree: header node
//   pointer +0, node count +4, comparator +8. Only the key is read; the mapped type only names the instantiation.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
namespace NUISystem { class CComponent; class CList; }
typedef NUISystem::CComponent* CTreeKey;
typedef std::pair<const CTreeKey, std::pair<CWideString, long> > CTreeValue;
typedef std::_Rb_tree<CTreeKey, CTreeValue, std::_Select1st<CTreeValue>, std::less<CTreeKey>, std::allocator<CTreeValue> > CTree;
template std::_Rb_tree_node<CTreeValue>* CTree::_M_find<CTreeKey>(const CTreeKey&) const;
