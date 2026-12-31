// std::_Rb_tree<CDateAndTime, pair<const CDateAndTime, CWideString> >::_M_lower_bound(const CDateAndTime&) const -- STLport 4.6: first node whose date is not less than the key
// Leaf: ?_M_lower_bound@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@2@ABVCDateAndTime@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059339A, 46 bytes.
// Caller: std::map<CDateAndTime, CWideString>::operator[] 0x00594A08 (the photo list of CTCInventory::OpenPCPhotojournal). Unit in size mode.
// Callee: CDateAndTime::operator< 0x009E9B80.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
typedef std::pair<const CDateAndTime, CWideString> TValue;
typedef std::_Rb_tree<CDateAndTime, TValue, std::_Select1st<TValue>, std::less<CDateAndTime>, std::allocator<TValue> > TTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template TTree::_Link_type TTree::_M_lower_bound(const CDateAndTime&) const;
