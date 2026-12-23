// Fable.exe (TLC, VC7.1) @ 0x004E141B
// Leaf: ??_GCTCKraken@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCKraken_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCKraken : public CTCBase {
public:
    CTCKraken(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCKraken();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void OnDie();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
private:
};

 CTCKraken* Make_004e141b(CThing & a0) { return new CTCKraken(a0); }          // scaffolding: writes the table and with it this function
