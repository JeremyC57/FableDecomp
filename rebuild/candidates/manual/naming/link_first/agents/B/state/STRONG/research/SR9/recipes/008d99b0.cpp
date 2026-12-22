// Leaf: ?FrameUpdate@CModeJackOfBladesDeath@NCreatureMode@@UAEXXZ
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CDefPointer.h"
#include "engine/CJackOfBladesBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode.h"

namespace NCreatureMode {
class CModeJackOfBladesDeath : public CModeStandBase {
public:
    virtual void FrameUpdate();
private:
    CAnimFilterOfGroup Filter;                       // +0x68
    C3DVector          StartPos;                     // +0x74
    long               Timer;                        // +0x80
};

void CModeJackOfBladesDeath::FrameUpdate()
{
    CDefPointer<const CJackOfBladesBattleDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    GetParentThing().GetPhysicsTC()->EnableGravity(false);
    float t = (float)Timer / (long)(CMainGameComponent::GetConstantFPS() * def->DeathScreamTime);
    C3DVector target = StartPos + C3DVector(0.0f, 0.0f, def->DeathHeight);
    C3DVector position = (target - StartPos) * t + StartPos;
    GetParentThing().GetPhysicsTC()->SetPosition(position);
    if (++Timer > CMainGameComponent::GetConstantFPS() * def->DeathScreamTime) {
        CTCCreatureModeManager* modes = 0;
        GetParentThing().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(MODE_JACK_OF_BLADES_DEATH);
        return;
    }
}
}
