// CTCGatherPointBuilding::Init() -- the thing itself is the building
// Leaf: ?Init@CTCGatherPointBuilding@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FFD50, 7 bytes, thiscall; slot 29 of the class table 0x01242264.
// Name: Ego_r.pdb and FableWin.pdb. The row was called vfunc_29.
#include "engine/CTCGatherPointBase.h"
class CThingBuilding;

class CTCGatherPointBuilding : public CTCGatherPointBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void Init();
    virtual bool IsPointInside(const C3DVector &) const;
private:
    CThing* PBuilding;                                  // +0x1c
};

void CTCGatherPointBuilding::Init()
{
    PBuilding = ParentThing;
}
