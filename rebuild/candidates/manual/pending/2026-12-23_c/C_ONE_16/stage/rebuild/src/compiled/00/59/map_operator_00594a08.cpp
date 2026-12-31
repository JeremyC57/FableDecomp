// std::map<CDateAndTime, CWideString>::operator[](const CDateAndTime&) -- STLport 4.6: lower_bound, insert (key, CWideString()) when the key is missing, return the value
// Leaf: ??A?$map@VCDateAndTime@@VCWideString@@U?$less@VCDateAndTime@@@std@@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@4@@std@@QAEAAVCWideString@@ABVCDateAndTime@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00594A08, 107 bytes.
// Caller: CTCInventory::OpenPCPhotojournal 0x0058F9BC. Callees: _M_lower_bound 0x0059339A, map::insert(iterator, value) 0x0059483E.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ   // _STLP_DEFAULT_CONSTRUCTED(_Tp) for the missing value
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
typedef std::pair<const CDateAndTime, CWideString> TValue;
typedef std::_Rb_tree<CDateAndTime, TValue, std::_Select1st<TValue>, std::less<CDateAndTime>, std::allocator<TValue> > TTree;
typedef std::map<CDateAndTime, CWideString> TPhotoMap;
extern template TTree::_Link_type TTree::_M_lower_bound(const CDateAndTime&) const;   // 0x0059339A, called
extern template TPhotoMap::iterator TPhotoMap::insert(TPhotoMap::iterator, const TValue&);   // 0x0059483E, called
extern template std::pair<const CDateAndTime, CWideString>::pair(const CDateAndTime&, const CWideString&);   // 0x005921A4, called
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template CWideString& TPhotoMap::operator[](const CDateAndTime&);
