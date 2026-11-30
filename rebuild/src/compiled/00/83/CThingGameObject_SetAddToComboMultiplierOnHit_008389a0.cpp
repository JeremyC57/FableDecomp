// CThingGameObject::SetAddToComboMultiplierOnHit(bool value) -- set the add-to-combo-multiplier flag and mark it as overridden
// Leaf: ?SetAddToComboMultiplierOnHit@CThingGameObject@@QAEX_N@Z
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7): was ?SetAddToComboMultiplierOnHit@CThingGameObject_Methods@@QAEX_N@Z
//   (a row-local `_Methods` carrier on the flat class, the +0xC8 bitfield byte as an opaque array); now the member of the retail branch
//   of engine/CThingGameObject.h (FABLE_RETAIL_CTHINGGAMEOBJECT + its _COMBOMULTIPLIER declaration opt-in, the one the landed callers
//   0x0079ACC0 / 0x0079B6F0 / 0x007C57C0 use): the PDB bool:1 AddToComboMultiplierOnHit / AddToComboMultiplierOnHitOverrideSet.
//   Ego_r.pdb / FableWin.pdb ?SetAddToComboMultiplierOnHit@CThingGameObject@@QAEX_N@Z. Retail @ 0x008389A0.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_COMBOMULTIPLIER
#include "engine/CThingGameObject.h"

void CThingGameObject::SetAddToComboMultiplierOnHit(bool value)
{
    AddToComboMultiplierOnHit = value;
    AddToComboMultiplierOnHitOverrideSet = true;
}
