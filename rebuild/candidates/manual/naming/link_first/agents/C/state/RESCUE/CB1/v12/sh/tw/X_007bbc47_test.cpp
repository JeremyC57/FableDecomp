#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7b/CTCShotDefinitionProjectile_UpdateMovement_007bbc47.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static void SetTable(void* object, void** table) { *static_cast<void***>(object) = table; }

static bool g_passed = true;
static int g_calls = 0, g_argument = -1;
static void* g_self = 0;
bool NThingShot::CTCShotDefinitionBase::HasPassedTarget() const { return g_passed; }
static void __fastcall EnableGravity(void* self, void*, bool enable) { ++g_calls; g_self = self; g_argument = enable; }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    void* table[72] = { 0 }; table[38] = (void*)&EnableGravity;   // slot 38 of CTCPhysicsBase
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, table);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics;
    NThingShot::CTCShotDefinitionProjectile* shot = Raw<NThingShot::CTCShotDefinitionProjectile>(); shot->ParentThing = thing;
    // the target is passed: the slot is called with true
    shot->NThingShot::CTCShotDefinitionProjectile::UpdateMovement();
    CHECK(g_calls == 1 && g_argument == 1 && g_self == physics);
    // not passed: the slot is not called
    g_passed = false; g_argument = -1;
    shot->NThingShot::CTCShotDefinitionProjectile::UpdateMovement();
    CHECK(g_calls == 1 && g_argument == -1);
    if (g_fails) { std::printf("BEHAVIOR_FAIL\n"); return 1; }
    std::printf("007bbc47_TEST PASS\n");
    return 0;
}
