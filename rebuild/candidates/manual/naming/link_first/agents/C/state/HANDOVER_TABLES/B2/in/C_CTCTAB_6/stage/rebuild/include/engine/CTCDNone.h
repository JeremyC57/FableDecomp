#ifndef FABLE_ENGINE_CTCDNONE_H
#define FABLE_ENGINE_CTCDNONE_H
// CTCDNone: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#endif
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCDriverBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CTCDNone : public CTCDriverBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
 public:
    CTCDNone(CThing& argument);
};
#endif
