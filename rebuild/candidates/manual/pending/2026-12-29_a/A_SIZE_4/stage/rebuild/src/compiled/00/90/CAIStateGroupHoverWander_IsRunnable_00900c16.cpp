// Leaf: ?IsRunnable@CAIStateGroup_HoverWander@@UAE_NXZ
// Size mode: 0x00900C16 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDER_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDER
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_HoverWander.h"
bool CAIStateGroup_HoverWander::IsRunnable()
{
    return true;
}
// Flatten route (flatten_pilot v4, NF324): CAIStateGroup_HoverWander_IsRunnable -> CAIStateGroup_HoverWander::IsRunnable, the RTTI-placed PDB member; class model: engine/CAIStateGroup_HoverWander.h opt-in FABLE_RETAIL_CAISTATEGROUP_HOVERWANDER, FABLE_RETAIL_CAISTATEGROUP_HOVERWANDER_RTTI_DECLS (preamble of CAIStateGroupHoverWander_Update_00959bf0.cpp).
