// CCombatActionBase::GetStrikeEventHelperName() const -- the helper point name of the active strike event first to finish, unless
//   it is a legacy event; else the empty string.
// Leaf: ?GetStrikeEventHelperName@CCombatActionBase@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008570D0, 115 bytes (CCharString returned through the hidden pointer, `ret 4`). Self: Ego_r +
//   FableWin (public virtual const). Also: CCharString::CCharString(const CCharString&) 0x0099EC30, CCharString::CCharString(const
//   char*, long) 0x0099EBF0 (the "" literal 0x0122D70E). Shape: each return copy-constructs the hidden result in place.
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

CCharString CCombatActionBase::GetStrikeEventHelperName() const
{
    const CStrikeEvent* pstrike_event = GetPActiveStrikeEvent();
    if (pstrike_event) {
        if (!pstrike_event->Legacy)
            return pstrike_event->HelperPointName;
    }
    return CCharString("", -1);
}
