// CFireballSpellLevelDef::GetSizeofClass() -- the size of the class, 0x2c
// Leaf: ?GetSizeofClass@CFireballSpellLevelDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D538E; slot 20 of the class table 0x0123CC3C. Name: FableWin.pdb (one PDB).
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF_DEF_VIRTUALS
#include "engine/CFireballSpellLevelDef.h"

unsigned long CFireballSpellLevelDef::GetSizeofClass()
{
    return sizeof(CFireballSpellLevelDef);
}
