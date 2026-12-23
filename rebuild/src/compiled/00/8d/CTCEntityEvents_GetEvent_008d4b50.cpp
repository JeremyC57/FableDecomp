// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = NEntityEvents::CEventHitBy, filter CEventFilter_HitWithDecapitate] -- the newest event of that type that passes the filter: true with *out on it, else false
// Leaf: ??$GetEvent@VCEventHitBy@NEntityEvents@@V?$CFilter_Bind4@VCIsHitEventHitByThingWithScriptName@NEntityEvents@@VCEventFilter_HitWithDecapitate@?A0x70a0c557@@VCIsEventCreatedBeforeOrOn@2@VCIsEventCreatedAfter@2@@@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABV?$CFilter_Bind4@VCIsHitEventHitByThingWithScriptName@NEntityEvents@@VCEventFilter_HitWithDecapitate@?A0x70a0c557@@VCIsEventCreatedBeforeOrOn@2@VCIsEventCreatedAfter@2@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D4B50.
// Name: Ego_r.pdb 0x0090B850 + FableWin.pdb 0x02B07700 (this instance of the member template). The `?A0x` part is a hash of the compiled file's path: compare names with it stripped.
// TU: Option S owner. 0x008D1440 CGameScriptThing::MsgIsHitByWithDecapitate (the only caller; 0x008D152A calls this row, 0x008D1584 calls 0x008D4C10), this row and 0x008D4C10 (thin rows); one retail compiland, game_script_thing.obj (Ego_r.pdb, FableWin.pdb). The filter type is in an anonymous namespace, so
//   home and caller name the same function only in one object. Precedent: 0x008D48F0 (B_GETEVENT_1).
// Body: engine/CTCEntityEvents.h FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY + _TYPED. The caller needs it visible: with GetEvent only declared &event escapes.
// Shape of the caller: both script frames are read before the component test, as retail orders them.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY_TYPED
#define FABLE_RETAIL_CEVENTHITBASE_CANONICAL_BASE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_HITFLAGS       // IsDecapitate (0x00810F10)
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_TYPE   // NEW: StatGetType (27) and GetType
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#define FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS_INLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_SCRIPT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSCRIPTBASE_GETPACTIVETHREAD_INLINE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_SCRIPTFRAMES_INLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CFilter_Bind4.h"
#include "engine/CTCEntityEvents.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"
#include "engine/CVectorMap.h"
namespace {
// Local to this source file, as in retail (both PDBs: a `class` in the anonymous namespace of game_script_thing.obj). Empty.
class CEventFilter_HitWithDecapitate {
public:
    bool operator()(NEntityEvents::CEventHitBase* event) const { return event->IsDecapitate(); }
};
}

// 0x008D1440 (thin row). Two event locals in scopes of their own: retail gives both the frame word [esp+20h]
bool CGameScriptThing::MsgIsHitByWithDecapitate(const CCharString& script_name) const
{
    if (PThing.GetPItem() && !static_cast<CThing*>(PThing.GetPItem())->IsDead()) {
        CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
        long last = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
        quest = CQuestManager::Get().GetPActiveQuest();
        long current = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
        const CTCEntityEvents* events;
        if (static_cast<const CThing*>(PThing.GetPItem())->PeekTC(TCI_ENTITY_EVENTS, &events)) {
            {
                NEntityEvents::CEventHitBy* event;
                if (events->GetEvent(&event, GFFilter_Bind4(NEntityEvents::CIsHitEventHitByThingWithScriptName(script_name),
                        CEventFilter_HitWithDecapitate(), NEntityEvents::CIsEventCreatedBeforeOrOn(current), NEntityEvents::CIsEventCreatedAfter(last))))
                    return true;
            }
            {
                NEntityEvents::CEventHitBySpecialAbility* event;
                if (events->GetEvent(&event, GFFilter_Bind4(NEntityEvents::CIsHitEventHitByThingWithScriptName(script_name),
                        CEventFilter_HitWithDecapitate(), NEntityEvents::CIsEventCreatedBeforeOrOn(current), NEntityEvents::CIsEventCreatedAfter(last))))
                    return true;
            }
        }
    }
    return false;
}
