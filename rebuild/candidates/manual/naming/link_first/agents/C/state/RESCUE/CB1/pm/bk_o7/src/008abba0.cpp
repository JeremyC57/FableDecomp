// CTCTargetingAI::SetScriptTargetOverride(CThingCreatureBase* target) -- the target that a script has chosen for the thing; none lets it choose for itself
// Leaf: ?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008ABBA0, 71 bytes, `ret 4`; its two calls are 0x008A0364 and 0x008A04B4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTCTARGETINGAI_CALLED_SETSCRIPTTARGETOVERRIDE
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTargetingAI.h"

void CTCTargetingAI::SetScriptTargetOverride(CThingCreatureBase* target)
{
    PScriptTargetOverride = target;
}
