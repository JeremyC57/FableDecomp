#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_BUILDING_FILTERS_PASS33
#include "engine/CThingAICreature.h"
#include "engine/CThingFilter_HasBuildingAsWorkPlace.h"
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
    union BuildingStorage { double align; unsigned char bytes[sizeof(CThingBuilding)]; } buildings[2];
    memset(buildings, 0, sizeof(buildings));
    CThingBuilding& one = *reinterpret_cast<CThingBuilding*>(buildings[0].bytes);
    CThingBuilding& two = *reinterpret_cast<CThingBuilding*>(buildings[1].bytes);
    union { double align; unsigned char bytes[sizeof(CThingAICreature)]; } storage;
    const CThingAICreature& creature = *reinterpret_cast<CThingAICreature*>(storage.bytes);
    const CThingFilter_HasBuildingAsWorkPlace first(one), second(two);
    for (int i = 0; i != 4096; ++i) {
        memset(storage.bytes, i >> 4, sizeof(storage.bytes));
        const unsigned long count = 2 + (i >> 2);
        CBaseObjectPointer node = { i%4 == 1 ? &one : i%4 == 2 ? &two : 0, count };
        CBaseObjectPointer* link = (i%4 == 0) ? 0 : &node;
        CBaseObjectPointer decoy = { i%4 == 1 ? &two : &one, count };
        CBaseObjectPointer* other = &decoy;
        const int location = 0x170 + 4;
        const int adjacent = 0x168 + 4;
        memcpy(storage.bytes + location, &link, sizeof(link));
        memcpy(storage.bytes + adjacent, &other, sizeof(other));
        unsigned char expected[sizeof(storage.bytes)];
        memcpy(expected, storage.bytes, sizeof(expected));
        if (i%4 == 3) memset(expected + location, 0, sizeof(link));
        if (first(creature) != (i%4 == 1)) return 1;
        if (second(creature) != (i%4 == 2)) return 2;
        if (memcmp(expected, storage.bytes, sizeof(expected))) return 3;
        if (decoy.refcount != count || node.refcount != count - (i%4 == 3)) return 4;
    }
    puts("006a7f90_TEST PASS");
    return 0;
}
