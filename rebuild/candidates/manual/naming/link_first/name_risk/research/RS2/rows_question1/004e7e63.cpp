// Fable.exe (TLC, VC7.1) @ 0x004E7E63
// Leaf: ??_GCTCHitLocations@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCHitLocations_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCHitLocations : public CTCBase {
public:
    CTCHitLocations(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCHitLocations();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
private:
};

 CTCHitLocations* Make_004e7e63(CThing & a0) { return new CTCHitLocations(a0); }          // scaffolding: writes the table and with it this function
