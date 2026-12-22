// Leaf: ?OnThingWithScriptNameApplied@CThingSwitch@@UAEXABVCCharString@@ABVC3DVector@@AAVCThingCreatureBase@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGSWITCHDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGSWITCH_PEEKDEFINITION_EXPANDED
#define FABLE_RETAIL_CTHINGSWITCH_OVERRIDES
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/_quarantine/CThingSwitchDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingGameObject.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventTriggered.h"
#include "engine/CThingSwitch.h"

#include <math.h>
#pragma intrinsic(sqrt, fabs)
void CThingSwitch::OnThingWithScriptNameApplied(const CCharString& name, const C3DVector& pos, CThingCreatureBase& thing)
{
    ESwitchTriggerType trigger_type = PeekDefinition()->TriggerType;
    if (trigger_type == (ESwitchTriggerType)6 && !Triggered && TriggerableObjectScriptName == name) {
        const C3DVector& here = PeekPos();
        float dx = here.X - pos.X;
        float dy = here.Y - pos.Y;
        float distance = (float)fabs(sqrt(dx * dx + dy * dy));
        if (distance < GetTriggerRadius()) {
            CTCEntityEvents* events;
            if (GetTC(&events))
                events->AddEvent(new NEntityEvents::CEventTriggered(thing));
            Triggered = true;
        }
    }
}
