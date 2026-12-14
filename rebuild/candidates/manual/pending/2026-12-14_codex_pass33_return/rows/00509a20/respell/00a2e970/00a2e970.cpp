// Leaf: ?FindDummyObjectsEnd@C3DMeshStats@@QBEPBU?$pair@KVC3DDummyObject@@@std@@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_DUMMY_RANGE_END_PASS33
#include "engine/C3DMeshStats.h"
const std::pair<unsigned long,C3DDummyObject>* C3DMeshStats::FindDummyObjectsEnd(unsigned long key) const {return DummyObjects.UpperBound(key);}
