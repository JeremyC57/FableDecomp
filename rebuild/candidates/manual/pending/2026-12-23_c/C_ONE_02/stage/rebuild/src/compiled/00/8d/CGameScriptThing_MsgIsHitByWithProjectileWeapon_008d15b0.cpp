// CGameScriptThing::MsgIsHitByWithProjectileWeapon -- query entity events within current script frame interval
// Leaf: ?MsgIsHitByWithProjectileWeapon@CGameScriptThing@@UBE_NABVCCharString@@AAM@Z
// Text: the shared headers, as in the landed sibling MsgIsHitByWithDecapitate 0x008D1440 of the same file. The event query calls the PDB member template
//   CTCEntityEvents::GetEvent<CEventHitBy, CFilter_Bind4<CIsHitEventHitByShot, CIsHitEventHitByThingWithScriptName, CIsEventCreatedBeforeOrOn,
//   CIsEventCreatedAfter> > (0x008D4CD0), declared by the header.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CEVENTHITBASE_CANONICAL_BASE
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#define FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER
#define FABLE_RETAIL_CCHARSTRING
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
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE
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

bool CGameScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& script_name, float& buildup_time) const
{
    if (PThing.GetPItem() && !static_cast<CThing*>(PThing.GetPItem())->IsDead()) {
        CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
        long last = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
        quest = CQuestManager::Get().GetPActiveQuest();
        long current = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
        const CTCEntityEvents* events;
        if (static_cast<const CThing*>(PThing.GetPItem())->PeekTC(TCI_ENTITY_EVENTS, &events)) {
            NEntityEvents::CEventHitBy* event;
            if (events->GetEvent(&event, GFFilter_Bind4(NEntityEvents::CIsHitEventHitByShot(), NEntityEvents::CIsHitEventHitByThingWithScriptName(script_name),
                    NEntityEvents::CIsEventCreatedBeforeOrOn(current), NEntityEvents::CIsEventCreatedAfter(last)))) {
                buildup_time = event->GetBuildupTime();
                return true;
            }
        }
    }
    return false;
}
