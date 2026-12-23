// Fable.exe (TLC, VC7.1) @ 0x004E290E
// Leaf: ??_GCTCGatherPointBuilding@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCGatherPointBuilding_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCGATHERPOINTBASE
#include "engine/CTCGatherPointBase.h"
class C3DVector; class CCharString;
#pragma optimize("s", on)
class CTCGatherPointBuilding : public CTCGatherPointBase {
public:
    CTCGatherPointBuilding(CThing & a0) : CTCGatherPointBase(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void Init();
    virtual bool IsPointInside(const C3DVector &) const;
private:
};

 CTCGatherPointBuilding* Make_004e290e(CThing & a0) { return new CTCGatherPointBuilding(a0); }          // scaffolding: writes the table and with it this function
