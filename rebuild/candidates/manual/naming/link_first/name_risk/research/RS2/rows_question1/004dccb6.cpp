// Fable.exe (TLC, VC7.1) @ 0x004DCCB6
// Leaf: ??_GCTCResurrectionItem@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCResurrectionItem_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCResurrectionItem : public CTCBase {
public:
    CTCResurrectionItem(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCResurrectionItem();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
private:
};

 CTCResurrectionItem* Make_004dccb6(CThing & a0) { return new CTCResurrectionItem(a0); }          // scaffolding: writes the table and with it this function
