// Flags: /O2 /Oy /W3
// Leaf: ?Update@CGameCameraManager@@UAEXXZ
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CGAMECAMERAMANAGER_UPDATETRANSITIONS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_FRAMEUPDATE
#define FABLE_RETAIL_CAMERA_UPDATE_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_EARTHQUAKE_PASS26
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE
#define FABLE_RETAIL_CAMERA_TOOLS_FRAME_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameCameraManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingGameObject.h"
#include "engine/NCameraModes_CBase.h"

void CGameCameraManager::Update()
{
    if (PObservedThing.Get() && !PObservedThing.Get()->IsDead()) {
        UpdatePrepareFlags();
        UpdateTransitions();
        UpdateCleanupFlags();
        OldCamera = Camera;
        UpdateHeightLimits();
        CamTools.FrameUpdate();
        CurrentMode->FrameUpdate();
        UpdateCreatureControlAngleXY();
        UpdateRightStickLookAround();
        UpdateEarthquake();
        CameraValidationCheck();
        if (SingleCut) {
            OldCamera = Camera;
            SingleCut = false;
        }
    } else {
        OldCamera = Camera;
    }
}
