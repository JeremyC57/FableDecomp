#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#include "engine/CThing.h"
#include "engine/CAIStateGroup_MazeBase.h"
#include "engine/NCreatureMode.h"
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


struct MazeAccess : public CAIStateGroup_MazeBase {
    typedef bool (CAIStateGroup_MazeBase::*Query)();
    static Query Member() { return &MazeAccess::HasEnemyBeenKnockedDown; }
};

static const CThing* expected;
static int calls;
static bool knockedDown;

bool FABLE_FASTCALL NCreatureMode::IsKnockedDown(const CThing& thing)
{
    calls += (&thing == expected) ? 1 : 100;
    return knockedDown;
}

int main()
{
    union { double alignment; unsigned char bytes[sizeof(CAIStateGroup_MazeBase)]; } state;
    union Target { double alignment; unsigned char bytes[sizeof(CThing)]; } things[2];
    CAIStateGroup_MazeBase& group = *reinterpret_cast<CAIStateGroup_MazeBase*>(state.bytes);
    MazeAccess::Query query = MazeAccess::Member();
    for (int i = 0; i != 4096; ++i) {
        memset(state.bytes, i >> 4, sizeof(state.bytes));
        CThing* target = reinterpret_cast<CThing*>(things[i & 1].bytes);
        CBaseObjectPointer node = { target, i + 1 };
        CBaseObjectPointer* data = &node;
        memcpy(state.bytes + 0x18, &data, sizeof(data));
        expected = target;
        calls = 0;
        knockedDown = (i & 2) != 0;
        if ((group.*query)() != knockedDown || calls != 1) return 1;
        if (node.object != target || node.refcount != (unsigned long)i + 1) return 2;
    }
    puts("00954130_TEST PASS");
    return 0;
}
