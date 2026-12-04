#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/EAIStateGroupType.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

#include <stdio.h>
#include <string.h>

static unsigned calls;
static const void* received;
static EAIStateGroupType requested;

static EAIStateGroupType FABLE_FASTCALL fixture_type(const void* group)
{
    ++calls;
    received = group;
    return requested;
}

int main()
{
    typedef EAIStateGroupType (FABLE_FASTCALL *Slot)(const void*);
    Slot table[9] = {0};
    table[8] = fixture_type;
    Slot* vtable = table;
    unsigned long brain[(sizeof(CAIBrain) + 3) / 4] = {0};
    unsigned long group[(sizeof(CAIStateGroupBase) + 3) / 4] = {0};
    memcpy(group, &vtable, sizeof(vtable));
    const CAIBrain* owner = reinterpret_cast<const CAIBrain*>(brain);
    for (int type = 0; type < 16; ++type) {
        for (int state = 0; state < 3; ++state) {
            const void* active = state ? group : 0;
            memcpy(reinterpret_cast<unsigned char*>(brain) + 0x38, &active, sizeof(active));
            reinterpret_cast<unsigned char*>(group)[0x10] = state == 2;
            requested = static_cast<EAIStateGroupType>(type);
            received = 0;
            calls = 0;
            const EAIStateGroupType result = owner->GetCurrentStateGroupType();
            if (result != (state == 1 ? requested : AI_STATE_NONE)) return 1;
            if (calls != static_cast<unsigned>(state == 1)) return 2;
            if (received != (state == 1 ? group : 0)) return 3;
        }
    }
    puts("0088b780_TEST PASS 48");
    return 0;
}
