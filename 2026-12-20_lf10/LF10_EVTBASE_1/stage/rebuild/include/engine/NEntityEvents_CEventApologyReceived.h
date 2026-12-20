#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTAPOLOGYRECEIVED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTAPOLOGYRECEIVED_H
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
namespace NEntityEvents {
class CEventApologyReceived : public CEventBase {
public:
    CEventApologyReceived(bool accepted) : Accepted(accepted) {}
#ifdef FABLE_RETAIL_CEVENTAPOLOGYRECEIVED_GETTYPE_DECL
    // LF10 opt-in (link-first, kit LF10_EVTBASE_1, row 0x007B3E50): GetType is out of line in retail, the strong home 0x007B2910
    // (?GetType@CEventApologyReceived@NEntityEvents@@UBE?AW4EEventType@2@XZ, landed). An includer that emits the vtable but no GetType of
    // its own (the deleting destructor row) declares it, so its object adds no pick-any copy of a strong spelling. Declaration only.
    virtual EEventType GetType() const;                                  // 0x007B2910
#else
    virtual EEventType GetType() const { return StatGetType(); }
#endif
    static EEventType FABLE_FASTCALL StatGetType() { return EVENT_APOLOGY_RECEIVED; }
private:
    bool Accepted;
};
}
#endif
