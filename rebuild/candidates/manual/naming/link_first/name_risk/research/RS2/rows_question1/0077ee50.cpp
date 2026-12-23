// Fable.exe (TLC, VC7.1) @ 0x0077EE50
// Leaf: ??_GCTCHeroCentre@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCHeroCentre_scalar_deleting_destructor@@YIPAXPAVCTCHeroCentre@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCHeroCentre : public CTCBase {
public:
    CTCHeroCentre(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCHeroCentre();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
private:
};

 CTCHeroCentre* Make_0077ee50(CThing & a0) { return new CTCHeroCentre(a0); }          // scaffolding: writes the table and with it this function
