// Fable.exe (TLC, VC7.1) @ 0x00746CE0
// Leaf: ??_GCTCBed@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCBed_scalar_deleting_destructor@@YIPAXPAVCTCBed@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCBed : public CTCBase {
public:
    CTCBed(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCBed();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
private:
};

 CTCBed* Make_00746ce0(CThing & a0) { return new CTCBed(a0); }          // scaffolding: writes the table and with it this function
