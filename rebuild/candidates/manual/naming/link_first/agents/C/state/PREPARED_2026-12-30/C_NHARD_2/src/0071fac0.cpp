// std::map<CCharString, pair<long, CDateAndTime> >: the tree's _M_find(key) const -- the node of the key, or the header (CTCHeroMorph::CustomToBankIndex)
// Leaf: ??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071FAC0, 112 bytes.
// Name: the tree is CTCHeroMorph::CustomToBankIndex, as for 0x007203A0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071FAC0.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // the copy of less<CCharString> as in its home 0x0042AAB3
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
template std::_Rb_tree_node<std::pair<CCharString const, std::pair<long, CDateAndTime> > > * std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, CDateAndTime> >, std::_Select1st<std::pair<CCharString const, std::pair<long, CDateAndTime> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, std::pair<long, CDateAndTime> > > >::_M_find<CCharString>(CCharString const &) const;
