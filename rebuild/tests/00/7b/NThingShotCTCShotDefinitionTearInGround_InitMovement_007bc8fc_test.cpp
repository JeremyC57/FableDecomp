#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7b/NThingShotCTCShotDefinitionTearInGround_InitMovement_007bc8fc.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static void SetTable(void* object, void** table) { *static_cast<void***>(object) = table; }

CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }   // the test keeps the object itself in PData
static void Point(CBaseIntelligentPointer& pointer, const void* thing) { pointer.PData = reinterpret_cast<CBaseObjectPointer*>(const_cast<void*>(thing)); }

static const char*& Text(const CCharString& text) { return *reinterpret_cast<const char**>(const_cast<CCharString*>(&text)); }   // the test keeps the literal itself
CCharString::CCharString(const char* text, long) { Text(*this) = text; }
CCharString::~CCharString() { }

static bool g_alive = true;
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing) { return thing != 0 && g_alive; }
long CMainGameComponent::ConstantFPS = 30;
static CWorldMap* g_map = 0; static C3DVector g_target(3.0f, 4.0f, 0.0f), g_velocity(0.0f, 0.0f, 0.0f);
static int g_components = 0, g_updates = 0, g_resets = 0, g_velocities = 0; static unsigned long g_flags = 0; static const char* g_component = "";
CWorldMap& CTCBase::GetWorldMap() { return *g_map; }
float CWorldMap::GetGroundSizeZAt(const C3DVector&) const { return 1.0f; }
C3DVector __fastcall NThingShot::GetCreatureFireAtPos(const CThing&) { return g_target; }
C3DVector& C3DVector::AccurateNormalise() { float length = (float)std::sqrt(X * X + Y * Y + Z * Z); X /= length; Y /= length; Z /= length; return *this; }
void CTCPhysicsBase::SetVelocity(const C3DVector& velocity) { ++g_velocities; g_velocity = velocity; }
CTCBase* CThing::AddTC(const CCharString& name, bool, const CTCParamsBase*) { ++g_components; g_component = Text(name); return 0; }
static void __fastcall ResetPosition(CTCPhysicsBase* self, void*, const C3DVector& position) { ++g_resets; const_cast<C3DVector&>(self->GetPosition()) = position; }
static void __fastcall SetInteractionFlags(void*, void*, unsigned long flags) { g_flags = flags; }
static void __fastcall UpdateMovement(void*, void*) { ++g_updates; }
static bool Near(float a, float b) { return std::fabs(a - b) < 1e-5f; }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    void* physicsTable[72] = { 0 }; physicsTable[31] = (void*)&ResetPosition; physicsTable[43] = (void*)&SetInteractionFlags;   // slots of CTCPhysicsBase
    void* shotTable[44] = { 0 }; shotTable[35] = (void*)&UpdateMovement;
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, physicsTable);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics; g_map = Raw<CWorldMap>(); CThing* target = Raw<CThing>();
    CThingShotDef* def = Raw<CThingShotDef>(); def->Speed = 30.0f;
    NThingShot::CTCShotDefinitionTearInGround* shot = Raw<NThingShot::CTCShotDefinitionTearInGround>(); SetTable(shot, shotTable);
    shot->ParentThing = thing; Point(shot->PTargetThing, target); shot->PShotDef.Object = def;
    // target alive: starts two units ahead on the ground and flies along it, speed / frames per second
    physics->Position = C3DVector(0.0f, 0.0f, 5.0f);
    shot->NThingShot::CTCShotDefinitionTearInGround::InitMovement();
    CHECK(Near(physics->Position.X, 1.2f) && Near(physics->Position.Y, 1.6f) && physics->Position.Z == 1.0f);
    CHECK(Near(g_velocity.X, 0.6f) && Near(g_velocity.Y, 0.8f) && g_velocity.Z == 0.0f);
    CHECK(g_resets == 1 && g_velocities == 1 && g_flags == 0x14 && g_updates == 1);
    CHECK(g_components == 1 && std::strcmp(g_component, "CTCHitOnCollision") == 0);
    // target dead: nothing happens
    g_alive = false; physics->Position = C3DVector(0.0f, 0.0f, 5.0f);
    shot->NThingShot::CTCShotDefinitionTearInGround::InitMovement();
    CHECK(g_components == 1 && g_updates == 1 && physics->Position.Z == 5.0f);
    if (g_fails) { std::printf("007bc8fc_TEST FAIL\n"); return 1; }
    std::printf("007bc8fc_TEST PASS\n");
    return 0;
}
