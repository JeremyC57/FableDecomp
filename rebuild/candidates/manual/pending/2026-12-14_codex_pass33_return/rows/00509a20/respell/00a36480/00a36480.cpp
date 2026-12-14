// Leaf: ?GetNoDummyObjects@C3DMeshObject@@QBEJABVCCharString@@@Z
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
#define FABLE_RETAIL_C3DMESHSTATS_DUMMY_RANGE_END_PASS33
#include "engine/C3DMeshStats.h"
#include "engine/C3DMeshObject.h"
long C3DMeshObject::GetNoDummyObjects(const CCharString& name)const {
    unsigned long id=name.GetCRC();
    const std::pair<unsigned long,C3DDummyObject>* last=Mesh->FindDummyObjectsEnd(id);
    return last-Mesh->FindDummyObjectsBegin(id);
}
