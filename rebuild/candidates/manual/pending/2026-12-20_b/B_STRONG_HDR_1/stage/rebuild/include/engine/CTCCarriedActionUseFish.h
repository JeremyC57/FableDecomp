#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEFISH_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEFISH_H
// CTCCarriedActionUseFish : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseFish@@UAEXAAVCThing@@@Z, retail 0x007EDBE0; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

class CTCCarriedActionUseFish : public CTCCarriedActionUseBase {
public:
protected:
    bool IsWallMountTargeted(const CThing& user) const;                  // ?IsWallMountTargeted@CTCCarriedActionUseFish@@IBE_NABVCThing@@@Z
public:
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007EDBE0

};
FABLE_STATIC_ASSERT(sizeof(CTCCarriedActionUseFish) == 20);
#endif
