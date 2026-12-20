#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHFLOURISHWITHOUTHITTINGANYTHING_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHFLOURISHWITHOUTHITTINGANYTHING_H
// NEntityEvents::CEventAttackedWithFlourishWithoutHittingAnything (new shared header, kit LF10_EVTBASE_1): RTTI .?AVCEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@, vtable 0x01277874
// (rebuild/manifest/rtti-vtables-full.tsv: slot 0 the deleting destructor 0x0087DD70, slot 1 GetType 0x0087C760, slot 2 CEventBase::OnAdd
// 0x0057A4FC, slot 3 0x00810E60 (CEventBase::GetLifeTime), slot 4 CEventBase::IsReadyToDie 0x0057A4FF). Base NEntityEvents::CEventBase. 8 bytes, no members of its own (Ego_r.pdb).
// Names (Ego_r.pdb / FableWin.pdb / Ego_d name sets): ??_GCEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@UAEPAXI@Z, ??1CEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@UAE@XZ,
// ?GetType@CEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@UBE?AW4EEventType@2@XZ; ??0CEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@QAE@XZ, inline in retail (CCreatureActionInterruptableMidAttackAutoTurn::FrameUpdate 0x0087CB10).
// Destructor: implicit, as retail has it. The deleting destructor 0x0087DD70 only stores the CEventBase vtable 0x0124F2C4 and frees the
// object (no ~CEventAttackedWithFlourishWithoutHittingAnything / ~CEventBase call), so the class declares none and takes CEventBase from the canonical event header with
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
class CEventAttackedWithFlourishWithoutHittingAnything : public CEventBase {
public:
    CEventAttackedWithFlourishWithoutHittingAnything() { }
    virtual EEventType GetType() const;                                  // slot 1, 0x0087C760
};
} // namespace NEntityEvents
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTATTACKEDWITHFLOURISHWITHOUTHITTINGANYTHING_H
