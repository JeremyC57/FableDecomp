// Leaf: ?IsTimingCritical@CAIStateGroup_MazeDefensiveMeleeCombat@@UBE_NXZ
// CAIStateGroup_MazeDefensiveMeleeCombat::IsTimingCritical() const -- returns true.
// Names: RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) + FableWin name set; the landed stand-in
//   ?CAIStateGroup_MazeDefensiveMeleeCombat_IsTimingCritical@@YI_NXZ becomes the virtual member of the polymorphic class in
//   engine/CAIStateGroup_MazeDefensiveMeleeCombat.h (model FABLE_RETAIL_CAISTATEGROUP_MAZEDEFENSIVEMELEECOMBAT_VIRTUAL_MODEL (generated
//   here); defines FABLE_RETAIL_CAISTATEGROUP_MAZEDEFENSIVEMELEECOMBAT_VIRTUAL_MODEL, FABLE_RETAIL_CAISTATEGROUPBASE,
//   FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS, FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL). NF429 G1 (CONST shape).
// Size mode: 0x009007A8 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUP_MAZEDEFENSIVEMELEECOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_MazeDefensiveMeleeCombat.h"
bool CAIStateGroup_MazeDefensiveMeleeCombat::IsTimingCritical() const
{
    return true;
}
