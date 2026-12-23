// Leaf: ?DrawPreparePrimitivesForRendering@CTCDNone@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Empty member hook. __fastcall this=ecx.
#define FABLE_RETAIL_CTCDRIVERBASE_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CTCDNone : public CTCDriverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
 public:  };
void CTCDNone::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & prepareInfo)
{}
