// CCreatureDef::GetSizeofClass() -- the size of the definition class: 0xE8
// Leaf: ?GetSizeofClass@CCreatureDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006768C0, 6 bytes: `mov eax,0E8h ; ret`; slot 20 of the class table 0x0125B43C (RTTI: CCreatureDef).
// Name: ?GetSizeofClass@CCreatureDef@@UAEKXZ in Ego_r.pdb and FableWin.pdb (both creature_def.obj); the class records of both PDBs declare the override.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCreatureDef.h"

unsigned long CCreatureDef::GetSizeofClass()
{
    return sizeof(CCreatureDef);
}
