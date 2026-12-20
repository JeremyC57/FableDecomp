#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHBAREHANDSWITHOUTHITTINGANYTHING_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHBAREHANDSWITHOUTHITTINGANYTHING_H
// NEntityEvents::CEventAttackedWithBareHandsWithoutHittingAnything (new shared header, kit LF10_EVTBASE_1): RTTI .?AVCEventAttackedWithBareHandsWithoutHittingAnything@NEntityEvents@@, vtable 0x0127649C
// (rebuild/manifest/rtti-vtables-full.tsv: slot 0 the deleting destructor 0x0085A7D0, slot 1 GetType 0x0085A450, slot 2 CEventBase::OnAdd
// 0x0057A4FC, slot 3 0x00810E60 (CEventBase::GetLifeTime), slot 4 CEventBase::IsReadyToDie 0x0057A4FF). Base NEntityEvents::CEventBase. 8 bytes, no members of its own (the 8-byte `new` in 0x00859D80).
// Names (Ego_r.pdb / FableWin.pdb / Ego_d name sets): ??_GCEventAttackedWithBareHandsWithoutHittingAnything@NEntityEvents@@UAEPAXI@Z, ??1CEventAttackedWithBareHandsWithoutHittingAnything@NEntityEvents@@UAE@XZ,
// ?GetType@CEventAttackedWithBareHandsWithoutHittingAnything@NEntityEvents@@UBE?AW4EEventType@2@XZ; ??0CEventAttackedWithBareHandsWithoutHittingAnything@NEntityEvents@@QAE@XZ, inline in retail (CCombatActionBase::FrameUpdate 0x00859D80).
// Destructor: implicit, as retail has it. The deleting destructor 0x0085A7D0 only stores the CEventBase vtable 0x0124F2C4 and frees the
// object (no ~CEventAttackedWithBareHandsWithoutHittingAnything / ~CEventBase call), so the class declares none and takes CEventBase from the canonical event header with
// FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR (the inline empty ~CEventBase, the landed home 0x0057A502). The macro is set here
// only while CEventBase is still undefined; an includer that already has a CEventBase must have taken it from that header with the
// macro. VC7.1 compiles the implicit deleting destructor under the optimise state at this class definition, and the canonical header's
// region ends with optimize("", on): a size-mode includer includes engine/NEntityEvents_CEventCreatureCharging.h first, restates
// its optimize pragmas, then includes this header.
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
namespace NEntityEvents {
class CEventAttackedWithBareHandsWithoutHittingAnything : public CEventBase {
public:
    CEventAttackedWithBareHandsWithoutHittingAnything() { }
    virtual EEventType GetType() const;                                  // slot 1, 0x0085A450
};
} // namespace NEntityEvents
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHBAREHANDSWITHOUTHITTINGANYTHING_H
