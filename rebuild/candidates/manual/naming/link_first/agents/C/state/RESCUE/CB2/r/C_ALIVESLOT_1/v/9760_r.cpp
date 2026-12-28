#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#include "engine/EAIAction.h"
class CMessageEvent;
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorld.h"

// The body is the header's (FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY); the explicit instantiation emits this filter's COMDAT.
template EAIActionReturn CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_IsTargettedAtThing> >(EAIActionRepeat,const CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_IsTargettedAtThing>&,const CMessageEvent**);
