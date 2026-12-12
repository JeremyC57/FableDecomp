// Leaf: ?FrameUpdate@CTCActivationReceptorBase@@UAEXXZ
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "engine/CIsTriggerActivated.h"
#include "stlport/targeting_algorithms.h"

#include "engine/CWorld.h"
#include "engine/CTCActivationReceptorBase.h"

void CTCActivationReceptorBase::FrameUpdate()
{
    if (Triggers.empty())
        return;
    if (Activated) {
        if (DeactivateAfterSetTime) {
            long frames_after_activation = CWorld::GetFrame() - FrameAtLastActivation;
            if (frames_after_activation == FramesAfterActivationToDeactivate)
                Deactivate();
        }
        return;
    }
    bool activate = false;
    switch (LogicType) {
    case LOGIC_TYPE_AND:
    case LOGIC_TYPE_NAND:
    {
        TTriggerContainer::iterator trigger_it = std::find_if(Triggers.begin(), Triggers.end(), std::not1(CIsTriggerActivated()));
        if (trigger_it == Triggers.end())
            activate = true;
        if (LogicType == LOGIC_TYPE_NAND)
            activate = !activate;
        break;
    }
    case LOGIC_TYPE_OR:
    case LOGIC_TYPE_NOR:
    {
        TTriggerContainer::iterator trigger_it = std::find_if(Triggers.begin(), Triggers.end(), CIsTriggerActivated());
        if (trigger_it != Triggers.end())
            activate = true;
        if (LogicType == LOGIC_TYPE_NOR)
            activate = !activate;
        break;
    }
    }
    if (activate)
        Activate();
}
