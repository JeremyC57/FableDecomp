// Leaf: ?MsgOnChestOpeningCancelled@CGameScriptInterface@@UBE_NXZ
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#include "fable_string.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"

struct CGameScriptInterface_Methods : CGameScriptInterface { void GSI_PreMsg(); void GSI_PostMsg(); };
bool CGameScriptInterface::MsgOnChestOpeningCancelled() const
{
    CGameScriptInterface* self = const_cast<CGameScriptInterface*>(this);
 CGameScriptInterface_Methods* methods=(CGameScriptInterface_Methods*)self;
 reinterpret_cast<const CGameScriptInterface*>(methods)->GetMinWorldFrameForMessages();reinterpret_cast<const CGameScriptInterface*>(methods)->GetMaxWorldFrameForMessages();
 CMessageEventManager* mgr=*(CMessageEventManager**)((char*)self->World+0x60);const CMessageEvent* obj=mgr->FindMostRecentMessage(CMessageEventFilter_IsOfType(MESSAGE_EVENT_CHEST_OPENING_CANCELLED));
 if(obj){mgr->RemoveMessage(obj);return true;}return false;
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_MsgOnChestOpeningCancelled -> CGameScriptInterface::MsgOnChestOpeningCancelled, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
