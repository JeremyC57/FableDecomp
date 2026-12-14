// Leaf: ?GetDummyObject@C3DMeshStats@@QBEPBVC3DDummyObject@@KK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#include "engine/C3DMeshStats.h"
const C3DDummyObject* C3DMeshStats::GetDummyObject(unsigned long key,unsigned long index)const {
    const std::pair<unsigned long,C3DDummyObject>* entry=DummyObjects.LowerBound(key);
    if(entry!=DummyObjects.end() && entry->first==key)return &entry[index].second;
    return 0;
}
