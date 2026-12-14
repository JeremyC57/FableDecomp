#define FABLE_RETAIL_PREALLOC_VECTOR_MAP_BOUND_SEARCH_PASS33
// Flags: /O2 /Oy /W3
// Leaf: ?UpperBound@?$CPreAllocVectorMap@KVC3DHelperPoint@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@@QBEPBU?$pair@KVC3DHelperPoint@@@std@@ABK@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "engine/C3DHelperPoint.h"
#include "engine/C3DDummyObject.h"
#include "engine/CPreAllocVectorMap.h"

typedef CPreAllocVectorMap<unsigned long,C3DHelperPoint> Map;
template Map::const_iterator Map::UpperBound(const unsigned long& key) const;
