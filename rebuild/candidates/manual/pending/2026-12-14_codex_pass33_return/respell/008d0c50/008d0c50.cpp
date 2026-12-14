// CGameScriptThing::MsgIsTriggeredBy(const CCharString& name) const -- whether this live thing received a "triggered" entity event (type 7) during the current script frame interval from a live thing whose script name matches (any triggerer for an empty name)
// Leaf: ?MsgIsTriggeredBy@CGameScriptThing@@UBE_NABVCCharString@@@Z
// Flags: /O2 /Oy /W3
// Original CGameScriptThing overrides, slots 17 and 20. CQuestManager
// contributes the active script's frame interval. The component lookup
// uses TCI_ENTITY_EVENTS. The two event classes store their typed source
// at +8 and the getters are const in FableWin.
// Inline-budget: the empty string check calls the CBasicString literal
// overload. The name comparison expands the length and calls Compare.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_SCRIPT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSCRIPTBASE_GETPACTIVETHREAD_INLINE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_SCRIPTFRAMES_INLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_EVENT_ORIGINATORS_PASS33
#include "fable_compiler.h"
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventTriggered.h"

bool CGameScriptThing::MsgIsTriggeredBy(const CCharString& name) const
{
    if (IS_THING_ALIVE(PThing)) {
        CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
        long last = quest && quest->HasScript() ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
        long current = quest && quest->HasScript() ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
        const CTCEntityEvents* events;
        if (PThing->PeekTC(&events)) {
            for (std::list<CCountedPointer<NEntityEvents::CEventBase> >::const_iterator it = events->GetEvents().begin();
                 it != events->GetEvents().end(); ++it) {
                NEntityEvents::CEventBase* event = (*it).Get();
                if (event->GetType() == NEntityEvents::EVENT_TRIGGERED &&
                    event->GetWorldFrame() > last && event->GetWorldFrame() <= current) {
                    NEntityEvents::CEventTriggered* info = static_cast<NEntityEvents::CEventTriggered*>(event);
                    if (info->GetPTriggeredBy()) {
                        CScriptThing script = info->GetPTriggeredBy()->GetScriptThing();
                        if (ScriptTextEquals(name, "") || name == script.GetName())
                            return true;
                    }
                }
            }
        }
    }
    return false;
}
