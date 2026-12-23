// Fable.exe (TLC, VC7.1) @ 0x004DB417
// Leaf: ??_GCTCDiceGame@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCDiceGame_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCDiceGame : public CTCBase {
public:
    CTCDiceGame(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCDiceGame();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
};

 CTCDiceGame* Make_004db417(CThing & a0) { return new CTCDiceGame(a0); }          // scaffolding: writes the table and with it this function
