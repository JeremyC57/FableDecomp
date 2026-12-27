// CInterestingToVillagersDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CInterestingToVillagersDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D89B4, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004D4FCF.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x0123C6D4 (RTTI .?AVCInterestingToVillagersDef@@).
// The deleting destructor 0x004D89CA (with the destructor expanded) is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIND_INTERESTING
#define FABLE_RETAIL_CINTERESTINGTOVILLAGERSDEF_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CInterestingToVillagersDef.h"

CDefClassBase* FABLE_FASTCALL CInterestingToVillagersDef::Alloc()
{
    return new CInterestingToVillagersDef;
}
