// CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup() const -- returns false
// Leaf: ?IsCombatStateGroup@CAIStateGroup_HoverWanderAroundThing@@UBE_NXZ
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090292B, 3 bytes; slot 20 of the class table 0x0128D1BC (RTTI .?AVCAIStateGroup_HoverWanderAroundThing@@). Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_HoverWanderAroundThing.h with the class's own virtual functions; before, a free function.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_OVERRIDES
#include "engine/CAIStateGroup_HoverWanderAroundThing.h"

bool CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup() const { return false; }
