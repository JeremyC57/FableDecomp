// CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_IsTargettedAtThing> >(EAIActionRepeat, const TFilter&,
//   const CMessageEvent**) -- look for the newest message that the filter takes; without one the brain waits a frame, and the look is repeated only when asked for
// Leaf: ??$AIAction_WaitForMessageCallback@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@PAPBVCMessageEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00969760, length 120 bytes, `ret 0Ch`. Name: Ego_r.pdb and FableWin.pdb. The only caller is 0x009683D8, CAIStateGroup_TavernKeeper::
//   GetPaymentRequest; 0x0091A670 is the same template with three filters.
// Callees: CAIStateGroupBase::IsStopping 0x008FD010 (twice), CAIStateGroupBase::PeekWorld 0x008FCFA0, CMessageEventManager::FindMostRecentMessage with the bound pair of filters
//   0x008D46D0, slot 2 of the brain's class table.
// Shape: the message is stored through the pointer before it is tested; 4 (in progress) is the answer after one look, unless the repeat is ACTION_REPEAT_UNTIL_FINISHED.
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
