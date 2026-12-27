// CGameScriptThing::MsgWhoExpressedToMe() const -- the script thing of the creature that performed an expression to this live thing in the current script frame interval, else the null script thing
// Leaf: ?MsgWhoExpressedToMe@CGameScriptThing@@UBE?AVCScriptThing@@XZ
// Class table 0x012852CC, slot 30. Retail: Fable.exe 0x008D1DD0, thiscall, `ret 4` (the hidden CScriptThing result).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the const lower bound of the component map 0x004365B0 (component 0x42, CTCEntityEvents), the event's GetType (slot 1),
//   CThing::GetScriptThing 0x004C7E50, CGameScriptThingManager::GetNullScriptThing 0x00704730. Data: CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass 0x013B89FC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_SCRIPT
#define FABLE_RETAIL_CQUESTMANAGER_GAMESCRIPTTHINGMANAGER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSCRIPTBASE_GETPACTIVETHREAD_INLINE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_SCRIPTFRAMES_INLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETTERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
#include "engine/CGameScriptThingManager.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/GFDebugPDynamicCast.h"

CScriptThing CGameScriptThing::MsgWhoExpressedToMe() const
{
    if (IS_THING_ALIVE(PThing)) {
        CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
        long last_frame = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
        long current_frame = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
        const CThing* thing = PThing.operator->();
        if (thing->HasTC(TCI_ENTITY_EVENTS)) {
            const CTCEntityEvents* events = GFDebugPDynamicCast(&thing->GetTC(TCI_ENTITY_EVENTS), (const CTCEntityEvents*)0);
            for (std::list<CCountedPointer<NEntityEvents::CEventBase> >::const_iterator it = events->GetEvents().begin();
                 it != events->GetEvents().end(); ++it) {
                NEntityEvents::CEventBase* event = (*it).Get();
                if (event->GetType() == NEntityEvents::CEventExpressionPerformedTo::StatGetType()
                    && event->WorldFrame > last_frame && event->WorldFrame <= current_frame) {
                    NEntityEvents::CEventExpressionPerformedTo* expression = GFDebugPDynamicCast(event, (NEntityEvents::CEventExpressionPerformedTo*)0);
                    if (expression->GetPPerformedBy())
                        return expression->GetPPerformedBy()->GetScriptThing();
                }
            }
        }
    }
    return CQuestManager::Get().GetGameScriptThingManager().GetNullScriptThing();
}
