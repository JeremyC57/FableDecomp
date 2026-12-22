#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEREAD_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEREAD_H
// CTCCarriedActionUseRead : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseRead@@UAEXAAVCThing@@@Z, retail 0x007E1EB0; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"
class CCarriedReadableDef;
class CTCCarriedActionUseRead : public CTCCarriedActionUseBase {
public:
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007E1EB0
    CDefPointer<const CCarriedReadableDef> PDef;                         // +0x14
    bool AlreadyRead;                                                    // +0x18
};
FABLE_STATIC_ASSERT(sizeof(CTCCarriedActionUseRead) == 28);
#endif
