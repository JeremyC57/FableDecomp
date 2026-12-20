#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHMELEEWEAPONWITHOUTHITTINGANYTHING_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHMELEEWEAPONWITHOUTHITTINGANYTHING_H
// NEntityEvents::CEventAttackedWithMeleeWeaponWithoutHittingAnything (new shared header, kit LF10_EVTBASE_1): RTTI .?AVCEventAttackedWithMeleeWeaponWithoutHittingAnything@NEntityEvents@@, vtable 0x01276484
// (rebuild/manifest/rtti-vtables-full.tsv: slot 0 the deleting destructor 0x0085A7B0, slot 1 GetType 0x0085A430, slot 2 CEventBase::OnAdd
// 0x0057A4FC, slot 3 0x00810E60 (CEventBase::GetLifeTime), slot 4 CEventBase::IsReadyToDie 0x0057A4FF). Base NEntityEvents::CEventBase. 8 bytes, no members of its own (the 8-byte `new` in 0x00859D80).
// Names (Ego_r.pdb / FableWin.pdb / Ego_d name sets): ??_GCEventAttackedWithMeleeWeaponWithoutHittingAnything@NEntityEvents@@UAEPAXI@Z, ??1CEventAttackedWithMeleeWeaponWithoutHittingAnything@NEntityEvents@@UAE@XZ,
// ?GetType@CEventAttackedWithMeleeWeaponWithoutHittingAnything@NEntityEvents@@UBE?AW4EEventType@2@XZ; ??0CEventAttackedWithMeleeWeaponWithoutHittingAnything@NEntityEvents@@QAE@XZ, inline in retail (CCombatActionBase::FrameUpdate 0x00859D80).
// Destructor: implicit, as retail has it. The deleting destructor 0x0085A7B0 only stores the CEventBase vtable 0x0124F2C4 and frees the
// object (no ~CEventAttackedWithMeleeWeaponWithoutHittingAnything / ~CEventBase call), so the class declares none and takes CEventBase from the canonical event header with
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
class CEventAttackedWithMeleeWeaponWithoutHittingAnything : public CEventBase {
public:
    CEventAttackedWithMeleeWeaponWithoutHittingAnything() { }
    virtual EEventType GetType() const;                                  // slot 1, 0x0085A430
};
} // namespace NEntityEvents
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHMELEEWEAPONWITHOUTHITTINGANYTHING_H
