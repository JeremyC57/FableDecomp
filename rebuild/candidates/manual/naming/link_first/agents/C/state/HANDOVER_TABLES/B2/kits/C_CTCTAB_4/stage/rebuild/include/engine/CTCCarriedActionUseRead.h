#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEREAD_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEREAD_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEREAD
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
// CTCCarriedActionUseRead : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseRead@@UAEXAAVCThing@@@Z, retail 0x007E1EB0; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"
class CCarriedReadableDef;
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEREAD
class CCharString; class CPersistContext; class CThing;
#endif
class CTCCarriedActionUseRead : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEREAD
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseRead(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnActionUse(CThing &);
protected:
    virtual void OnSerialise(CPersistContext &, bool);
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEREAD
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007E1EB0
#endif
    CDefPointer<const CCarriedReadableDef> PDef;                         // +0x14
    bool AlreadyRead;                                                    // +0x18
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CTCCarriedActionUseRead) == 28);
#endif
