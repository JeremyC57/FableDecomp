// Fable.exe (TLC, VC7.1) @ 0x005DAE20
// Leaf: ??_GCTCWeapon@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCWeapon_scalar_deleting_destructor@@YIPAXPAVCTCWeapon@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CTCWeapon : public CTCBase {
public:
    CTCWeapon(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCWeapon();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
private:
    virtual void OnCreate();

};

 CTCWeapon* Make_005dae20(CThing & a0) { return new CTCWeapon(a0); }          // scaffolding: writes the table and with it this function
