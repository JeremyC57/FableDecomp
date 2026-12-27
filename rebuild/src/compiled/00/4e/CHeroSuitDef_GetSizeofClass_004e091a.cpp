// CHeroSuitDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CHeroSuitDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E091A.
// Name: slot 20 of the class table 0x0124216C; FableWin.pdb 0x01BA9EE4 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSUITDEF_COPY
#define FABLE_RETAIL_CHEROSUITDEF_ALLOC
#define FABLE_RETAIL_CHEROSUITDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CHeroSuitDef.h"
#pragma optimize("s", on)

unsigned long CHeroSuitDef::GetSizeofClass()
{
    return sizeof(CHeroSuitDef);
}
