// Fable.exe (TLC, VC7.1) @ 0x004E2BAB
// Leaf: ??_GCTCPreCalculatedNavigationRoute@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCPreCalculatedNavigationRoute_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCPreCalculatedNavigationRoute : public CTCBase {
public:
    CTCPreCalculatedNavigationRoute(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCPreCalculatedNavigationRoute();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
protected:
    virtual void OnSerialise(CPersistContext &, bool);
private:
};

 CTCPreCalculatedNavigationRoute* Make_004e2bab(CThing & a0) { return new CTCPreCalculatedNavigationRoute(a0); }          // scaffolding: writes the table and with it this function
