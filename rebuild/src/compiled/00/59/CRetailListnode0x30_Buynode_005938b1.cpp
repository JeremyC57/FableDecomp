// Leaf: ?_M_create_node@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@2@ABU?$pair@$$CBVCDateAndTime@@VCWideString@@@2@@Z

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
typedef std::pair<const CDateAndTime, CWideString> TValue;
typedef std::_Rb_tree<CDateAndTime, TValue, std::_Select1st<TValue>, std::less<CDateAndTime>, std::allocator<TValue> > TTree;
#pragma optimize("s", on)
extern template std::pair<const CDateAndTime, CWideString>::pair(const std::pair<const CDateAndTime, CWideString>&);   // 0x005927F4
template std::_Rb_tree_node<TValue>* TTree::_M_create_node(const TValue&);
