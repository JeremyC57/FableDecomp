// CVectorMap<EBodyLocation,CWoundMorphs::CEntry,CKeyPairCompareLess<EBodyLocation,CWoundMorphs::CEntry> >::UpperBound(const EBodyLocation& key) -- binary search of the sorted 44-byte entries for the first entry whose key is above the key
// Leaf: ?UpperBound@?$CVectorMap@W4EBodyLocation@@VCEntry@CWoundMorphs@@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@@QBEPBU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@ABW4EBodyLocation@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00758570, 84 bytes, `__fastcall`, `ret 4`, the entry pointer (STLport iterator) in eax.
// Form: as row 0x0086F1E0 (the same template function, other types), shared headers.
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
template CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >::const_iterator
    CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >::UpperBound(const EBodyLocation&) const;
