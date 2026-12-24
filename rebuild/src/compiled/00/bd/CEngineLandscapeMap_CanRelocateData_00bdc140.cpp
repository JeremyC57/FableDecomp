// CEngineLandscapeMap::CanRelocateData(long) const -- not while memory freeing is locked (+0x5C)
// Leaf: ?CanRelocateData@CEngineLandscapeMap@@EBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDC140.
// Identity: slot 2 of CEngineLandscapeMap's vftable 0x012A7D6C and of no other table; the spelling (private) is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"
bool CEngineLandscapeMap::CanRelocateData(long) const
{
    return !MemoryFreeingLocked;
}
