// Leaf: ?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ
// CCreatureActionBase::GetActionStartRunningTimeSeconds() -- the action's running time scaled by the
// "start running" animation event time, or -1.0f when the action has no anim or no such event
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006923A0, length 88 bytes (+ int3 padding).
// Callees: vtable slot 7 (+0x1c, long: the action's anim id), NAnimationEvents::GetGameEventManager
// @ 0x006F90B0 (returns the global @ 0x013BABB4),
// CManager::AnimHasEvent(ulong, const CCharString&) @ 0x006F9720, vtable slot 63 (+0xfc, float),
// CManager::GetEventTimeInSeconds(ulong, const CCharString&) @ 0x006F9790. The event name is the
// static CCharString @ 0x013BAC8C (passed by reference twice); the failure result is the float
// pool constant -1.0f @ 0x0122DEE0. The slot-63 result is parked in the one frame slot (`push ecx`)
// across the second manager call and multiplied by that call's result.
// engine/CCreatureActionBase.h (PDB) only supplies the vtable-less layout; the virtual slots are
// reached through a vtable-shaped view of `this` as in the landed UpdateActionRunningTime.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAC8C ACTION_LATEST_START_TIME (global, const; initializer 0x0121E8E0), was g_startRunningEventName_013bac8c.
// Switch route (NF514, R513-3 step 0): the self was ?GetActionStartRunningTimeSeconds@CCreatureActionBase_Methods@@QAEMXZ on a made-up
//   derived view; it is now the PDB member (Ego_r.pdb + FableWin.pdb ?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ,
//   protected virtual const; RTTI slot 64 of 405 CCreatureActionBase-derived vftables, one slot index) on engine/CCreatureActionBase.h
//   under FABLE_RETAIL_CCREATUREACTIONBASE (the 0x006927F0 preamble). The two virtual callees are the header's own slots 7
//   GetAnimationIndex and 63 GetActionSpeedParameter (RHP16-1: the landed selves 0x00692870 / 0x00692C30), replacing the made-up
//   CCreatureActionBaseVirtuals view. Bytes unchanged.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"

extern const CCharString ACTION_LATEST_START_TIME;   // 0x013BAC8C

float CCreatureActionBase::GetActionStartRunningTimeSeconds() const
{
    long animID = GetAnimationIndex();
    if (animID > 0) {
        NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
        if (manager.AnimHasEvent(animID, ACTION_LATEST_START_TIME)) {
            float runningTime = GetActionSpeedParameter();
            return manager.GetEventTimeInSeconds(animID, ACTION_LATEST_START_TIME) * runningTime;
        }
    }
    return -1.0f;
}
