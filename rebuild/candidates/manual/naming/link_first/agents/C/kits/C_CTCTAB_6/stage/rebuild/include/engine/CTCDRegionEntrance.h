#ifndef FABLE_ENGINE_CTCDREGIONENTRANCE_H
#define FABLE_ENGINE_CTCDREGIONENTRANCE_H
// CTCDRegionEntrance: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#endif
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCDriverBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CTCDRegionEntrance : public CTCDriverBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void CreateAdditionalTCs();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
public:
    CTCDRegionEntrance(CThing& thing);
    bool Active;                    // +0x0c
};
#endif
