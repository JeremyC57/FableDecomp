#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSESHOW_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSESHOW_H
// CTCCarriedActionUseShow : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseShow@@UAEXAAVCThing@@@Z, retail 0x007ED870; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

class CTCCarriedActionUseShow : public CTCCarriedActionUseBase {
public:
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007ED870

};
FABLE_STATIC_ASSERT(sizeof(CTCCarriedActionUseShow) == 20);
#endif
