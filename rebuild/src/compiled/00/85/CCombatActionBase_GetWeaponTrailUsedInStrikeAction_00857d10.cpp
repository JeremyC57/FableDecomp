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
// Functor (FableWin.pdb 0x0282BF40 ctor `(long)`, 0x0282BF80 GetResult `QBEPBV..CStrikeEvent`, 0x0282FD70 operator() taking
//   `const CCountedPointer<CStrikeEvent>&`; Ego_r struct_layouts: CurrentFrame +0, PBestStrikeEvent +4, SmallestEndFrame +8, 12
//   bytes): initial SmallestEndFrame 1000000 (`mov esi,0F4240h`, as the landed sibling 0x00856F80); the IMPLICIT copy constructor
//   (the temporary is built in registers and copied into the argument slot `sub esp,0Ch ; mov ebx,esp`). operator() is expanded
//   only inside the for_each COMDAT: declared here.
// Iterator: FableWin's `std::_List_const_iterator<std::_List_val<T,allocator<T> > >` (one node pointer) is declared here as the
//   template-argument spelling of the call only; it is built from the shared STLport list's begin() / end() node.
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
#include "engine/CCombatActionBase.h"
class CTCWeaponTrail;

namespace std {
template <class _Ty, class _Alloc> class _List_val;
template <class _Mylist> class _List_const_iterator {
public:
    _List_const_iterator(_List_node_base* node) : _Ptr(node) { }
    _List_node_base* _Ptr;
};
template <class _InIt, class _Fn1> _Fn1 FABLE_FASTCALL for_each(_InIt first, _InIt last, _Fn1 func);   // 0x0085A960
}

namespace {
class CGetActiveStrikeEventThatIsFirstToFinish {
public:
    CGetActiveStrikeEventThatIsFirstToFinish(long current_frame)
        : CurrentFrame(current_frame), PBestStrikeEvent(0), SmallestEndFrame(1000000) { }
    void operator()(const CCountedPointer<CCombatActionBase::CStrikeEvent>& strike_event);
    const CCombatActionBase::CStrikeEvent* GetResult() const { return PBestStrikeEvent; }
private:
    long CurrentFrame;                                      // +0x00
    CCombatActionBase::CStrikeEvent* PBestStrikeEvent;      // +0x04
    long SmallestEndFrame;                                  // +0x08
};
}

typedef std::_List_const_iterator<std::_List_val<CCountedPointer<CCombatActionBase::CStrikeEvent>,
    std::allocator<CCountedPointer<CCombatActionBase::CStrikeEvent> > > > CStrikeEventConstIterator;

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
