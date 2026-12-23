// Leaf: ?OnCreate@CTCShop@@UAEXXZ
// Clear the member at this+0x24. __fastcall this=ecx.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma pack(push,1)
class CTCShop : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
 public:
    char pad_0[0x18];
    char field;
    
};
#pragma pack(pop)
void CTCShop::OnCreate()
{ this->field = 0; }
