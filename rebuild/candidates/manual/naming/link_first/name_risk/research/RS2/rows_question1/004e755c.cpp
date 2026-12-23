// Fable.exe (TLC, VC7.1) @ 0x004E755C
// Leaf: ??_GCTCBoastingPodium@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCBoastingPodium_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCBoastingPodium : public CTCBase {
public:
    CTCBoastingPodium(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCBoastingPodium();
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

 CTCBoastingPodium* Make_004e755c(CThing & a0) { return new CTCBoastingPodium(a0); }          // scaffolding: writes the table and with it this function
