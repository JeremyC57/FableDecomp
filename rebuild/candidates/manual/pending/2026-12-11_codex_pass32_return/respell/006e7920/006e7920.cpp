// Leaf: ?CheckForCameraMessage@CGameScriptInterface@@UBE_NABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ORIGINAL_LOCAL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAMERA_MESSAGE_SEARCH_PASS32
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CTCCameraPointScriptedSpline.h"
#include "engine/CGameScriptInterface.h"
#include "engine/ThingAlive.h"

bool CGameScriptInterface::CheckForCameraMessage(const CCharString& message_name) const
{
    const CMessageEvent* pevent = World->GetMessageEventManager().FindMostRecentMessage(
        CMessageEventFilter_IsOfType(MESSAGE_EVENT_SCRIPTED_CAMERA_EVENT));
    if (pevent) {
        CThing* pthing = pevent->GetPOriginator<CThing>();
        CTCCameraPointScriptedSpline* scr_spl;
        if (IS_THING_ALIVE(pthing) && pthing->GetTC(&scr_spl) && scr_spl->HasMessage(message_name) == true) {
            World->GetMessageEventManager().RemoveMessage(pevent);
            return true;
        }
    }
    return false;
}
