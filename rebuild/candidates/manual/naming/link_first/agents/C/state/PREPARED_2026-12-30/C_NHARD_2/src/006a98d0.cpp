// CThingPlayerCreature::GetHeroCombatDef() const: the hero combat definition.
// Leaf: ?GetHeroCombatDef@CThingPlayerCreature@@QBEABVCHeroCombatDef@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A98D0, length 7 bytes. Caller: 0x005DAB10. Name: all three PDBs.
// Layout: PHeroCombatDef +0x1E8.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_GETHEROCOMBATDEF
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CHeroCombatDef.h"

const CHeroCombatDef& CThingPlayerCreature::GetHeroCombatDef() const { return *PHeroCombatDef; }
