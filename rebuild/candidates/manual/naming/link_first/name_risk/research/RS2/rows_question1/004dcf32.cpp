// Fable.exe (TLC, VC7.1) @ 0x004DCF32
// Leaf: ??_GCTCHasName@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCHasName_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCHasName : public CTCBase {
public:
    CTCHasName(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCHasName();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
private:
};

 CTCHasName* Make_004dcf32(CThing & a0) { return new CTCHasName(a0); }          // scaffolding: writes the table and with it this function
