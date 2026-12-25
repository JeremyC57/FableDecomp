// CCreatureNavigationDef::Transfer(CPersistContext& context) -- persist MinPathCost, MaxPathCost, Radius and AvoidDynamicObstacles
// Leaf: ?Transfer@CCreatureNavigationDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD9FE.
// Name: slot 18 of the class table 0x0123E98C; Ego_r.pdb 0x004F5BBE, FableWin.pdb 0x01B97055.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_SUBDEF_BASE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_ALLOC
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CCreatureNavigationDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CCreatureNavigationDef::Transfer(CPersistContext& context)
{
    context.Transfer(MinPathCost);
    context.Transfer(MaxPathCost);
    context.Transfer(Radius);
    context.Transfer(AvoidDynamicObstacles);
}
