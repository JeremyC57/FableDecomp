// Leaf: ?UpperBound@?$CVectorMap@KKV?$CKeyPairCompareLess@KK@@@@QBEPBU?$pair@KK@std@@ABK@Z
// public: std::pair<unsigned long, unsigned long> const * __thiscall CVectorMap<unsigned long, unsigned long, CKeyPairCompareLess<unsigned long, unsigned long>>::UpperBound(unsigned long const &) const
// Retail: Fable.exe @ 0x009B1FF0, `__fastcall`, `ret 4`, no callees.
// Body: the STLport lower/upper_bound len/half walk: count = Last - First (`sar 3`); while (count > 0) { half = count / 2;
// middle = first + half; if (!(key < middle->first)) { first = middle + 1; count -= half + 1; } else count = half; } return first.
// Layout: STLport vector {First, Last, EndOfStorage} at +0 (the empty comparator follows it in the real CVectorMap); the
// iterator is a plain entry pointer returned in eax. Key compare is unsigned `jae`/`jb`; the key is read once before the loop.
// Shape: `count -= half + 1` comes out as `or reg,-1 ; sub ; add` (count += -1 - half).
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template std::pair<unsigned long, unsigned long> const * CVectorMap<unsigned long, unsigned long, CKeyPairCompareLess<unsigned long, unsigned long> >::UpperBound(unsigned long const &) const;
