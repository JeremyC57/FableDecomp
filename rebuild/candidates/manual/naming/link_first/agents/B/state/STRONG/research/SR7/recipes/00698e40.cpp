// CGameCameraManager::PushZTargetMode: starts the Z-target camera mode of the manager definition when no camera script runs.
// Leaf: ?PushZTargetMode@CGameCameraManager@@QAEXXZ
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHZTARGETMODE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCameraManagerDef.h"
#include "engine/NCameraModes_CScriptModuleBase.h"

class CCameraModeDef : public CParentDefClassBase { };       // only its counted base is used here

namespace {
void FABLE_FASTCALL PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound);   // 0x00698A30
}

void CGameCameraManager::PushZTargetMode()
{
    BlockModeChange = true;
    UsingCameraManually = true;
    if (PObservedThing.Get() && !PObservedThing.Get()->IsDead() && PPendingScriptModule.IsNull() &&
        (PCurrentScriptModule.IsNull() || PCurrentScriptModule->IsFinished())) {
        ::PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, "Z_TARGET_START");
        CDefPointer<const CCameraModeDef> mode;
        if (!PDef.IsNull() && PDef->ZTargetMode) {
            World.PeekDefinitionManager().GetDef(PDef->ZTargetMode, &mode);
            PreparePendingMode(mode);
            if (!PendingMode.IsNull())
                SetCameraMode(PendingMode);
        }
    }
}
