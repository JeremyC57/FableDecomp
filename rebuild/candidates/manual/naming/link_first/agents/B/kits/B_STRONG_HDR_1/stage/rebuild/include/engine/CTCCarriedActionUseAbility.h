#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEABILITY_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEABILITY_H
// CTCCarriedActionUseAbility : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseAbility@@UAEXAAVCThing@@@Z, retail 0x007F4D50; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

class CTCCarriedActionUseAbility : public CTCCarriedActionUseBase {
public:
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007F4D50

};
FABLE_STATIC_ASSERT(sizeof(CTCCarriedActionUseAbility) == 20);
#endif
