// std::_Rb_tree::find of map<EDamageAttribute, CHeroStatIncreaseData> -- STLport 4.6 find(const key&) const: lower-bound walk from the root, end() unless the found key is not greater; iterator returned through the hidden pointer
// Leaf: ??$find@W4EDamageAttribute@@@?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Const_traits@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@2@@1@ABW4EDamageAttribute@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083B120, 71 bytes.
//   its own COMDAT, as retail kept every used inline member (no /OPT:REF). Replaces the invented stand-in (was CRetailTree_longkey::find).
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x004D0980 of the same function)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroStatIncreaseData.h"
enum EDamageAttribute;
template std::_Rb_tree_iterator<std::pair<EDamageAttribute const, CHeroStatIncreaseData>, std::_Const_traits<std::pair<EDamageAttribute const, CHeroStatIncreaseData> > > std::_Rb_tree<EDamageAttribute, std::pair<EDamageAttribute const, CHeroStatIncreaseData>, std::_Select1st<std::pair<EDamageAttribute const, CHeroStatIncreaseData> >, std::less<EDamageAttribute>, std::allocator<std::pair<EDamageAttribute const, CHeroStatIncreaseData> > >::find<EDamageAttribute>(EDamageAttribute const&) const;
