// CTCCreatureGenerator::RemoveCreatureTriggerer(CThingCreatureBase& thing) -- remove every occurrence of the thing from the intelligent-pointer list.
// Leaf: ?RemoveCreatureTriggerer@CTCCreatureGenerator@@QAEXAAVCThingCreatureBase@@@Z
// Identity: proven; PDB name/reference prototype and CreatureTriggerers donor+40 ->retail+28; own CGSI::CreatureGeneratorRemoveTriggerer0x89ECC0 caller; find/remove_copy/erase helpers corroborate exact element8.
// Layout: engine/CTCCreatureGenerator.h, CreatureTriggerers typed as Ego_r.pdb names it (+0x1C); search, copy and range erase are only declared, as retail calls them (0x0074CEE0, 0x0074CE40, 0x0074D3E0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32          // 0x004D6915
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_TRIGGERER_RANGE_CALLS_PASS33                  // 0x0074CEE0, 0x0074CE40
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE             // 0x0074D3E0
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_SCRIPTTRIGGERERS
#define FABLE_RETAIL_CTCCREATUREGENERATOR_UNDEAD
#define FABLE_RETAIL_CTCCREATUREGENERATOR_TRIGGERERS
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CArray.h"
#include "engine/CDefIndex.h"
#include "engine/CTCCreatureGenerator.h"
#include "stlport/targeting_algorithms.h"

void CTCCreatureGenerator::RemoveCreatureTriggerer(CThingCreatureBase& thing)
{
    CreatureTriggerers.erase(std::remove(CreatureTriggerers.begin(), CreatureTriggerers.end(), CIntelligentPointer<CThingCreatureBase>(&thing)),
        CreatureTriggerers.end());
}
