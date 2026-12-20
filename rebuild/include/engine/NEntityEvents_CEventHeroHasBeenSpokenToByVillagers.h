#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOKENTOBYVILLAGERS_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOKENTOBYVILLAGERS_H
// NEntityEvents::CEventHeroHasBeenSpokenToByVillagers (new shared header, kit LF10_EVTBASE_1): RTTI .?AVCEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@, vtable 0x01276E00
// (rebuild/manifest/rtti-vtables-full.tsv: slot 0 the deleting destructor 0x00864E00, slot 1 GetType 0x00864160, slot 2 CEventBase::OnAdd
// 0x0057A4FC, slot 3 0x00810EA0 (its own GetLifeTime), slot 4 CEventBase::IsReadyToDie 0x0057A4FF). Base NEntityEvents::CEventBase. 8 bytes, no members of its own (the 8-byte `new` in 0x008643A0).
// Names (Ego_r.pdb / FableWin.pdb / Ego_d name sets): ??_GCEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@UAEPAXI@Z, ??1CEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@UAE@XZ,
// ?GetType@CEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@UBE?AW4EEventType@2@XZ; ??0CEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@QAE@XZ, inline in retail (NCreatureAI::Talk 0x008643A0).
// Destructor: implicit, as retail has it. The deleting destructor 0x00864E00 only stores the CEventBase vtable 0x0124F2C4 and frees the
// object (no ~CEventHeroHasBeenSpokenToByVillagers / ~CEventBase call), so the class declares none and takes CEventBase from the canonical event header with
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
class CEventHeroHasBeenSpokenToByVillagers : public CEventBase {
public:
    CEventHeroHasBeenSpokenToByVillagers() { }
    virtual EEventType GetType() const;                                  // slot 1, 0x00864160
    virtual long GetLifeTime() const;                                   // slot 3, 0x00810EA0 (?GetLifeTime@CEventHeroHasBeenSpokenToByVillagers@NEntityEvents@@UBEJXZ)
};
} // namespace NEntityEvents
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOKENTOBYVILLAGERS_H
