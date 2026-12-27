// public: virtual unsigned long __thiscall CInterestingToVillagersDef::GetSizeofClass(void)
// Leaf: ?GetSizeofClass@CInterestingToVillagersDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4FE6.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_FIND_INTERESTING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CInterestingToVillagersDef.h"

#pragma optimize("s",on)
unsigned long CInterestingToVillagersDef::GetSizeofClass()
{
    return sizeof(CInterestingToVillagersDef);
}
