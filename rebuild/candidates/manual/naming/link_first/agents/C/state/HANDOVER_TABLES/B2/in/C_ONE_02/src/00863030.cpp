// Leaf: ?UpperBound@?$CVectorMap@KVCAnimationEntry@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@@QBEPBU?$pair@KVCAnimationEntry@@@std@@ABK@Z
// public: struct std::pair<unsigned long, class CAnimationEntry> const * __thiscall CVectorMap<unsigned long, class CAnimationEntry, class CKeyPairCompareLess<unsigned long, class CAnimationEntry>>::UpperBound(unsigned long const &) const
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00863030.
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> CEntryLess;
template std::pair<unsigned long, CAnimationEntry> const * CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<unsigned long, CAnimationEntry> >::UpperBound(unsigned long const &) const;
