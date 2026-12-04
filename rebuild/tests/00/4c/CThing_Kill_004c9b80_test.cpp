#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_ONHIT_TEST_ACCESS
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include <cstdio>
#include <cstring>

class COnHitFixture {
public:
    static void Lock(CThing& thing) { thing.KillLocked = true; }
};

namespace {
union ThingStorage { long alignment; unsigned char bytes[sizeof(CThing)]; };
union ManagerStorage { long alignment; unsigned char bytes[sizeof(CThingManager)]; };
ManagerStorage manager;
int trace[8];
unsigned int length;
bool allowKill;

void Record(int code) { trace[length++] = code; }
void __fastcall Die(CThing*, void*) { Record(2); }
void __fastcall OnKill(CThing*, void*) { Record(3); }
bool __fastcall PreOnKill(CThing*, void*) { Record(1); return allowKill; }
// The original CThing virtual slots for OnDie, OnKill and PreOnKill are 11, 12 and 13.
void* callbacks[14];

CThing& Prepare(ThingStorage& storage)
{
    std::memset(storage.bytes, 0, sizeof(storage.bytes));
    *reinterpret_cast<void***>(storage.bytes) = callbacks;
    length = 0;
    return *reinterpret_cast<CThing*>(storage.bytes);
}

bool Traced(const int* expected, unsigned int count)
{
    return length == count && std::memcmp(trace, expected, count * sizeof(int)) == 0;
}
}

CThingManager* CThing::PCurrentThingManager = reinterpret_cast<CThingManager*>(manager.bytes);
void CThing::UpdateThingScanInclusion() { Record(4); }
void CThingManager::AddToDeadList(CThing&) { Record(5); }
void CThingManager::RemoveFromRenderList(CThing&) { Record(6); }

int main()
{
    callbacks[11] = reinterpret_cast<void*>(&Die);
    callbacks[12] = reinterpret_cast<void*>(&OnKill);
    callbacks[13] = reinterpret_cast<void*>(&PreOnKill);
    ThingStorage storage;
    CThing& immediate = Prepare(storage);
    allowKill = true;
    immediate.Kill(true);
    const int immediateTrace[] = {1, 2, 3, 4, 5, 6};
    if (!immediate.IsDead() || !immediate.IsDying() || !immediate.IsDeathPersistent() || !Traced(immediateTrace, 6))
        return 1;
    length = 0;
    immediate.Kill(true);
    if (length != 0)
        return 2;

    CThing& refused = Prepare(storage);
    allowKill = false;
    refused.Kill(true);
    const int refusedTrace[] = {1};
    if (refused.IsDead() || refused.IsDying() || !Traced(refusedTrace, 1))
        return 3;

    CThing& delayed = Prepare(storage);
    delayed.Kill(false);
    const int delayedTrace[] = {3, 4, 5, 6};
    if (!delayed.IsDead() || !delayed.IsDying() || delayed.IsDeathPersistent() || !Traced(delayedTrace, 4))
        return 4;

    CThing& locked = Prepare(storage);
    COnHitFixture::Lock(locked);
    locked.Kill(true);
    if (locked.IsDead() || locked.IsDying() || length != 0)
        return 5;
    std::puts("004c9b80_TEST PASS");
    return 0;
}
