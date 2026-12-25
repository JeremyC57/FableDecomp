#ifndef FABLE_ENGINE_CTCACTIONUSEBUYHOUSE_H
#define FABLE_ENGINE_CTCACTIONUSEBUYHOUSE_H
// CTCActionUseBuyHouse: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#endif
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CTCActionUseBase.h"
#include "engine/CDefPointer.h"
class CBuyHouseDef; class CCharString; class CThing; enum EHouseQuestion;
class CTCActionUseBuyHouse : public CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCActionUseBuyHouse();
    virtual void OnCreate();
    virtual void OnActionUse(CThing &);
    virtual void GlobalUpdate(bool);

public:
    CTCActionUseBuyHouse(CThing &);
private:
    CDefPointer<const CBuyHouseDef> PDef;                    // +0x14
    bool                            WaitingForConfirmation;  // +0x18
    EHouseQuestion                  HouseQuestion;           // +0x1c
};
#endif
