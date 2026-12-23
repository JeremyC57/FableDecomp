// Fable.exe (TLC, VC7.1) @ 0x004DC8FA
// Leaf: ??_GCTCInterestingToVillagers@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCInterestingToVillagers_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCInterestingToVillagers : public CTCBase {
public:
    CTCInterestingToVillagers(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCInterestingToVillagers();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
    virtual void OnInitialActivate();

};

 CTCInterestingToVillagers* Make_004dc8fa(CThing & a0) { return new CTCInterestingToVillagers(a0); }          // scaffolding: writes the table and with it this function
