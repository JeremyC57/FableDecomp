// CTCSolidToThing::RemoveThingNotSolidTo(const CThing* thing) -- remove every occurrence of the thing from the intelligent-pointer list.
// Leaf: ?RemoveThingNotSolidTo@CTCSolidToThing@@QAEXPBVCThing@@@Z
// Identity: proven; PDB name/pointer prototype and NotSolidToThings+12; own kick-finish/dragon-takeoff/JackRushToPos callers; find/remove_copy/erase helpers corroborate exact element8.
// Layout: the shared engine/CTCSolidToThing.h (NotSolidToThings +0xC); std::remove, __find 0x007379D0 and remove_copy 0x00737AD0 are the shared templates.
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING_REMOVETHINGNOTSOLIDTO
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
#include "engine/CThing.h"
#include "engine/CTCSolidToThing.h"

void CTCSolidToThing::RemoveThingNotSolidTo(const CThing* thing)
{
    NotSolidToThings.erase(std::remove(NotSolidToThings.begin(), NotSolidToThings.end(), CIntelligentPointer<const CThing>(thing)),
                           NotSolidToThings.end());
}
