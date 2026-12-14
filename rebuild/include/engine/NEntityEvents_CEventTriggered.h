#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTTRIGGERED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTTRIGGERED_H
// NEntityEvents::CEventTriggered (new, agentNF12, 2026-11-11, row 0x0083DDC0 CThingPhysicalSwitch::TriggerMe): RTTI
// .?AVCEventTriggered@NEntityEvents@@ : NEntityEvents::CEventBase (ghidra_out/rtti_bases.tsv), vtable 0x01273014. Ego_r.pdb
// struct_layouts_egor.tsv: 16 bytes, TriggeredBy (CIntelligentPointer<CThing>) at +8 after CEventBase { vptr, WorldFrame } (retail
// `push 10h ; call operator new`, 0x0083DE0A). Constructor: Ego_r.pdb / FableWin.pdb ??0CEventTriggered@NEntityEvents@@QAE@AAVCThing@@@Z
// (retail 0x0083CF20, out of line). Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "rebuild_abi.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NEntityEvents {
class CEventTriggered : public CEventBase {
public:
    CEventTriggered(CThing& triggered_by);                   // 0x0083CF20
    virtual ~CEventTriggered();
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
#ifdef FABLE_RETAIL_EVENT_ORIGINATORS_PASS33
// Ego_r CEventItemUsed is 16 bytes. Both PDBs give the CThing&
// constructor. FableWin identifies GetPUsedBy and the virtual GetType.
class CEventItemUsed : public CEventBase {
public:
    CEventItemUsed(CThing&);
    virtual ~CEventItemUsed();
    virtual EEventType GetType() const;
    CThing* GetPUsedBy() const { return UsedBy.Get(); }
    CIntelligentPointer<CThing> UsedBy;
};
FABLE_STATIC_ASSERT(sizeof(CEventItemUsed) == 0x10);
#endif
} // namespace NEntityEvents
FABLE_STATIC_ASSERT_AT(25, sizeof(NEntityEvents::CEventTriggered) == 0x10);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTTRIGGERED_H
