// Leaf: ?HasDummyObject@C3DMeshStats@@QBE_NK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#include "engine/C3DMeshStats.h"
bool C3DMeshStats::HasDummyObject(unsigned long key) const {
    typedef std::pair<unsigned long,C3DDummyObject> Entry;
    const Entry* it=DummyObjects.Find(key);
    if(it!=DummyObjects.end())return true; return false;
}
