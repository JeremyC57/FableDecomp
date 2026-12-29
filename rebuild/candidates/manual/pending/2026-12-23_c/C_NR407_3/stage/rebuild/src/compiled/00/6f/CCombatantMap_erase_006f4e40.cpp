// std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, CCombatantInfo>, ..>::erase(iterator first, iterator last) -- STLport 4.6 _tree.c range erase: clear() when the range is the whole tree, else erase(first++) node by node
// Leaf: ?erase@?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F4E40, 237 bytes (240 with padding), `ret 8` (first, last by value).
// Identity: its only caller is erase(const key_type&) 0x006F50B0 of this tree (`equal_range; distance; erase(first, last)`), whose landed row binds this address under this spelling.
//   Was the stand-in CCombatantMap::DestroyNodeAndCleanup.
// Callees: _M_erase 0x006F4C20 (this tree's, out of line), _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (__cdecl),
//   CDefendingCombatantInfo::~CDefendingCombatantInfo 0x006F48A0 (DefenderInfo, node +0x4c), std::__destroy_aux<CCountedPointer<CCombatSequenceBase>*> 0x006F2300
//   (AttackerInfo.CombatSequences, node +0x40), free 0x00BFEA14.
// Shape: clear(), erase(iterator) and the successor step expand; _M_erase is declared only (retail calls its home).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCombatantInfo.h"
// Declared only: the range destroy of the ring vector is retail's own function 0x006F44E0 (landed); the ~CDefendingCombatantInfo copy of this unit calls it.
namespace std {
template<> void __fastcall __destroy_aux<CDefendingCombatantInfo::CCombatRing*>(CDefendingCombatantInfo::CCombatRing*, CDefendingCombatantInfo::CCombatRing*, const __false_type&);
}
template void std::_Rb_tree<unsigned __int64, std::pair<const unsigned __int64, CCombatantInfo>, std::_Select1st<std::pair<const unsigned __int64, CCombatantInfo> >, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, CCombatantInfo> > >::erase(iterator, iterator);
