// Fable.exe (TLC, VC7.1) @ 0x0079A4B0
// Leaf: ??_GCTCShopKeeper@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCShopKeeper_scalar_deleting_destructor@@YIPAXPAVCTCShopKeeper@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCShopKeeper : public CTCBase {
public:
    CTCShopKeeper(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCShopKeeper();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnDie();
private:
};

 CTCShopKeeper* Make_0079a4b0(CThing & a0) { return new CTCShopKeeper(a0); }          // scaffolding: writes the table and with it this function
