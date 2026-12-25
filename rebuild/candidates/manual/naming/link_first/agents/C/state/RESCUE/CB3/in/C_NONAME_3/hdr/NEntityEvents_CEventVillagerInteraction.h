#ifndef FABLE_ENGINE_EVENTVILLAGERINTERACTION_H
#define FABLE_ENGINE_EVENTVILLAGERINTERACTION_H
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CVillagerInteractionsDef.h"

// PDB event size 36 bytes. Retail vtable 012995A8.
namespace NEntityEvents {
class CEventVillagerInteraction : public CEventBase {
public:
    CEventVillagerInteraction(CThingAICreature* other, const CDefPointer<const CVillagerInteractionsDef>& def, long frame)
        : ImComingToYou(false), POther(other), PInteractionDef(def), ImReady(false), ReadyOnFrame(0x7fffffff), StillWaitingFrame(frame) { }
#ifndef FABLE_RETAIL_CEVENTVILLAGERINTERACTION_IMPLICIT_DTOR // retail opt-in: compiler-generated, 0x009825C0 stores no class table of its own
    virtual ~CEventVillagerInteraction();
#endif
    virtual EEventType GetType() const;
    static EEventType FABLE_FASTCALL StatGetType() { return EVENT_VILLAGER_INTERACTION; }
    virtual long GetLifeTime() const;
    CThingAICreature* GetPOther() const { return POther.Get(); }
    CDefPointer<const CVillagerInteractionsDef> GetPInteractionDef() const { return PInteractionDef; }
    bool IsReady(long frame) const { return ImReady && frame == ReadyOnFrame; }
    void SetImReady(long frame) { ImReady = true; ReadyOnFrame = frame; }
    void StillWaiting(long frame) { StillWaitingFrame = frame; }
    bool ImComingToYou;                                     // +0x08
    CIntelligentPointer<CThingAICreature> POther;           // +0x09
    CDefPointer<const CVillagerInteractionsDef> PInteractionDef;   // +0x14
    bool ImReady;                                           // +0x18
    long ReadyOnFrame;                                      // +0x1C
    long StillWaitingFrame;                                 // +0x20
};
}
#endif
