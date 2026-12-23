// Fable.exe (TLC, VC7.1) @ 0x007E48C0
// Leaf: ??_GCTCWillResponse@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCWillResponse_scalar_deleting_destructor@@YIPAXPAVCTCWillResponse@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCWillResponse : public CTCBase {
public:
    CTCWillResponse(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCWillResponse();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
};

 CTCWillResponse* Make_007e48c0(CThing & a0) { return new CTCWillResponse(a0); }          // scaffolding: writes the table and with it this function
