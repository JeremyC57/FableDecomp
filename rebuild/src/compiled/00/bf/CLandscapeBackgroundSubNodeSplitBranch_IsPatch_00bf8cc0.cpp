// CLandscapeBackgroundSubNodeSplitBranch::IsPatch() -- a split branch is not a patch
// Leaf: ?IsPatch@CLandscapeBackgroundSubNodeSplitBranch@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF8CC0.
// Identity: slot 4 of the vftable 0x012A8258 (CLandscapeBackgroundSubNodeSplitBranch) and of no other table; the spelling is in one PDB name set, FableWin.pdb.
#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODESPLITBRANCH
#include "engine/CLandscapeBackgroundSubNodeSplitBranch.h"
bool CLandscapeBackgroundSubNodeSplitBranch::IsPatch()
{
    return false;
}
