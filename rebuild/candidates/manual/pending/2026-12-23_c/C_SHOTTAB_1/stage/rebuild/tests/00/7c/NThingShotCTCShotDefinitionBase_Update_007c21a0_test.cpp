#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#define private public     // the test sets the members the row reads
#define protected public
#include "../src/compiled/00/7c/NThingShotCTCShotDefinitionBase_Update_007c21a0.cpp"   // the row's own code
#undef private
#undef protected

template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}

static void SetTable(void* object, void** table) { *static_cast<void***>(object) = table; }

// CIntelligentPointer over the thing itself: what the header leaves to other rows
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }
typedef CIntelligentPointer<const CThing> CThingPointer;
static bool Same(const CBaseIntelligentPointer& a, const CBaseIntelligentPointer& b) { return a.GetPItem() == b.GetPItem(); }
namespace std {
template <class I, class T> I __fastcall __find(I first, I last, const T& value, const random_access_iterator_tag&) { while (first != last && !Same(*first, value)) ++first; return first; }
template <class I, class O, class T> O __fastcall remove_copy(I first, I last, O out, const T& value) { for (; first != last; ++first) if (!Same(*first, value)) { out->SetPItem(first->GetPItem()); ++out; } return out; }
template <class T, class A> typename vector<T, A>::iterator vector<T, A>::erase(iterator first, iterator last) { this->_M_finish = first + (this->_M_finish - last); return first; }
}
static char g_log[256];
static void Log(const char* text) { std::strcat(g_log, text); std::strcat(g_log, ","); }
static bool g_passed = true, g_collides = true, g_moving = false, g_killed = false; static long g_frame = 0; static CWorld* g_world = 0;
long CMainGameComponent::ConstantFPS = 30;
long __fastcall CWorld::GetFrame() { return g_frame; }
CWorld& CTCBase::GetWorld() const { return *g_world; }
bool NThingShot::CTCShotDefinitionBase::HasPassedTarget() const { return g_passed; }
void NThingShot::CTCShotDefinitionBase::OnCollisionProper(bool& killed_me) { Log(killed_me ? "proper1" : "proper0"); }
void CThing::Kill(bool now) { g_killed = now; Log("kill"); }
void CTCPhysicsBase::SetAsMoving(bool moving) { g_moving = moving; Log("moving"); }
static void __fastcall UpdateMovement(void*, void*) { Log("move"); }
static void __fastcall UpdateFacingDirection(void*, void*) { Log("orient"); }
static void __fastcall UpdateCollision(void*, void*, bool& killed_me) { killed_me = g_collides; Log("check"); }
static void __fastcall UpdateEffects(void*, void*) { Log("post"); }
static void __fastcall UpdateCreatureAwarenessOfMe(void*, void*) { Log("aware"); }
static void __fastcall OnSubShotTrigger(void*, void*) { Log("sub"); }
static void __fastcall OnPassingTarget(void*, void*) { Log("passed"); }

static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

int main()
{
    void* table[44] = { 0 };
    table[35] = (void*)&UpdateMovement; table[36] = (void*)&UpdateFacingDirection; table[37] = (void*)&UpdateCollision; table[38] = (void*)&UpdateEffects;
    table[39] = (void*)&UpdateCreatureAwarenessOfMe; table[40] = (void*)&OnSubShotTrigger; table[41] = (void*)&OnPassingTarget;
    CThing* owner = Raw<CThing>(); owner->PhysicsTC = Raw<CTCPhysicsBase>(); g_world = Raw<CWorld>();
    CBaseObject* a = reinterpret_cast<CBaseObject*>(Raw<CThing>()); CBaseObject* b = reinterpret_cast<CBaseObject*>(Raw<CThing>());
    CThingPointer* items = static_cast<CThingPointer*>(std::malloc(4 * sizeof(CThingPointer)));
    for (int i = 0; i < 4; ++i) new (static_cast<void*>(items + i)) CThingPointer;
    items[0].SetPItem(a); items[2].SetPItem(b);
    CThingShotDef* def = Raw<CThingShotDef>(); def->NumSubShots = 2; def->SubShotCreationTime = 1.0f; def->RemoveMainShotOnSubShotCreation = true;
    NThingShot::CTCShotDefinitionBase* shot = Raw<NThingShot::CTCShotDefinitionBase>(); SetTable(shot, table);
    shot->ParentThing = owner; shot->HitThingsList._M_start = items; shot->HitThingsList._M_finish = items + 4; shot->PShotDef.Object = def; shot->StartFrame = 100;
    // collision: early return after the empty pointers are taken out, no later steps
    shot->Update();
    CHECK(std::strcmp(g_log, "passed,move,orient,check,proper1,") == 0);
    CHECK(shot->PassedTarget && shot->HitThingsList.end() - shot->HitThingsList.begin() == 2);
    CHECK(items[0].GetPItem() == a && items[1].GetPItem() == b);
    // no collision, creation time not reached (frame 115 => 0.5 s < 1 s)
    g_collides = false; g_frame = 115; g_log[0] = 0;
    shot->Update();
    CHECK(std::strcmp(g_log, "move,orient,check,proper0,post,aware,moving,") == 0);
    CHECK(!shot->SubShotsTriggered && g_moving);
    // creation time reached: the sub-shots fire once and the shot is killed
    g_frame = 130; g_log[0] = 0;
    shot->Update();
    CHECK(std::strcmp(g_log, "move,orient,check,proper0,sub,kill,post,aware,moving,") == 0);
    CHECK(shot->SubShotsTriggered && g_killed);
    g_log[0] = 0;
    shot->Update();
    CHECK(std::strcmp(g_log, "move,orient,check,proper0,post,aware,moving,") == 0);
    // no sub-shots defined
    def->NumSubShots = 0; shot->SubShotsTriggered = false; g_log[0] = 0;
    shot->Update();
    CHECK(!shot->SubShotsTriggered);
    if (g_fails) { std::printf("007c21a0_TEST FAIL\n"); return 1; }
    std::printf("007c21a0_TEST PASS\n");
    return 0;
}
