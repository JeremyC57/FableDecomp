// Fable.exe (TLC, VC7.1) @ 0x007B9D10
// Leaf: ??_GCTCTavernTable@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCTavernTable_scalar_deleting_destructor@@YIPAXPAVCTCTavernTable@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCTavernTable : public CTCBase {
public:
    CTCTavernTable(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCTavernTable();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
private:
};

 CTCTavernTable* Make_007b9d10(CThing & a0) { return new CTCTavernTable(a0); }          // scaffolding: writes the table and with it this function
