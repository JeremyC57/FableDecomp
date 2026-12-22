// std::map<CCharString, long>::find(const CCharString& key) const -- STLport 4.6: forward to the tree's _M_find, return the iterator through the hidden pointer
// Leaf: ?find@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Const_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042BEF2, 20 bytes, `ret 8`, size TU.
// Identity: calls 0x0042B467, _Rb_tree<CCharString, pair<const CCharString, long>, ...>::_M_find<CCharString>; the landed NUISystem::CManager::Action 0x0041E6D3 binds the const find here.
//   The old name, CRegion::SetMiniMapRegionExitTextOffsetX, came from a byte twin.
// Form: explicit instantiation of the shared stlport/fable_map.h template.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::map<CCharString, long>::const_iterator std::map<CCharString, long>::find(const CCharString&) const;
