// CCombatSequenceBase::PushAction(CCombatAction& action) -- append the action (an 8-byte counted pointer) to CombatActions and count it in NoAvailableActions
// Leaf: ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B0B10, 80 bytes (to the `ret 4` at 0x008B0B5D), thiscall.
// Name: Ego_r.pdb 0x008EC0B0 + FableWin.pdb ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z (protected); the callers are the
//   CCombatSequence_* OnCreate bodies. The manifest's "std::vector::push_back" is the inlined body.
// Callees: vector<CCombatAction>::_M_insert_overflow(pos, x, __false_type, 1, true) 0x008B3350.
// Model (agent BEH45, 2026-12-07, run uLC): the shared engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS declares
//   PushAction) with its std::vector<CCombatAction> and engine/CCombatAction.h, was a row-local class with a hand-written vector and a
//   same-TU stand-in overflow body. STLport push_back expands (CCombatAction's implicit copy constructor runs the counted pointer's inline
//   one); FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY leaves _M_insert_overflow a declaration (the landed row 0x008B3350 owns it), which gives
//   the retail leaf and no NEQ overflow copy.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceBase.h"

void CCombatSequenceBase::PushAction(CCombatAction& action)
{
    CombatActions.push_back(action);
    ++NoAvailableActions;
}
