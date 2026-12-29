// Leaf: ?IsTimingCritical@CAIStateGroup_TrollBase@@UBE_NXZ
// Size mode: 0x00900381 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE
#include "engine/CAIStateGroup_TrollBase.h"
bool CAIStateGroup_TrollBase::IsTimingCritical() const
{
    return true;
}
// Flatten route (flatten_pilot v4, NF324): CAIStateGroup_TrollBase_IsTimingCritical -> CAIStateGroup_TrollBase::IsTimingCritical, the RTTI-placed PDB member; class model: engine/CAIStateGroup_TrollBase.h opt-in FABLE_RETAIL_CAISTATEGROUP_TROLLBASE, FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_RTTI_DECLS (preamble of CAIStateGroupTrollBase_Initialise_0094d780.cpp).
