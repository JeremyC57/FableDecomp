// CTCOverheadDisplay::OnCreate() -- fetch the parent definition and its component sub-definition.
// Leaf: ?OnCreate@CTCOverheadDisplay@@UAEXXZ
// Identity: proven; RTTI own vtable slot4; PDB virtual OnCreate(); PDef+24 and GetSubDef<COverheadDisplayDef>0x007b7f50; CTCBase protected const GetDefinitionManager0x6869D0 then CDefinitionManager::GetDef<CThingBaseDef>0x42AF3C.
// Layout: engine/CTCOverheadDisplay.h (PDef +0x18; the lists are 4 bytes each); ParentThing +4, the definition index +0x8C (a word).
// Port: the shared engine headers (as the sister rows 0x007EEC90 and 0x00744ED0) replace the local models of the engine, std and definition classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // the copy of GetDef<CThingBaseDef> has the size-mode body of its home 0x0042AF3C
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCOverheadDisplay.h"
#include "engine/CGameDefinitionManager.h"

void CTCOverheadDisplay::OnCreate()
{
    const CThing& parent = *ParentThing;
    CDefPointer<const CThingBaseDef> thing_def;
    if (GetDefinitionManager().GetDef(parent.GetDefGlobalIndex(), &thing_def))
        thing_def->GetSubDef(&PDef);
}
