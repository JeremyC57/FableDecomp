#if defined(FABLE_RETAIL_CTCDHEROSUIT_PASS33) && !defined(FABLE_ENGINE_CTCDHEROSUIT_PASS33_H)
#define FABLE_ENGINE_CTCDHEROSUIT_PASS33_H
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
// Static API only. No instance layout is assumed here.
class CTCDHeroSuit {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType();
};
#endif
#if defined(FABLE_RETAIL_VT_CTCDHEROSUIT) && !defined(FABLE_ENGINE_CTCDHEROSUIT_PASS33_H)
#define FABLE_ENGINE_CTCDHEROSUIT_PASS33_H
// Opt-in of the row that stores the class table 0x01242004: members by Ego_r.pdb, every virtual function as FableWin.pdb lists it for the
// class, and the constructor. Needs FABLE_RETAIL_VT_CTCDRIVERBASE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_compiler.h"
#include "engine/CTCDriverBase.h"
#include "engine/CDefPointer.h"
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_containers.h"
class CHeroSuitDef;
class CTCDHeroSuit : public CTCDriverBase {
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void OnCreate();
    CTCDHeroSuit(CThing& parent);                            // 0x004E079C
private:
    CDefPointer<const CHeroSuitDef> PDef;                    // +0x0c
    std::vector<std::pair<EClothingSuitPart, bool> > SuitParts;   // +0x10
};
#endif
