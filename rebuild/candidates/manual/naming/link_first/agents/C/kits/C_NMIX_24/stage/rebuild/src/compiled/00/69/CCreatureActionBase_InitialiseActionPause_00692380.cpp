// CCreatureActionBase::InitialiseActionPause() -- asks the event manager whether the action's animation has the event ACTION_PAUSE_ON_THIS_FRAME; the answer is not used
// Leaf: ?InitialiseActionPause@CCreatureActionBase@@AAEXXZ
// Name: Ego_r.pdb 0x00518CA0, FableWin.pdb 0x01DB4C10 and Ego_d.pdb: ?InitialiseActionPause@CCreatureActionBase@@AAEXXZ; the caller 0x00694890 (UpdateActionAnimation) binds it.
// Callees: GetAnimationIndex (slot 7), NAnimationEvents::GetGameEventManager 0x006F90B0, NAnimationEvents::CManager::AnimHasEvent 0x006F9720.
// Data symbol (NF415, 2026-11-25): the event name was the bare VA 0x13bac90; it is the const CCharString
//   ACTION_PAUSE_ON_THIS_FRAME @ 0x013BAC90 (Ego_r.pdb + FableWin.pdb `dynamic initializer for 'ACTION_PAUSE_ON_THIS_FRAME'';
//   reloc_bindings ?ACTION_PAUSE_ON_THIS_FRAME@@3VCCharString@@B, defined by the landed initializer row 0x0121E900).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_CCREATUREACTIONBASE_UPDATEANIM
#include "engine/CCreatureActionBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
extern const CCharString ACTION_PAUSE_ON_THIS_FRAME;   // 0x013BAC90

void CCreatureActionBase::InitialiseActionPause()
{
    long animation = GetAnimationIndex();
    if (animation > 0) {
        NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
        manager.AnimHasEvent(animation, ACTION_PAUSE_ON_THIS_FRAME);
    }
}
