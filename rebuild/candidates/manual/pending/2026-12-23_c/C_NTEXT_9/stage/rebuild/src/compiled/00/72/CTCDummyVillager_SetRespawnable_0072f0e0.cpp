// CTCDummyVillager::SetRespawnable(bool) -- whether the villager comes back (Respawnable, +0x48).
// Leaf: ?SetRespawnable@CTCDummyVillager@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072F0E0. Name: Ego_r.pdb and FableWin.pdb; the row stood before as CTCPhysicsNavigator::EnableNavigator, a
//   label carried over from a function with the same bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCDummyVillager.h"

void CTCDummyVillager::SetRespawnable(bool respawnable)
{
    Respawnable = respawnable;
}
