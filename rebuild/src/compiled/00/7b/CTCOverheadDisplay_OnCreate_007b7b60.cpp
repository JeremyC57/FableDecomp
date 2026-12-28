// CTCOverheadDisplay::OnCreate() -- fetch the parent definition and its component sub-definition.
// Leaf: ?OnCreate@CTCOverheadDisplay@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B7B60, 82 bytes, slot 4 of the class table. Callees: CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingBaseDef> 0x0042AF3C,
//   GetSubDef<COverheadDisplayDef> 0x007B7F50 (into PDef, +0x18).
// Model: shared headers (kit C_GETSUBDEF_1); GetDef<CThingBaseDef> 0x0042AF3C is the shared body of engine/CDefinitionManager.h.
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCOverheadDisplay.h"

void CTCOverheadDisplay::OnCreate()
{
    const CThing& parent = *ParentThing;
    CDefPointer<const CThingBaseDef> thing_def;
    if (GetDefinitionManager().GetDef(parent.GetDefGlobalIndex(), &thing_def))
        thing_def->GetSubDef(&PDef);
}
