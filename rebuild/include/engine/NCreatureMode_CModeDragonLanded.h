#if defined(FABLE_RETAIL_MODE_DRAGON_LANDED_PASS33) && !defined(FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONLANDED_H)
#define FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONLANDED_H
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"

namespace NCreatureMode {
// Ego_r fields, retail RTTI and vtable 0x012683A8.
class CModeDragonLanded : public CModeStandBase {
public:
    CModeDragonLanded(CThing& thing);
    virtual unsigned long GetType() const;
    virtual void FrameUpdate();
    virtual const CAnimFilterBase& GetAnimFilter() const;
    virtual void OnActivate();
    virtual void OnDeactivate();
private:
    CAnimFilterOfGroup Filter;
    CIntelligentPointer<CThing> PTarget;
    bool UseHeadTurning;
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CModeDragonLanded) == 0x80);
}
#endif
