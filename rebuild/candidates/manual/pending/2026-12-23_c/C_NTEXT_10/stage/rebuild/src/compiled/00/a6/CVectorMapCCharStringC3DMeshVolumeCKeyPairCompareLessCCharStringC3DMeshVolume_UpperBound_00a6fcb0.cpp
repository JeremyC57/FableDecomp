// CVectorMap<CCharString,C3DMeshVolume,CKeyPairCompareLess<CCharString,C3DMeshVolume> >::UpperBound(const CCharString& key) -- binary search of the sorted 16-byte entries for the first entry whose key sorts after the key
// Leaf: ?UpperBound@?$CVectorMap@VCCharString@@VC3DMeshVolume@@V?$CKeyPairCompareLess@VCCharString@@VC3DMeshVolume@@@@@@QBEPBU?$pair@VCCharString@@VC3DMeshVolume@@@std@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6FCB0, 104 bytes, `__fastcall`, `ret 4`, the entry pointer (STLport iterator) in eax.
// Instance: the same 16-byte-entry map as LowerBound 0x00A6FC40 (caller 0x00A6CA20). The manifest's value types are propagated across byte-identical bodies (the
//   entry stride here is 16 bytes), which is the pair of CCharString and engine/C3DMeshVolume.h (12 bytes).
// Callees: CBasicString<char>::operator< @ 0x00429950 (the string data compare behind the inline CCharString::operator<).
// Body: Dinkumware-style lower/upper bound -- count = (last - first) / sizeof(entry); halve, compare the middle entry,
//   step past it (`count -= half + 1`, emitted `or -1 ; sub ; add`) or keep the lower half.
// Shape: the UpperBound of engine/CVectorMap.h. The key's string-data pointer is read ONCE after the empty-map test: the body of
//   CBasicString<char>::operator< is visible (FABLE_RETAIL_CBASICSTRING_LESS_BODY), so VC7.1 knows that the call writes no memory. The inline CCharString::operator< tests `other.PData == PData`, then a null left,
//   then a null right, then calls the data compare (the same order as std::less<CCharString> 0x0042AAB3).
// Order: the count is computed before `first` is copied from First (FABLE_RETAIL_CVECTORMAP_CONST_UPPERBOUND_COUNT_FIRST; the other order loads First straight into ebp
//   and drops retail's `mov ebp,esi`).
// Layout: STLport vector {first, last, end_of_storage}; entry pair<CCharString, value>, key at +0 (one data pointer).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#define FABLE_RETAIL_CVECTORMAP_CONST_UPPERBOUND_COUNT_FIRST
#include "fable_string.h"
#include "engine/C3DMeshVolume.h"
#include "engine/CVectorMap.h"

typedef CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume> > TVolumeMap;
template TVolumeMap::const_iterator TVolumeMap::UpperBound(const CCharString&) const;
