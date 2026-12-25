// CFireballSpellLevelDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CFireballSpellLevelDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D538E.
// Name: slot 20 of the class table 0x0123CC3C; FableWin.pdb 0x01BB2896 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF_ALLOC
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF_RTTI_DECLS
#define FABLE_RETAIL_CFIREBALLSPELLLEVELDEF_TRANSFER_DECL
#include "fable_string.h"
#include "engine/CFireballSpellLevelDef.h"
#pragma optimize("s", on)

unsigned long CFireballSpellLevelDef::GetSizeofClass()
{
    return sizeof(CFireballSpellLevelDef);
}
