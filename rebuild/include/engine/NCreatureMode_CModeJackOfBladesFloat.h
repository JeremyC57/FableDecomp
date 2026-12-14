#if defined(FABLE_RETAIL_MODE_JACK_OF_BLADES_FLOAT_PASS33) && !defined(FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESFLOAT_H)
#define FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESFLOAT_H
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"

namespace NCreatureMode {
// Ego_r fields, retail RTTI and vtable 0x01267D10.
class CModeJackOfBladesFloat : public CModeStandBase {
public:
    CModeJackOfBladesFloat(CThing& thing);
    virtual unsigned long GetType() const;
    virtual const CAnimFilterBase& GetAnimFilter() const;
    virtual void OnActivate();
    virtual void OnDeactivate();
private:
    CAnimFilterOfGroup Filter;
    CIntelligentPointer<CThing> PEmitter;
    CIntelligentPointer<CThing> PEmitter2;
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CModeJackOfBladesFloat) == 0x84);
}
#endif
