// CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long& strike_event_index) const -- the active strike event that is first to
//   finish (for_each over StrikeEvents with the anonymous-namespace CGetActiveStrikeEventThatIsFirstToFinish functor); for a live
//   weapon thing: store the event's StrikeEventIndex and return its weapon-trail component (interface 0x4C), else 0.
// Leaf: ?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00857D10, 164 bytes (+ int3 padding), thiscall `ret 4`; vftable slot 43 of every
//   CCombatActionBase-derived class. Self: Ego_r.pdb 0x00838280 + FableWin.pdb 0x0282BBE0 (protected virtual const, `long&`).
// Port (agent BEH38, landing beh37 ruling 4): the full-PDB CCombatActionBase.h branch (StrikeEvents +0xBC, the CStrikeEvent of
//   FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE: StrikeEventIndex +8, PWeapon CIntelligentPointer<const CThing> +0x14) replaces the
//   row-local CCombatActionBase / CStrikeEvent / list models and the made-up `CGetActiveStrikeEventThatContainsFrame::ForEach`.
// Callees: std::for_each 0x0085A960, spelt as FableWin.pdb 0x0282EE40 (the `_List_const_iterator` instance over the anonymous-
//   namespace CGetActiveStrikeEventThatIsFirstToFinish; the method is const, so the const_iterator instance); `__fastcall` (YI),
//   the functor result through the hidden pointer in ecx, both iterators and the functor pushed. CBaseIntelligentPointer::GetPItem
//   0x00A01B50; CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (the inline CThing::GetTC, non-const: retail calls the
//   non-const LowerBound, so the weapon is used through a non-const CThing*).
// Functor / iterator (agent BEH40): the uWT row-local `std::_List_val` / `std::_List_const_iterator` models and the
//   anonymous-namespace CGetActiveStrikeEventThatIsFirstToFinish (FableWin.pdb 0x0282BF40 ctor `(long)`, 0x0282BF80 GetResult,
//   0x0282FD70 operator(); Ego_r struct_layouts CurrentFrame +0, PBestStrikeEvent +4, SmallestEndFrame +8) moved verbatim onto the
//   shared engine/CCombatActionBase_STLHelpers.h (landing beh38 ruling 1, landing beh39 ruling 3); the call is unchanged.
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
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase_STLHelpers.h"
class CTCWeaponTrail;

CTCWeaponTrail* CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long& strike_event_index) const
{
    const CStrikeEvent* pstrike_event = std::for_each(CStrikeEventConstIterator(StrikeEvents.begin()._M_node),
        CStrikeEventConstIterator(StrikeEvents.end()._M_node), CGetActiveStrikeEventThatIsFirstToFinish(FramesRunning)).GetResult();
    if (pstrike_event) {
        CThing* pweapon = const_cast<CThing*>(pstrike_event->PWeapon.Get());
        if (pweapon && !pweapon->IsDead()) {
            strike_event_index = pstrike_event->StrikeEventIndex;
            CTCWeaponTrail* ptc_weapon_trail;
            if (!pweapon->IsDead() && pweapon->GetTC(TCI_WEAPON_TRAIL, &ptc_weapon_trail))
                return ptc_weapon_trail;
        }
    }
    return 0;
}
