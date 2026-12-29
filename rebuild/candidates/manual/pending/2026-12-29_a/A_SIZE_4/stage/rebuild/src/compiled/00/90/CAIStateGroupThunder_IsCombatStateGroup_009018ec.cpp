// Leaf: ?IsCombatStateGroup@CAIStateGroup_Thunder@@UBE_NXZ
// CAIStateGroup_Thunder::IsCombatStateGroup() const -- returns false.
// Names: RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) + FableWin name set; the landed stand-in
//   ?CAIStateGroup_Thunder_IsCombatStateGroup@@YI_NXZ becomes the virtual member of the polymorphic class in
//   engine/CAIStateGroup_Thunder.h (model FABLE_RETAIL_CAISTATEGROUP_THUNDER_VIRTUAL_MODEL (generated here); defines
//   FABLE_RETAIL_CAISTATEGROUP_THUNDER_VIRTUAL_MODEL, FABLE_RETAIL_CAISTATEGROUPBASE, FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS). NF429 G1
//   (CONST shape).
// Size mode: 0x009018EC is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUP_THUNDER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_Thunder.h"
bool CAIStateGroup_Thunder::IsCombatStateGroup() const
{
    return false;
}
