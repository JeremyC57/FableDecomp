// CClockDef::operator=(const CClockDef&) -- the base part, the map Sound (the assignment of its tree, 0x00432B38), then HandType
// Leaf: ??4CClockDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E4450, 39 bytes.
// Name: Ego_r.pdb 0x005062C6, FableWin.pdb 0x01B9ED57.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLOCKDEF_ASSIGN_DECL
#include "engine/CClockDef.h"
#pragma optimize("s", on)

CClockDef& CClockDef::operator=(const CClockDef& other)
{
    CDefClassBase::operator=(other);
    Sound = other.Sound;
    HandType = other.HandType;
    return *this;
}
