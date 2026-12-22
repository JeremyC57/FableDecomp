// CGameScriptInterface::EntityFollowThing: lets the follower follow the hero and tells it that the target performed the follow expression.
// Leaf: ?EntityFollowThing@CGameScriptInterface@@UBEXABVCScriptThing@@0M_N@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_SCRIPTEDTHING_STOP_INLINE_SIZE
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_CTOR_BODY
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"

class CExpressionDef;

void CGameScriptInterface::EntityFollowThing(const CScriptThing& follower, const CScriptThing& target, float distance, bool keep_up) const
{
    if (!follower.IsAlive())
        return;
    if (!target.IsAlive())
        return;
    CThing* target_thing = target.GetPThing();
    CThing* follower_thing = follower.GetPThing();
    CDefPointer<const CExpressionDef> def;
    CGameDefinitionManager::Get().GetDef("EXPRESSION_FOLLOW", &def);
    CTCEntityEvents* events;
    if (follower_thing->GetTC(TCI_ENTITY_EVENTS, &events)) {
        EntitySetAsAllowedToFollowHero(follower, true);
        events->AddEvent(new NEntityEvents::CEventExpressionPerformedTo(static_cast<CThingCreatureBase*>(target_thing), 0, def,
                                                                        static_cast<long>(distance), keep_up));
    }
}
