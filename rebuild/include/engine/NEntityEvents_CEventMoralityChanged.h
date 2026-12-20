#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTMORALITYCHANGED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTMORALITYCHANGED_H
// NEntityEvents::CEventMoralityChanged (new shared header, kit LF10_EVTBASE_1): RTTI .?AVCEventMoralityChanged@NEntityEvents@@, vtable 0x0124F2DC
// (rebuild/manifest/rtti-vtables-full.tsv: slot 0 the deleting destructor 0x0057F36F, slot 1 GetType 0x0057A535, slot 2 CEventBase::OnAdd
// 0x0057A4FC, slot 3 0x00810E60 (CEventBase::GetLifeTime), slot 4 CEventBase::IsReadyToDie 0x0057A4FF). Base NEntityEvents::CEventBase. Ego_r.pdb layout (struct_layouts_egor.tsv): 12 bytes, ChangedBy +0x08.
// Names (Ego_r.pdb / FableWin.pdb / Ego_d name sets): ??_GCEventMoralityChanged@NEntityEvents@@UAEPAXI@Z, ??1CEventMoralityChanged@NEntityEvents@@UAE@XZ,
// ?GetType@CEventMoralityChanged@NEntityEvents@@UBE?AW4EEventType@2@XZ; ??0CEventMoralityChanged@NEntityEvents@@QAE@J@Z, inline in retail (CTCHeroStats::SetMorality 0x0057C2E6 stores the vtable and ChangedBy in place).
// Destructor: implicit, as retail has it. The deleting destructor 0x0057F36F only stores the CEventBase vtable 0x0124F2C4 and frees the
// object (no ~CEventMoralityChanged / ~CEventBase call), so the class declares none and takes CEventBase from the canonical event header with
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
class CEventMoralityChanged : public CEventBase {
public:
    CEventMoralityChanged(long changed_by) : ChangedBy(changed_by) { }
    virtual EEventType GetType() const;                                  // slot 1, 0x0057A535
private:
    long ChangedBy;                                                      // +0x08
};
} // namespace NEntityEvents
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTMORALITYCHANGED_H
