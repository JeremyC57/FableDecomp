// Leaf: ?HasDummyObject@C3DMeshObject@@QBE_NABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_GRAPHIC_DUMMY_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#include "engine/CCRC.h"
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#include "engine/C3DMeshStats.h"
#include "engine/C3DMeshObject.h"
bool C3DMeshObject::HasDummyObject(const CCharString& name)const {
    const C3DMeshStats* stats=Mesh.Get();
    if(stats)return stats->HasDummyObject(name.GetCRC());
    return false;
}
