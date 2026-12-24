// CEngineLandscapePatch::CanRelocateData(long) const -- not while memory freeing is locked in its map (+0x5C)
// Leaf: ?CanRelocateData@CEngineLandscapePatch@@EBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF3840.
// Identity: slot 2 of CEngineLandscapePatch's vftable 0x012A8200 and of no other table; the spelling (private) is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"
bool CEngineLandscapePatch::CanRelocateData(long) const
{
    return !Map->MemoryFreeingLocked;
}
