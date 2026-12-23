// Fable.exe (TLC, VC7.1) @ 0x004DC5E4
// Leaf: ??_GCTCInventoryItem@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCInventoryItem_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCInventoryItem : public CTCBase {
public:
    CTCInventoryItem(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCInventoryItem();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnDie();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
private:
};

 CTCInventoryItem* Make_004dc5e4(CThing & a0) { return new CTCInventoryItem(a0); }          // scaffolding: writes the table and with it this function
