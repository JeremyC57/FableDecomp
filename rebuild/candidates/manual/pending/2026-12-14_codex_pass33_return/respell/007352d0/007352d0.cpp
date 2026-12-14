// Flags: /O2 /Oy /W3
// Leaf: ?AddThingToAlwaysBlock@CTCCombat@@QAEXPBVCThing@@@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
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
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_BLOCK_ADDITION_PASS33
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

void CTCCombat::AddThingToAlwaysBlock(const CThing* thing)
{
    CIntelligentPointer<const CThing> pointer(thing);
    CIntelligentPointer<const CThing>* end = AlwaysBlockThings.end();
    if (std::find(AlwaysBlockThings.begin(), end, pointer)==end)
        AlwaysBlockThings.push_back(pointer);
}
