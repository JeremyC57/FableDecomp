// CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup() const -- no combat state group
// Leaf: ?IsCombatStateGroup@CAIStateGroup_HoverWanderAroundThing@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090292B.
// Name: FableWin.pdb (one PDB name set).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_ISCOMBATSTATEGROUP
#include "fable_string.h"
class CThingCreatureBase;
#include "engine/CAIStateGroup_HoverWanderAroundThing.h"

bool CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup() const
{
    return false;
}
