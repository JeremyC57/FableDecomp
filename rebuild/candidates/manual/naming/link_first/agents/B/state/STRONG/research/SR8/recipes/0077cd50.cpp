// Leaf: ?FrameUpdate@CTCHighlightItem@@UAEXXZ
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
#define FABLE_RETAIL_CHIGHLIGHTITEMDEF
#define FABLE_RETAIL_CTCHIGHLIGHTITEM
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE_GAMEQUERIES
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CTHING_SETASRENDEREDTHISFRAME
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHighlightItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHighlightItem.h"
#include "engine/CMainGameComponent.h"

void CTCHighlightItem::FrameUpdate()
{
    if (StartRunning) {
        CDefPointer<const CHighlightItemDef> def;
        ParentThing->PeekBaseDef().GetSubDef(&def);
        if (LifeTimer > def->StartAsRunningDelay * CMainGameComponent::GetConstantFPS())
            DoStartRunning();
        ParentThing->SetAsRenderedThisFrame(15);
        ++LifeTimer;
    } else if (Running) {
        DoMovement();
        ++LifeTimer;
    }
}
