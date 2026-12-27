#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTKNOCKEDOUT_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTKNOCKEDOUT_H
// NEntityEvents::CEventKnockedOut (new, account C, 2026-12-26, row 0x008D21B0): RTTI-less in Fable.exe (no class table is stored there). Ego_r.pdb and
// FableWin.pdb: base CEventBase, 0x10 bytes, KnockedOutBy +0x08 (private), as in Fable.exe (0x008D21B0 and 0x00811470 read the pointer at +8). Written
// functions StatGetType, GetType, the constructor, GetPKnockedOutBy and OnAdd; the copy constructor, the destructor and operator= are compiler-generated in
// both PDBs, so none is declared. CEventBase: the shared five-slot base of NEntityEvents_CEventCreatureCharging.h, as engine/NEntityEvents_CEventTalkedTo.h
// takes it. Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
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
class CEventKnockedOut : public CEventBase {
public:
    static EEventType __fastcall StatGetType() { return (EEventType)8; }
    virtual EEventType GetType() const;                                  // slot 1
#ifdef FABLE_RETAIL_CEVENTKNOCKEDOUT_GETTERS   // needs CThing complete (the cast in CIntelligentPointer<CThing>::Get)
    CThing* GetPKnockedOutBy() const { return KnockedOutBy.Get(); }
#endif
    virtual void OnAdd(const CTCEntityEvents& events);                   // slot 2, 0x00811470
private:
    CIntelligentPointer<CThing> KnockedOutBy;                            // +0x08
};
}
FABLE_STATIC_ASSERT_AT(32, sizeof(NEntityEvents::CEventKnockedOut) == 0x10);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTKNOCKEDOUT_H
