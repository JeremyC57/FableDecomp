// CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind3<CMessageEventFilter_IsOfType, CMessageEventFilter_IsOriginatedByThing,
//   CMessageEventFilter_IsTargettedAtThing> >(EAIActionRepeat repeat, const Filter& filter, const CMessageEvent** event) -- AI state-group
//   coroutine helper: poll the world's message-event manager for the most recent message passing the filter, yielding a frame between polls
// Leaf: ??$AIAction_WaitForMessageCallback@V?$CFilter_Bind3@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsOriginatedByThing@@VCMessageEventFilter_IsTargettedAtThing@@@@@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABV?$CFilter_Bind3@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsOriginatedByThing@@VCMessageEventFilter_IsTargettedAtThing@@@@PAPBVCMessageEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091A670, 120 bytes (ret 0Ch).
// Identity: Ego_r.pdb + FableWin.pdb name (proven); engine/CAIStateGroupBase.h declares the member template
//   (FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE) and its binders 0x00919A70 / 0x00968460 / 0x00968510 call it out of line. Was the stand-in
//   ?WaitForMessageEvent@CAIStateGroupBase@@QAEJJABUCFilter_Bind3@@PAPAVCMessageEvent@@@Z on a local model (the manifest label
//   "CCOE_AltarEvil::Main" is propagated over byte-identical bodies).
// Callees: CAIStateGroupBase::IsStopping 0x008FD010, CAIStateGroupBase::PeekWorld 0x008FCFA0, CMessageEventManager::FindMostRecentMessage<same
//   filter> 0x0091A5B0 (declared only, FINDRECENT_DECL); virtual slot 2 (+8) of the brain (SuspendSuspendableProcess, the coroutine yield).
// Shape: returns AI_ACTION_TERMINATE_PROCESS when stopping (checked on entry and after every yield), AI_ACTION_FINISHED when a message was found
//   (stored through the out pointer before the null test), and AI_ACTION_IN_PROGRESS once a single poll failed unless repeat is
//   ACTION_REPEAT_UNTIL_FINISHED (`cmp ebp,1 ; mov eax,4 ; je loop`: a result local set at the bottom of the do/while body, the other cases
//   `break` out with their own value). The world's message manager (+0x60) is read before the filter is pushed. The member template body
//   is the ONE shared header body (engine/CAIStateGroupBase.h, opt-in FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY), explicitly
//   instantiated here: a pick-any COMDAT like retail's, identical to the copies its binders 0x00968460 / 0x00968510 emit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED   // NF127 overlay opt-in (q5140): PeekWorld / PeekThingSearchTools protected (IBE) as Ego_r + FableWin
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER_PROTECTED   // NF34: Ego_r + FableWin IBE (protected)
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FINDAGUARD_YELL
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ADDDEFMESSAGE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_CRIMES
#define FABLE_RETAIL_CTCVILLAGE_APOLOGISE
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CTCVILLAGEMEMBER
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_AISPEECHTEXT
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_REPORTCRIMES
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE
#define FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
class CMessageEvent;
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CMessageEventFilters.h"
// The body is the header's (FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY); the explicit instantiation emits this filter's COMDAT.
template EAIActionReturn CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind3<CMessageEventFilter_IsOfType,CMessageEventFilter_IsOriginatedByThing,CMessageEventFilter_IsTargettedAtThing> >(EAIActionRepeat,const CFilter_Bind3<CMessageEventFilter_IsOfType,CMessageEventFilter_IsOriginatedByThing,CMessageEventFilter_IsTargettedAtThing>&,const CMessageEvent**);
