#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#include "engine/CThing.h"
#include "engine/CVillageTaskSecuritySweep.h"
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

int main()
{
    union ThingStorage { double alignment; unsigned char bytes[sizeof(CThing)]; } things[2];
    memset(things, 0, sizeof(things));
    union { double alignment; unsigned char bytes[sizeof(CVillageTaskSecuritySweep)]; } storage;
    const CVillageTaskSecuritySweep& task = *reinterpret_cast<const CVillageTaskSecuritySweep*>(storage.bytes);
    CThing& creature = *reinterpret_cast<CThing*>(things[0].bytes);
    CThing& other = *reinterpret_cast<CThing*>(things[1].bytes);
    for (int i = 0; i != 4096; ++i) {
        memset(storage.bytes, i >> 4, sizeof(storage.bytes));
        const unsigned long count = 1 + (i >> 2);
        CBaseObjectPointer* tracked = (i % 4) ? new CBaseObjectPointer : 0;
        if (tracked) {
            tracked->object = (i%4 == 1) ? &creature : (i%4 == 2) ? &other : 0;
            tracked->refcount = count;
        }
        const int location = 12;
        memcpy(storage.bytes + location, &tracked, sizeof(tracked));
        unsigned char expected[sizeof(storage.bytes)];
        memcpy(expected, storage.bytes, sizeof(expected));
        if (i%4 == 3) memset(expected + location, 0, sizeof(tracked));

        if (task.CVillageTaskSecuritySweep::IsCreatureAssignedToTask(creature) != (i%4 == 1)) return 1;
        if (memcmp(expected, storage.bytes, sizeof(expected))) return 2;
        if (task.CVillageTaskSecuritySweep::IsCreatureAssignedToTask(other) != (i%4 == 2)) return 3;
        if (memcmp(expected, storage.bytes, sizeof(expected))) return 4;
        if (i%4 != 0 && (i%4 != 3 || count > 1)) {
            if (tracked->refcount != count - (i%4 == 3)) return 5;
            delete tracked;
        }
    }
    puts("00860fa0_TEST PASS");
    return 0;
}
