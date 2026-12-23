// Fable.exe (TLC, VC7.1) @ 0x00732C90
// Leaf: ??_GCTCClock@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCClock_scalar_deleting_destructor@@YIPAXPAVCTCClock@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CTCBase; enum ETCInterfaceType;
class CTCClock : public CTCBase {
public:
    CTCClock(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCClock();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void Copy(const CTCBase &);
private:
};

 CTCClock* Make_00732c90(CThing & a0) { return new CTCClock(a0); }          // scaffolding: writes the table and with it this function
