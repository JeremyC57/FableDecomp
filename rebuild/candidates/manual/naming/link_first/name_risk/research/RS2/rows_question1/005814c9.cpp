// Fable.exe (TLC, VC7.1) @ 0x005814C9
// Leaf: ??_GCTCHeroStats@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCHeroStats_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; class CTCBase; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCHeroStats : public CTCBase {
public:
    CTCHeroStats(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCHeroStats();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void Copy(const CTCBase &);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual bool IsComponentSerialisable() const;
protected:
    virtual void OnSerialise(CPersistContext &, bool);
private:
};

 CTCHeroStats* Make_005814c9(CThing & a0) { return new CTCHeroStats(a0); }          // scaffolding: writes the table and with it this function
