// Fable.exe (TLC, VC7.1) @ 0x00457DE7
// Leaf: ??_GCSpecialAbilitiesSummonSpellDef@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CSpecialAbilitiesSummonSpellDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesSummonSpellDef@@HI@Z).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
class CDefClassBase; class CPersistContext;
#pragma optimize("s",on)
class CSpecialAbilitiesSummonSpellDef : public CParentDefClassBase {
public:
    virtual ~CSpecialAbilitiesSummonSpellDef();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Copy(const CDefClassBase *);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext &);
private:
};

 CSpecialAbilitiesSummonSpellDef* Make_00457de7() { return new CSpecialAbilitiesSummonSpellDef; }          // scaffolding: writes the table and with it this function
