// Fable.exe (TLC, VC7.1) @ 0x007DFC80
// Leaf: ??_GCTCFish@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCFish_scalar_deleting_destructor@@YIPAXPAVCTCFish@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCFish : public CTCBase {
public:
    CTCFish(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCFish();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
};

 CTCFish* Make_007dfc80(CThing & a0) { return new CTCFish(a0); }          // scaffolding: writes the table and with it this function
