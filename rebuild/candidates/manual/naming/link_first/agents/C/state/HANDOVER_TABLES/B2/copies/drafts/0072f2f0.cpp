// CTCDummyVillager::SetupFromVillager(CThingAICreature&, bool) -- remember the villager, copy its def type and home/work buildings into the dummy, and mark the dummy a guard when the villager's GetProperties() is 3
// Leaf: SetupFromVillager
//
// Retail 0x0072F2F0, 142 bytes (`ret 8`). Ego_r.pdb `?SetupFromVillager@CTCDummyVillager@@QAEXAAVCThingAICreature
// @@_N@Z`. Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (then the
// CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0), ::SetPItem @ 0x00A01B90 (twice),
// ::GetPItem @ 0x00A01B50 (three times), ::~CBaseIntelligentPointer @ 0x00A01C10, CTCDummyVillager::
// SetupFromData(unsigned long, CThingBuilding*, CThingBuilding*, bool) @ 0x0072F170, the villager's
// virtual slot 48 (+0xc0): CThingAICreature::GetProperties @ 0x00830140 (class table 0x0127293C).
// Layout = Ego_r.pdb CTCDummyVillager: Creature +0x30, Guard +0x49; retail CThing def index word +0x8c,
// CThingAICreature home / work building intelligent pointers at +0x168 / +0x170.
// Shape: `Creature = CIntelligentPointer<CThingAICreature>(&villager)` (temporary built in the frame,
// inline operator= taking GetPItem() into a local before SetPItem, temporary destroyed out of line);
// the home building and the def type are named locals read before the call so their loads precede
// the argument pushes (ebx / ebp).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCDummyVillager.h"

void CTCDummyVillager::SetupFromVillager(CThingAICreature& villager, bool respawnable)
{
    Creature = CIntelligentPointer<CThingAICreature>(&villager);
    CThingBuilding* home = villager.GetHomeBuilding();
    unsigned long def_type = villager.GetDefGlobalIndex();
    SetupFromData(def_type, home, villager.GetWorkBuilding(), respawnable);
    if (villager.GetProperties() == 3)
        Guard = true;
}
