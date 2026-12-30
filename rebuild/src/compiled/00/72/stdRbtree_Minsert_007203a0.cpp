// std::map<CCharString, pair<long, CDateAndTime> >: the tree's _M_insert(x, y, value, w) -- links a new node under y and rebalances (CTCHeroMorph::CustomToBankIndex)
// Leaf: ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007203A0, 263 bytes.
// Name: the tree is CTCHeroMorph::CustomToBankIndex; the landed operator[] 0x00721640 is of the same map.
// Callees: malloc 0x00BFEA0E, the copy constructor of CCharString 0x0099EC30, CBasicString<char>::operator< 0x00429950, _Rebalance 0x0042971D.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // the copy of less<CCharString> as in its home 0x0042AAB3
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"

typedef std::pair<const CCharString, std::pair<long, CDateAndTime> > DateValue;
typedef std::_Rb_tree<CCharString, DateValue, std::_Select1st<DateValue>, std::less<CCharString>, std::allocator<DateValue> > DateTree;
template DateTree::iterator DateTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const DateValue&, std::_Rb_tree_node_base*);
