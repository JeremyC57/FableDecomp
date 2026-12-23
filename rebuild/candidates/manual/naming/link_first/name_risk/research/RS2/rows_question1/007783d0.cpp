// Fable.exe (TLC, VC7.1) @ 0x007783D0
// Leaf: ??_GCTCShop@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCShop_scalar_deleting_destructor@@YIPAXPAVCTCShop@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CTCShop : public CTCBase {
public:
    CTCShop(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCShop();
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
private:
};

 CTCShop* Make_007783d0(CThing & a0) { return new CTCShop(a0); }          // scaffolding: writes the table and with it this function
