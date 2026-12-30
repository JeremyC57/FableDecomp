// public: void * __thiscall CEnvironmentSpellEffectInterpolator::DisplacementMonochromeEffectColourFadeTo(float, NScreenEffect::ScreenEffectPriority, CRGBFloatColour const &)
// Leaf: ?DisplacementMonochromeEffectColourFadeTo@CEnvironmentSpellEffectInterpolator@@QAEPAXMW4ScreenEffectPriority@NScreenEffect@@ABVCRGBFloatColour@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B8370.
// Forwards to a helper subobject at this+0x90, reordering the args.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CRGBFloatColour;

#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CMainGameComponent.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_DISPLACEMENTMONOCHROMEEFFECTCOLOURFADETO_ONE
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERPOLATOR
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void* CEnvironmentSpellEffectInterpolator::DisplacementMonochromeEffectColourFadeTo(float first, NScreenEffect::ScreenEffectPriority last, CRGBFloatColour const& dest)
{
    return ((NScreenEffect::CScreenEffectPriorityStack&)ScreenEffectPriorityStack).InsertDisplacementEntry(first, dest, last);
}
