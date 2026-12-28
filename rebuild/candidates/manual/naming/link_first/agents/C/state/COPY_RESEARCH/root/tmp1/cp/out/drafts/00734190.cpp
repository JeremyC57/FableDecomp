// CTCCombat::RemoveThingToAlwaysBlock(const CThing* thing) -- remove every occurrence of the thing from the intelligent-pointer list.
// Leaf: ?RemoveThingToAlwaysBlock@CTCCombat@@QAEXPBVCThing@@@Z
// Identity: proven; PDB name and AlwaysBlockThings donor+92 ->retail+84; own CGSI::EntitySetAlwaysBlockAttacksFromThing0x89DFF0 caller; find/remove_copy/erase helpers corroborate exact element8.
// Layout: the shared engine/CTCCombat.h (AlwaysBlockThings +0x54); std::remove, __find 0x007379D0 and remove_copy 0x00737AD0 are the shared templates.
#define FABLE_RETAIL_CTCCOMBAT_REMOVETHINGTOALWAYSBLOCK_DECL
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_BLOCK_ADDITION_PASS33
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

void CTCCombat::RemoveThingToAlwaysBlock(const CThing* thing)
{
    AlwaysBlockThings.erase(std::remove(AlwaysBlockThings.begin(), AlwaysBlockThings.end(), CIntelligentPointer<const CThing>(thing)),
                            AlwaysBlockThings.end());
}
