// Leaf: ?RemoveCreatureTriggerer@CTCCreatureGenerator@@QAEXAAVCThingCreatureBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_TRIGGERER_RANGE_CALLS_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "stlport/targeting_algorithms.h"

#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_SCRIPTTRIGGERERS
#define FABLE_RETAIL_CTCCREATUREGENERATOR_TRIGGERERS
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureGenerator.h"

void CTCCreatureGenerator::RemoveCreatureTriggerer(CThingCreatureBase& thing)
{
    std::vector<CIntelligentPointer<CThingCreatureBase> >::iterator last = CreatureTriggerers.end();
    CIntelligentPointer<CThingCreatureBase> trigger;
    trigger.Set(&thing);
    CreatureTriggerers.erase(std::remove(CreatureTriggerers.begin(), CreatureTriggerers.end(), trigger), last);
}

// Inline-budget: the only table slot is the 28-byte deleting destructor
// at 004D6915. The deferred pointer specialization uses the size setting
// of that owner. Range helpers are called at 0074CEE0 and 0074CE40.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
