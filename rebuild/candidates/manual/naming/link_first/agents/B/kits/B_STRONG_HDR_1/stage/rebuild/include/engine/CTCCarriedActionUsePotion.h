#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEPOTION_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEPOTION_H
// CTCCarriedActionUsePotion : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUsePotion@@UAEXAAVCThing@@@Z, retail 0x007EDD60; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

class CTCCarriedActionUsePotion : public CTCCarriedActionUseBase {
public:
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007EDD60

};
FABLE_STATIC_ASSERT(sizeof(CTCCarriedActionUsePotion) == 20);
#endif
