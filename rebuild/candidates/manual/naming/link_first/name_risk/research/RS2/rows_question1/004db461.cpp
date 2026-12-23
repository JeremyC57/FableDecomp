// Fable.exe (TLC, VC7.1) @ 0x004DB461
// Leaf: ??_GCTCPlot@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCPlot_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#include "engine/CTCDiceGame.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCPlot : public CTCDiceGame {
public:
    CTCPlot(CThing & a0) : CTCDiceGame(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
};

 CTCPlot* Make_004db461(CThing & a0) { return new CTCPlot(a0); }          // scaffolding: writes the table and with it this function
