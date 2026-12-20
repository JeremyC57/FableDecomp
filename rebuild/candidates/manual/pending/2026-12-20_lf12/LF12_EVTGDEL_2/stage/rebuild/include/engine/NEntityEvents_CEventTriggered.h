#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTTRIGGERED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTTRIGGERED_H
// NEntityEvents::CEventTriggered (new, agentNF12, 2026-11-11, row 0x0083DDC0 CThingPhysicalSwitch::TriggerMe): RTTI
// .?AVCEventTriggered@NEntityEvents@@ : NEntityEvents::CEventBase (ghidra_out/rtti_bases.tsv), vtable 0x01273014. Ego_r.pdb
// struct_layouts_egor.tsv: 16 bytes, TriggeredBy (CIntelligentPointer<CThing>) at +8 after CEventBase { vptr, WorldFrame } (retail
// `push 10h ; call operator new`, 0x0083DE0A). Constructor: Ego_r.pdb / FableWin.pdb ??0CEventTriggered@NEntityEvents@@QAE@AAVCThing@@@Z
// (retail 0x0083CF20, out of line). Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE
// LF12 opt-in (link-first, kit LF12_EVTGDEL_2, rows 0x0083CF70 / 0x006A07A0): NEntityEvents::CEventBase from the canonical event header (retail
// vtable 0x0124F2C4: five slots, the inline empty destructor; FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR, set here only while CEventBase is
// still undefined), as Kicked.h's FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE. Retail's ~CEventTriggered / ~CEventItemUsed are implicit (each
// deleting destructor destroys the intelligent pointer member, then stores only the CEventBase vtable), so no destructor is declared, and
// CEventItemUsed (FableWin.pdb ??0CEventItemUsed@NEntityEvents@@QAE@AAVCThing@@@Z, 0x006A0750; GetType 0x006A0790) is defined too.
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#else
#include "engine/NEntityEvents_CEventHitBase.h"
#endif
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NEntityEvents {
class CEventTriggered : public CEventBase {
public:
    CEventTriggered(CThing& triggered_by);                   // 0x0083CF20
#ifdef FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE
    virtual EEventType GetType() const;                      // slot 1, 0x0083CF60
#else
    virtual ~CEventTriggered();
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
// agentFAM05 (2026-11-11): the retail override of CEventBase slot 1 (TLC vtable 0x01273014; agentFAM03 proof, re-verified by agentFAM05), declaration
// only (needs FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3 for EEventType and the base declaration; no layout change).
    virtual EEventType GetType() const;                      // slot 1, 0x0083CF60
#endif // FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
#ifdef FABLE_RETAIL_EVENT_ORIGINATORS_PASS33
    virtual EEventType GetType() const;
    // FableWin GetPTriggeredBy, receiver const. Ego_r TriggeredBy at +8.
    CThing* GetPTriggeredBy() const { return TriggeredBy.Get(); }
#endif
    CIntelligentPointer<CThing> TriggeredBy;                 // +0x08
};
#if defined(FABLE_RETAIL_EVENT_ORIGINATORS_PASS33) || defined(FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE)
// Ego_r CEventItemUsed is 16 bytes. Both PDBs give the CThing&
// constructor. FableWin identifies GetPUsedBy and the virtual GetType.
class CEventItemUsed : public CEventBase {
public:
    CEventItemUsed(CThing&);
#ifndef FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE
    virtual ~CEventItemUsed();
#endif
    virtual EEventType GetType() const;
#ifndef FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE
    CThing* GetPUsedBy() const { return UsedBy.Get(); }
#endif
    CIntelligentPointer<CThing> UsedBy;
};
FABLE_STATIC_ASSERT_AT(40, sizeof(CEventItemUsed) == 0x10);   // pinned at its HEAD line (kit LF12_EVTGDEL_2)
#endif
} // namespace NEntityEvents
FABLE_STATIC_ASSERT_AT(25, sizeof(NEntityEvents::CEventTriggered) == 0x10);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTTRIGGERED_H
