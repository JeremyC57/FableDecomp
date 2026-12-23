// Fable.exe (TLC, VC7.1) @ 0x0078AFA0
// Leaf: ??_GCTCHeroRangedAttacks@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCHeroRangedAttacks_scalar_deleting_destructor@@YIPAXPAVCTCHeroRangedAttacks@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCHeroRangedAttacks : public CTCBase {
public:
    CTCHeroRangedAttacks(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCHeroRangedAttacks();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
private:
};

 CTCHeroRangedAttacks* Make_0078afa0(CThing & a0) { return new CTCHeroRangedAttacks(a0); }          // scaffolding: writes the table and with it this function
