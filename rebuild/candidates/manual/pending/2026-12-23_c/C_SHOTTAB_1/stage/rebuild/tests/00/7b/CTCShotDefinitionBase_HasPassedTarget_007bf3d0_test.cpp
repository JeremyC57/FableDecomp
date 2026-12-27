#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7b/CTCShotDefinitionBase_HasPassedTarget_007bf3d0.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

typedef std::pair<ETCInterfaceType, CTCBase*> CEntry;
static void SetComponents(CThing* thing, CEntry* first, CEntry* last)   // sorted by type; the presence bits are set by Has()
{
    CEntry** list = reinterpret_cast<CEntry**>(&thing->Components); list[0] = first; list[1] = last; list[2] = last;
}
static void Has(CThing* thing, int type, bool on)
{
    unsigned long* bits = reinterpret_cast<unsigned long*>(&thing->UsingComponents);
    if (on) bits[type >> 5] |= 1UL << (type & 31); else bits[type >> 5] &= ~(1UL << (type & 31));
}

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); CThing* thing = Raw<CThing>();
    CEntry entries[1] = { CEntry(TCI_PHYSICS, physics) }; SetComponents(thing, entries, entries + 1); Has(thing, TCI_PHYSICS, true);
    NThingShot::CTCShotDefinitionBase* shot = Raw<NThingShot::CTCShotDefinitionBase>(); shot->ParentThing = thing;
    C3DVector target(2.0f, 0.0f, 0.0f); std::memcpy(shot->TargetPos, &target, sizeof(target));
    // moved from 0 to 1, the target at 2 is still ahead
    physics->OldPosition = C3DVector(0.0f, 0.0f, 0.0f); physics->Position = C3DVector(1.0f, 0.0f, 0.0f);
    CHECK(!shot->HasPassedTarget());
    // moved from 1 to 3: the target lies behind
    physics->OldPosition = C3DVector(1.0f, 0.0f, 0.0f); physics->Position = C3DVector(3.0f, 0.0f, 0.0f);
    CHECK(shot->HasPassedTarget());
    if (g_fails) { std::printf("007bf3d0_TEST FAIL\n"); return 1; }
    std::printf("007bf3d0_TEST PASS\n");
    return 0;
}
