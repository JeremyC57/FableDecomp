// Leaf: ?GetSizeofClass@CFireballSpellLevelDef@@UAEKXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSubDefClassBase.h"
class CDefClassBase; class CPersistContext;
#pragma optimize("s",on)
class CFireballSpellLevelDef : public CSubDefClassBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Copy(const CDefClassBase *);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext &);
private:
};
unsigned long CFireballSpellLevelDef::GetSizeofClass()
{
    return 44;
}
