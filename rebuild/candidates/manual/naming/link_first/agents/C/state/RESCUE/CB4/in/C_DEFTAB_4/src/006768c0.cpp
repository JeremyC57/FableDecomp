// CCreatureDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CCreatureDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006768C0.
// Name: slot 20 of the class table 0x0125B43C; FableWin.pdb 0x01FBD020 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#pragma optimize("s", on)

unsigned long CCreatureDef::GetSizeofClass()
{
    return sizeof(CCreatureDef);
}
