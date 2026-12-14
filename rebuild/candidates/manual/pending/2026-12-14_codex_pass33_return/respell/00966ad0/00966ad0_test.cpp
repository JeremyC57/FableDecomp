#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_METHODS
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroup_TavernServer.h"
#include "engine/CThingBuilding.h"
#include "engine/CBaseObjectPointer.h"

#ifndef FABLE_TEST_LINK_POINTER_OWNER
// Boundary for the isolated test. The joint test links the optimized getter.
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    if (!PData) return 0;
    if (PData->object) return PData->object;
    CBaseObjectPointer* expired = PData;
    PData = 0;
    if (--expired->refcount == 0) delete expired;
    return 0;
}
#endif


static CThingBuilding* expected;
static CAIStateGroupBase* group;
static EAIActionReturn result;
static int calls;

EAIActionReturn CAIStateGroupBase::AIAction_MinionWander(EMovementType movement, CThingBuilding* pub)
{
    calls += this == group && movement == AI_MOVEMENT_WALKING && pub == expected ? 1 : 100;
    return result;
}

int main()
{
    union { double alignment; unsigned char bytes[sizeof(CAIStateGroup_TavernServer)]; } state;
    union Pub { double alignment; unsigned char bytes[sizeof(CThingBuilding)]; } pubs[2];
    CAIStateGroup_TavernServer& server = *reinterpret_cast<CAIStateGroup_TavernServer*>(state.bytes);
    group = &server;
    for (int i = 0; i != 4096; ++i) {
        memset(state.bytes, i >> 4, sizeof(state.bytes));
        expected = (i & 2) ? reinterpret_cast<CThingBuilding*>(pubs[i & 1].bytes) : 0;
        CBaseObjectPointer node = { expected, i + 2 };
        CBaseObjectPointer* data = (i%4 == 0) ? 0 : &node;
        memcpy(state.bytes + 0x38, &data, sizeof(data));
        calls = 0;
        result = static_cast<EAIActionReturn>(i % 5);
        if (server.WanderWithinTavern() != result || calls != 1) return 1;
        if (node.object != expected || node.refcount != (unsigned long)i + 2 - (i%4 == 1)) return 2;
        CBaseObjectPointer* after;
        memcpy(&after, state.bytes + 0x38, sizeof(after));
        if (after != (expected ? data : 0)) return 3;
    }
    puts("00966ad0_TEST PASS");
    return 0;
}
