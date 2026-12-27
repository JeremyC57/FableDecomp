// CAIStateGroup_Clean::CAIStateGroup_Clean() -- the CAIStateGroupBase constructor, FrameToClean (+0x18) cleared, this class's table (0x01289A4C)
// Leaf: ??0CAIStateGroup_Clean@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FDB27, length 22 bytes. The constructor is written in Ego_r.pdb and FableWin.pdb.
// Shape: `and dword ptr [esi+18h],0` before the class table is stored (initialiser list), `mov eax,esi`.
// Class (account C, 2026-12-27): on engine/CAIStateGroup_Clean.h, so the class table has all 15 slots of Fable.exe (14 is __purecall).
#pragma optimize("s",on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR
#include "engine/CAIStateGroup_Clean.h"

CAIStateGroup_Clean::CAIStateGroup_Clean()
    : FrameToClean(0)
{
}
