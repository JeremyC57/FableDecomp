// Leaf: ??RCInsertNameInSet@@QBEXPBVCThing@@@Z
#define FABLE_RETAIL_CINSERTNAMEINSET_SECTION_NAMES
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVIGATION_LINE_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CInsertNameInSet.h"

void CInsertNameInSet::operator()(const CThing* thing) const
{
    const CTCPhysicsBase* physics = thing->GetPhysicsTC();
    if (physics && physics->GetPhysicsMeshInfo()) {
        CPhysicsMeshObject mesh = thing->GetPhysicsTC()->GetPhysicsMeshObject();
        if (!mesh.HasNavigationLineListInfo())
            DefNames->insert(thing->GetDefName().GetString());
    }
}