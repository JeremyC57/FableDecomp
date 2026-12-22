// Leaf: ?InitialiseActionEvents@CCreatureActionBase@@AAEXXZ
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_CTHING_PEEKWORLD_FRIEND_CREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_UPDATEANIM
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_SETASFINISHED
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_C3DANIMATIONINFO_LOADING
#define FABLE_RETAIL_CANIMATIONENTRY
#define FABLE_RETAIL_CANIMATIONENTRY_GETFLAGS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/GFLimit.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
void CCreatureActionBase::InitialiseActionEvents()
{
    if (CMainGameComponent::Get()->IsEditorActive())
        return;
    CGameCameraManager* camera_manager;
    PCreature->GetWorld().GetGameCamera()->GetCameraManager(&camera_manager);
    long animation = GetAnimationIndex();
    if (animation <= 0)
        return;
    long frames_per_second = CMainGameComponent::GetConstantFPS();
    NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
    std::vector<CCharString> names;
    manager.GetEventNames(animation, names);
    for (std::vector<CCharString>::iterator it = names.begin(); it != names.end(); ++it) {
        long end = it->FindCharPos(' ');
        if (end == -1)
            end = it->GetLength();
        CCharString hook = it->GetSubString(0, end);
        std::map<CCharString, CCountedPointer<NCreatureAction::CActionEventBase> >::iterator node = RegisteredActionEvents.find(hook);
        if (node != RegisteredActionEvents.end()) {
            float seconds = manager.GetEventTimeInSeconds(animation, *it);
            long frame = (long)(GetAnimDelayTime() + frames_per_second * seconds);
            NCreatureAction::CActionEventBase* prototype = (*node).second.Get();
            CCountedPointer<NCreatureAction::CActionEventBase> event;
            event.Reset(prototype->Alloc(frame, *PCreature.operator->(), *camera_manager));
            if (event->SetDataFromString(*it))
                ActionEvents.push_back(event);
        }
    }
}
