// Fable.exe (TLC, VC7.1) @ 0x00457C84
// Leaf: ??_GCSpecialAbilitiesLightningSpellDef@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CSpecialAbilitiesLightningSpellDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesLightningSpellDef@@HI@Z).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
class CDefClassBase; class CPersistContext;
#pragma optimize("s",on)
class CSpecialAbilitiesLightningSpellDef : public CParentDefClassBase {
public:
    virtual ~CSpecialAbilitiesLightningSpellDef();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Copy(const CDefClassBase *);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext &);
private:
};

 CSpecialAbilitiesLightningSpellDef* Make_00457c84() { return new CSpecialAbilitiesLightningSpellDef; }          // scaffolding: writes the table and with it this function
