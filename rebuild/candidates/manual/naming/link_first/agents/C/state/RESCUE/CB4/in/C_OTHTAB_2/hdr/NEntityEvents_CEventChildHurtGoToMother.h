#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTCHILDHURTGOTOMOTHER_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTCHILDHURTGOTOMOTHER_H
// NEntityEvents::CEventChildHurtGoToMother : NEntityEvents::CEventBase, class table 0x0128FA80 (five slots; those not declared here are the base's).
// Names: constructor, GetType and IsReadyToDie in one PDB; Ego_r.pdb layout (0x10 bytes): PChild +0x08.
// The destructor is implicit in the original: the deleting destructor destroys the member and then stores only the class table of CEventBase, 0x0124F2C4.
// CEventBase is the five-slot base of NEntityEvents_CEventCreatureCharging.h with its inline empty destructor. Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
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
class CEventChildHurtGoToMother : public CEventBase {
public:
#ifdef FABLE_RETAIL_CEVENTCHILDHURTGOTOMOTHER_CTOR_FORCEINLINE
    // Inline-budget opt-in (row 0x00915290 CAIStateGroup_KidHurtSelfRunToMother::SendMessageToMother): Fable.exe expands the constructor there and has its
    // copy 0x009156C0 beside the other inline functions of this class, behind the member functions of the state group; nothing calls the copy.
    FABLE_FORCEINLINE CEventChildHurtGoToMother(const CThing* child) : PChild(child) { }
#else
    CEventChildHurtGoToMother(const CThing* child);              // 0x009156C0
#endif
    virtual EEventType GetType() const;                       // slot 1, 0x00915700
    virtual bool IsReadyToDie() const;                        // slot 4, 0x00915710
private:
    CIntelligentPointer<const CThing> PChild;                   // +0x08
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventChildHurtGoToMother) == 0x10);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTCHILDHURTGOTOMOTHER_H
