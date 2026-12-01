// CThing::AddToRenderList() -- a drawable thing joins the current thing manager's render list
// Leaf: ?AddToRenderList@CThing@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C7AC0, 26 bytes, thiscall.
// Callees: CThing slot 27 DrawIsDrawable (+0x6C); CThingManager::AddToRenderList(CThing&) 0x0051DF80 on CThing::PCurrentThingManager 0x013B8A1C.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"

void CThing::AddToRenderList()
{
    if (DrawIsDrawable())
        PCurrentThingManager->AddToRenderList(*this);
}
