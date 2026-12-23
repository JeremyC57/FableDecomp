// Fable.exe (TLC, VC7.1) @ 0x007DE420
// Leaf: ??_GCTCCreatureFlyInCircles@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCCreatureFlyInCircles_scalar_deleting_destructor@@YIPAXPAUCTCCreatureFlyInCircles@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCCreatureFlyInCircles : public CTCBase {
public:
    CTCCreatureFlyInCircles(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCCreatureFlyInCircles();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
private:
};

 CTCCreatureFlyInCircles* Make_007de420(CThing & a0) { return new CTCCreatureFlyInCircles(a0); }          // scaffolding: writes the table and with it this function
