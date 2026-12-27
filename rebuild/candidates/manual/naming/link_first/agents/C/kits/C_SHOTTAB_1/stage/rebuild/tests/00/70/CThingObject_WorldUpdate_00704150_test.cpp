#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/70/CThingObject_WorldUpdate_00704150.cpp"   // the row's own code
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

static int g_shotUpdates = 0, g_ownUpdates = 0, g_kills = 0; static bool g_baseResult = false;
bool CThingGameObject::WorldUpdate() { return g_baseResult; }
void CThingObject::WorldUpdateWeaponTrails() { ++g_ownUpdates; }
void CThing::Kill(bool now) { if (now) ++g_kills; }
void NThingShot::CTCShotDefinitionBase::Update() { ++g_shotUpdates; }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    CTCCarryable* carryable = Raw<CTCCarryable>(); NThingShot::CTCShotDefinitionBase* shot = Raw<NThingShot::CTCShotDefinitionBase>();
    CEntry entries[2] = { CEntry(TCI_CARRYABLE, carryable), CEntry(TCI_SHOT_DEFINITION, shot) };
    CThingObject* object = Raw<CThingObject>(); SetComponents(object, entries, entries + 2);
    carryable->PCarryingTC = reinterpret_cast<CTCCarrying*>(carryable);
    object->Health = 10.0f; object->DiesOff = true; object->DieOffTimer = 2;
#define UPDATE() object->CThingObject::WorldUpdate()
    CHECK(!UPDATE() && object->DieOffTimer == 1 && g_ownUpdates == 1);                 // counts down
    Has(object, TCI_CARRYABLE, true);                                                  // carried: no countdown
    CHECK(!UPDATE() && object->DieOffTimer == 1);
    carryable->PCarryingTC = 0;
    CHECK(UPDATE() && object->DieOffTimer == 0 && g_kills == 1);                       // time up: killed
    object->DieOffTimer = 5; Has(object, TCI_SHOT_DEFINITION, true);                   // a shot: no countdown, the shot is updated
    CHECK(!UPDATE() && object->DieOffTimer == 5 && g_shotUpdates == 1);
    object->Health = 0.0f; CHECK(UPDATE() && g_kills == 2);                            // no health: killed
    g_baseResult = true; CHECK(UPDATE() && g_kills == 2);                              // the base has handled it
    if (g_fails) { std::printf("00704150_TEST FAIL\n"); return 1; }
    std::printf("00704150_TEST PASS\n");
    return 0;
}
