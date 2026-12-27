#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTTALKEDTO_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTTALKEDTO_H
// NEntityEvents::CEventTalkedTo (new, LF12, kit LF12_EVTGDEL_2): RTTI .?AVCEventTalkedTo@NEntityEvents@@ : NEntityEvents::CEventBase, vtable 0x01274228
// (rebuild/manifest/rtti-vtables-full.tsv: slot 1 GetType 0x0084AFD0, slots 2-4 CEventBase's). Ego_r.pdb layout (struct_layouts_egor.tsv): 0x10 bytes,
// TalkedToBy +0x08. Constructor: Ego_r.pdb / FableWin.pdb ??0CEventTalkedTo@NEntityEvents@@ (retail 0x0084AF90, out of line).
// No destructor is declared: retail's is implicit (the deleting destructor destroys the intelligent pointer member, then stores only the
// CEventBase vtable 0x0124F2C4). CEventBase: the canonical five-slot base of NEntityEvents_CEventCreatureCharging.h with its inline empty
// destructor (FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR, set here only while CEventBase is still undefined). Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "rebuild_abi.h"
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NEntityEvents {
class CEventTalkedTo : public CEventBase {
public:
    CEventTalkedTo(CThing& talked_to_by);                        // 0x0084AF90
    virtual EEventType GetType() const;                                  // slot 1, 0x0084AFD0
#ifdef FABLE_RETAIL_CEVENTTALKEDTO_GETTERS   // opt-in (account C, 2026-12-26, row 0x008D1B80): FableWin.pdb ?StatGetType@CEventTalkedTo@NEntityEvents@@SI?AW4EEventType@2@XZ and ?GetPTalkedToBy@CEventTalkedTo@NEntityEvents@@QBEPAVCThing@@XZ, inline in Fable.exe (0x008D1C46 type 2, 0x00A01B50 on +8)
    static EEventType __fastcall StatGetType() { return (EEventType)2; }
    CThing* GetPTalkedToBy() const { return TalkedToBy.Get(); }
#endif
private:
    CIntelligentPointer<CThing> TalkedToBy;                     // +0x08
};
}
FABLE_STATIC_ASSERT_AT(27, sizeof(NEntityEvents::CEventTalkedTo) == 0x10);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTTALKEDTO_H
