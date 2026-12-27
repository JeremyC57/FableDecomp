// CInterestingToVillagersDef::CInterestingToVillagersDef() -- the definition of an object that villagers look at; Interest starts at 1
// Leaf: ??0CInterestingToVillagersDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4FCF, 23 bytes, compiled for size. Class table: 0x0123C6D4 (RTTI .?AVCInterestingToVillagersDef@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// The deleting destructor 0x004D89CA (with the destructor expanded) is the compiler's own; its row is this source.
// Callee: CSubDefClassBase::CSubDefClassBase 0x0044C0C0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIND_INTERESTING
#define FABLE_RETAIL_CINTERESTINGTOVILLAGERSDEF_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CInterestingToVillagersDef.h"

CInterestingToVillagersDef::CInterestingToVillagersDef()
    : Interest(1.0f)
{
}
