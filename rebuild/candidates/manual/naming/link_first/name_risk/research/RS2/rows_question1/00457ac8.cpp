// Fable.exe (TLC, VC7.1) @ 0x00457AC8
// Leaf: ??_GCSpecialAbilitiesTurncoatSpellDef@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CSpecialAbilitiesTurncoatSpellDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesTurncoatSpellDef@@HI@Z).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
class CDefClassBase; class CPersistContext;
#pragma optimize("s",on)
class CSpecialAbilitiesTurncoatSpellDef : public CParentDefClassBase {
public:
    virtual ~CSpecialAbilitiesTurncoatSpellDef();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Copy(const CDefClassBase *);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext &);
private:
};

 CSpecialAbilitiesTurncoatSpellDef* Make_00457ac8() { return new CSpecialAbilitiesTurncoatSpellDef; }          // scaffolding: writes the table and with it this function
