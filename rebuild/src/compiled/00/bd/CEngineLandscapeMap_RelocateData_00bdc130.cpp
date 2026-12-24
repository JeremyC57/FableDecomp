// CEngineLandscapeMap::RelocateData(long, void*, void*, long) -- empty: nothing in the map points into its own block
// Leaf: ?RelocateData@CEngineLandscapeMap@@EAEXJPAX0J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDC130.
// Identity: slot 1 of CEngineLandscapeMap's vftable 0x012A7D6C and of no other table; the spelling (private) is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"
void CEngineLandscapeMap::RelocateData(long, void*, void*, long)
{
}
