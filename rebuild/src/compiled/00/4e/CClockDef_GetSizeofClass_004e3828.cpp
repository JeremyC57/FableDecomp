// CClockDef::GetSizeofClass() -- the size of the definition class, 0x38 (slot 20 of the class table 0x01242C34)
// Leaf: ?GetSizeofClass@CClockDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3828, 6 bytes.
// Name: Ego_r.pdb 0x004F2B9C, FableWin.pdb 0x01B9ED09.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CClockDef.h"
#pragma optimize("s", on)

unsigned long CClockDef::GetSizeofClass()
{
    return sizeof(CClockDef);
}
