// CLightDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CLightDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D33D8.
// Name: slot 20 of the class table 0x0123A814; FableWin.pdb 0x01B9E4F9 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CLIGHTDEF_ALLOC
#define FABLE_RETAIL_CLIGHTDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CLightDef.h"
#pragma optimize("s", on)

unsigned long CLightDef::GetSizeofClass()
{
    return sizeof(CLightDef);
}
