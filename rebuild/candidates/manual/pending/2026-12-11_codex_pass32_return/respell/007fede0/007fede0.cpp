// Leaf: ?GetFreeActionPoint@CTCUserActionPointBase@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@AAJ@Z
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/CTCUserActionPointBase.h"

bool CTCUserActionPointBase::GetFreeActionPoint(CThing& thing, C3DVector& position, CRightHandedSet& rh, long& index)
{
    if (FreeActionPointIndexes.empty())
        return false;
    UpdateBlockedActionPoints();
    PThing = CIntelligentPointer<CThing>(&thing);
    do {
        unsigned long count = FreeActionPointIndexes.size();
        unsigned long pick = GFRandom(count, PeekWorld().GetWorldSeed());
        index = FreeActionPointIndexes[pick];
        FreeActionPointIndexes.erase(FreeActionPointIndexes.begin() + pick);
        long value = index;
        long* last = BlockedActionPointIndexes.end();
        if (std::find(BlockedActionPointIndexes.begin(), last, value) == last) {
            CThing* owner = PThing.Get();
            if (!IsActionPointIndexBlocked(*owner, position, rh, index))
                return true;
            BlockedActionPointIndexes.push_back(index);
        }
    } while (!FreeActionPointIndexes.empty());
    return false;
}