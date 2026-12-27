// CTCSummonableCreature::CTCSummonableCreature(CThing& thing) -- not summoned yet, no summoner, then the definition of the thing
// Leaf: ??0CTCSummonableCreature@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079C240, 70 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, GetSubDef<CSummonableCreatureDef> 0x0079C4B0.
// Class tables: 0x0126C41C, 0x0123E7D8.
// Unit: the file also has 0x0079C200, 0x0079C570, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_VT_CTCSUMMONABLECREATURE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCSummonableCreature.h"

CTCSummonableCreature::CTCSummonableCreature(CThing& thing)
    : CTCBase(thing), HasBeenSummoned(false)
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}

CTCSummonableCreature::~CTCSummonableCreature()
{
}
