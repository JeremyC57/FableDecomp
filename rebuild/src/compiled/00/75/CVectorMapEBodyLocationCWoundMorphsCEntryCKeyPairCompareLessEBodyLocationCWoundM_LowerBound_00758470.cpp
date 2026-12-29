// CVectorMap<EBodyLocation,CWoundMorphs::CEntry,CKeyPairCompareLess<EBodyLocation,CWoundMorphs::CEntry> >::LowerBound(const EBodyLocation& key) -- binary search of the sorted 44-byte entries for the first entry whose key is not below the key
// Leaf: ?LowerBound@?$CVectorMap@W4EBodyLocation@@VCEntry@CWoundMorphs@@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@@QBEPBU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@ABW4EBodyLocation@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00758470, 84 bytes, `__fastcall`, `ret 4`, the entry pointer (STLport iterator) in eax.
// Form: as row 0x006804C0 (the same template function), the types as in row 0x007590C0, shared headers.
// Flags: /O2 /Oy /W3
#include "engine/CWoundMorphs.h"
template std::pair<EBodyLocation, CWoundMorphs::CEntry> const * CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >::LowerBound(EBodyLocation const &) const;
