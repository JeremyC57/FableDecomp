#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7b/NThingShotCTCShotDefinitionDrainLife_UpdateCollision_007bdac7.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static void SetTable(void* object, void** table) { *static_cast<void***>(object) = table; }

CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }   // the test keeps the object itself in PData
static void Point(CBaseIntelligentPointer& pointer, const void* thing) { pointer.PData = reinterpret_cast<CBaseObjectPointer*>(const_cast<void*>(thing)); }

static CThing* g_alive[4];
static bool Alive(const void* thing) { for (int i = 0; i < 4; ++i) if (thing && g_alive[i] == thing) return true; return false; }
static bool Alive(const CIntelligentPointer<CThing>& pointer) { return Alive(static_cast<const void*>(pointer.Get())); }
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing) { return Alive(thing); }
static int g_base = 0, g_healed = 0; static void* g_healedThing = 0; static float g_amount = 0; static bool g_show = false;
static int g_killed = 0; static CThing* g_killedThing = 0;
void NThingShot::CTCShotDefinitionBase::UpdateCollision(bool& killed_me) { ++g_base; killed_me = false; }
void CThing::Kill(bool) { ++g_killed; g_killedThing = this; }
static void __fastcall ModifyHealth(void* self, void*, float amount, bool show) { ++g_healed; g_healedThing = self; g_amount = amount; g_show = show; }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    void* table[72] = { 0 }; table[59] = (void*)&ModifyHealth;   // slot 59 of CThingPhysical
    CThingPhysical* target = Raw<CThingPhysical>(); CThingPhysical* other = Raw<CThingPhysical>(); CThing* soul = Raw<CThing>();
    SetTable(target, table); SetTable(other, table);
    NThingShot::CTCShotDefinitionDrainLife* shot = Raw<NThingShot::CTCShotDefinitionDrainLife>();
    shot->AmountToHeal = 7.5f; Point(shot->PSoulEffect, soul); g_alive[2] = soul;
    bool finished = false;
#define UPDATE() shot->NThingShot::CTCShotDefinitionDrainLife::UpdateCollision(finished)
    // dead target: kill the soul effect, finished
    Point(shot->PTargetThing, target); Point(shot->PBestCollisionThing, other);
    shot->BestCollisionType = (ECollideType)5;
    UPDATE();
    CHECK(finished && g_killed == 1 && g_killedThing == soul && shot->BestCollisionType == 5 && g_base == 1);
    // alive target, hit something else: keep going
    g_alive[0] = target; g_alive[1] = other;
    UPDATE();
    CHECK(!finished && shot->BestCollisionType == 0 && g_killed == 1 && g_healed == 0);
    // alive target hit, healable
    Point(shot->PBestCollisionThing, target); target->ThingTypeFlags = 2;
    UPDATE();
    CHECK(finished && g_healed == 1 && g_healedThing == target && g_amount == 7.5f && g_show && g_killed == 2);
    // not healable flag
    target->ThingTypeFlags = 0xfd;
    UPDATE();
    CHECK(finished && g_healed == 1 && g_killed == 3);
    // soul effect dead: no kill
    g_alive[2] = 0; target->ThingTypeFlags = 2;
    UPDATE();
    CHECK(finished && g_healed == 2 && g_killed == 3);
    // null target
    Point(shot->PTargetThing, 0); g_alive[2] = soul;
    UPDATE();
    CHECK(finished && g_killed == 4 && g_healed == 2);
    if (g_fails) { std::printf("007bdac7_TEST FAIL\n"); return 1; }
    std::printf("007bdac7_TEST PASS\n");
    return 0;
}
