// CSummonableCreatureDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CSummonableCreatureDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4C54.
// Name: slot 20 of the class table 0x0123C3A4; FableWin.pdb 0x01BAEB37 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSummonableCreatureDef.h"
#pragma optimize("s", on)

unsigned long CSummonableCreatureDef::GetSizeofClass()
{
    return sizeof(CSummonableCreatureDef);
}
