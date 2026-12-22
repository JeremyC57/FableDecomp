// CThingCreatureBase::Save(CCharString&) -- the base text only: CThingPhysical::Save (0x006A4BA0)
// Leaf: ?Save@CThingCreatureBase@@UAEXAAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00661A60.
// Name: Ego_r.pdb 0x0053C810 (5 bytes) + FableWin.pdb 0x01D93630; slot 2 of vtable 0x0125AC0C. The landed caller 0x008304A0 binds it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"

void CThingCreatureBase::Save(CCharString& out)
{
    CThingPhysical::Save(out);
}
