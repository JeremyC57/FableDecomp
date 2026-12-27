#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7b/NThingShotCTCShotDefinitionTearInGround_UpdateMovement_007bbdca.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static void SetTable(void* object, void** table) { *static_cast<void***>(object) = table; }

static int g_gravity = -1, g_positions = 0;
static CWorldMap* g_map = 0;
CWorldMap& CTCBase::GetWorldMap() { return *g_map; }
float CWorldMap::GetGroundSizeZAt(const C3DVector& position) const { return position.X + position.Y; }
static void __fastcall EnableGravity(void*, void*, bool enable) { g_gravity = enable; }
static void __fastcall SetPosition(CTCPhysicsBase* self, void*, const C3DVector& position) { ++g_positions; const_cast<C3DVector&>(self->GetPosition()) = position; }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    void* table[72] = { 0 }; table[30] = (void*)&SetPosition; table[38] = (void*)&EnableGravity;   // slots of CTCPhysicsBase
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, table);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics; g_map = Raw<CWorldMap>();
    const_cast<C3DVector&>(physics->GetPosition()) = C3DVector(1.0f, 2.0f, 9.0f);
    NThingShot::CTCShotDefinitionTearInGround* shot = Raw<NThingShot::CTCShotDefinitionTearInGround>(); shot->ParentThing = thing;
    shot->NThingShot::CTCShotDefinitionTearInGround::UpdateMovement();
    const C3DVector& position = physics->GetPosition();
    CHECK(g_positions == 1 && g_gravity == 0);
    CHECK(position.X == 1.0f && position.Y == 2.0f && position.Z == 3.0f);
    if (g_fails) { std::printf("007bbdca_TEST FAIL\n"); return 1; }
    std::printf("007bbdca_TEST PASS\n");
    return 0;
}
