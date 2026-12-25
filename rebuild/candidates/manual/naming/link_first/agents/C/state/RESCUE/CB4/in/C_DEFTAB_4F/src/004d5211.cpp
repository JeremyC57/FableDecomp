// CTavernDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CTavernDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D5211.
// Name: slot 20 of the class table 0x0123CA8C; FableWin.pdb 0x01BB1ECD (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BED_USE_PASS28
#define FABLE_RETAIL_CTAVERNDEF_ALLOC
#include "fable_string.h"
#include "engine/CTavernDef.h"
#pragma optimize("s", on)

unsigned long CTavernDef::GetSizeofClass()
{
    return sizeof(CTavernDef);
}
