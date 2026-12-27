// CInterestingToVillagersDef::CInterestingToVillagersDef() -- the definition of an object that villagers look at; Interest starts at 1
// Leaf: ??0CInterestingToVillagersDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4FCF, 23 bytes, compiled for size. Class table: 0x0123C6D4 (RTTI .?AVCInterestingToVillagersDef@@).
// Names: Ego_r.pdb and FableWin.pdb.
// Callee: CSubDefClassBase::CSubDefClassBase 0x0044C0C0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIND_INTERESTING
#include "fable_string.h"
#include "engine/CInterestingToVillagersDef.h"
#pragma optimize("s", on)

CInterestingToVillagersDef::CInterestingToVillagersDef()
    : Interest(1.0f)
{
}
