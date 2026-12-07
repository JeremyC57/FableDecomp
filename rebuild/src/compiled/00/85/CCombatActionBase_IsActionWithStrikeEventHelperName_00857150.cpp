// CCombatActionBase::IsActionWithStrikeEventHelperName() const -- the active strike event first to finish exists and is not a
//   legacy event (a legacy event has no helper point name).
// Leaf: ?IsActionWithStrikeEventHelperName@CCombatActionBase@@MBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00857150, 78 bytes (+ int3 padding). Self: Ego_r + FableWin (protected virtual const).
// Shape: `cmp byte ptr [eax],0 ; jne false` on the event's Legacy byte (+0), nested ifs, `mov al,1` / `xor al,al`.
// Port (agent BEH40, the strike-event for_each family): every row-local model (CStrikeEvent, node, iterator, list, functor,
//   CCombatActionBase) is gone: the full-PDB engine/CCombatActionBase.h branch (FramesRunning +0x1c, StrikeEvents +0xbc, the
//   CStrikeEvent of FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE) and engine/CCombatActionBase_STLHelpers.h (the const GetPActiveStrikeEvent,
//   Ego_r 0x008371A0 + FableWin 0x0282BE60, expanded inline as in retail: `FABLE_RETAIL_CCOMBATACTIONBASE_GETPACTIVESTRIKEEVENT_INLINE`).
// Callee: std::for_each 0x0085A960, spelt as FableWin.pdb 0x0282EE40 (the `_List_const_iterator` instance over the anonymous-
//   namespace CGetActiveStrikeEventThatIsFirstToFinish; the `?A0x` hash is this TU's) instead of the made-up
//   `?for_each@@YI?AUCGetActiveStrikeEventThatIsFirstToFinish@@UCStrikeEventIterator@@0U1@@Z`. `__fastcall` (YI): the functor result through the
//   hidden pointer in ecx, end (`push ecx` = head) and begin (`push edi` = head->next) pushed after the functor, which is built in
//   registers (`xor edx,edx`, `mov esi,0F4240h`) and copied into the argument slot by its implicit copy ctor
//   (`sub esp,0Ch ; mov ebx,esp`); the result is read through the returned pointer (`mov eax,[eax+4]`, GetResult()).
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_VIRTUALS
#define FABLE_RETAIL_CTHINGPHYSICAL_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE
#define FABLE_RETAIL_CCOMBATACTIONBASE_GETPACTIVESTRIKEEVENT_INLINE
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase_STLHelpers.h"

bool CCombatActionBase::IsActionWithStrikeEventHelperName() const
{
    const CStrikeEvent* pstrike_event = GetPActiveStrikeEvent();
    if (pstrike_event) {
        if (!pstrike_event->Legacy)
            return true;
    }
    return false;
}
