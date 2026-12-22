// Leaf: ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PARENTTHING_ACCESS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST_PUSHFRONT_NOINLINE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_CISTYPE
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTCBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCLook.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCCreatureModeManager.h"
bool CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase> mode)
{
    unsigned long type = mode->GetType();
    std::list<CCountedPointer<CModeBase> >::iterator end = PModes.end();
    std::list<CCountedPointer<CModeBase> >::iterator it = std::find_if(PModes.begin(), end, CModeBase::CIsType(type));
    if (it != PModes.end())
        return false;
    unsigned long replacedType = 0;
    if (!PModes.empty()) {
        if (PModes.front()->IsRemoveOnDeactivate())
            replacedType = PModes.front()->GetType();
        PModes.front()->OnDeactivate();
        PModes.push_front(mode);
        PModes.front()->OnActivate();
    } else {
        PModes.push_front(mode);
        PModes.front()->OnActivate();
    }
    CTCLook* look;
    if (ParentThing->GetTC(TCI_LOOK, &look))
        look->UpdateTurningAnims();
    long idleDelay = (long)(CMainGameComponent::GetConstantFPS() * 30.0f);
    TimeForNextIdleMode = CWorld::GetFrame() + idleDelay;
    if (replacedType)
        RemoveMode(replacedType);
    return true;
}
