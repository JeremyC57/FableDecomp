// Behaviour test for 0x007EDCD0 CTCCarriedActionUseFish::OnActionUseInHand: runs the row's own function. At a wall mount a live user gets the wall mount action, a dead one nothing;
// elsewhere the holder puts the fish away.
#include <cstdio>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
class CThing; class CThingCreatureBase;
static int g_order = 0;
class CCreatureActionBase { public: virtual ~CCreatureActionBase(); unsigned char body[0xa4]; };
static int g_actionDtors = 0;
CCreatureActionBase::~CCreatureActionBase() { ++g_actionDtors; }
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
static int g_pointerDtors = 0;
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_pointerDtors; }
class CCreatureAction_UseWallMount { public: CCreatureAction_UseWallMount(CThingCreatureBase& creature, CThing& object); unsigned char body[0xb0]; };
static int g_mounts = 0; static void* g_action = 0; static void* g_creature = 0; static void* g_object = 0;
CCreatureAction_UseWallMount::CCreatureAction_UseWallMount(CThingCreatureBase& creature, CThing& object) { ++g_mounts; g_action = this; g_creature = &creature; g_object = &object; }
class CThingCreatureBase { public: bool SetCurrentAction(const CCreatureActionBase& action); };
static int g_set = 0; static void* g_setOn = 0; static const void* g_setAction = 0;
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action) { ++g_set; g_setOn = this; g_setAction = &action; return true; }
static unsigned char g_user[0x98], g_holder[0x98]; static unsigned char g_component[0x20];
class CCreatureAction_SheatheItemToInventory { public: CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, CCreatureActionBase* next, long ticks);
    virtual ~CCreatureAction_SheatheItemToInventory(); unsigned char body[0xac]; };
static int g_sheathes = 0, g_sheatheDtors = 0; static void* g_next = 0; static long g_ticks = 0;
CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, CCreatureActionBase* next, long ticks)
{ ++g_sheathes; g_action = this; g_creature = &creature; g_next = next; g_ticks = ticks; }
CCreatureAction_SheatheItemToInventory::~CCreatureAction_SheatheItemToInventory() { ++g_sheatheDtors; }
static bool g_aimed = false; static const void* g_asked = 0;
class CTCCarriedActionUseFish { protected: bool IsWallMountTargeted(const CThing& user) const; public: virtual void OnActionUseInHand(CThing& user); };
bool CTCCarriedActionUseFish::IsWallMountTargeted(const CThing& user) const { g_asked = &user; return g_aimed; }
static void Run(void* user) { ((CTCCarriedActionUseFish*)g_component)->CTCCarriedActionUseFish::OnActionUseInHand(*(CThing*)user); }
int main()
{
    *(void**)(g_component + 4) = g_holder;
    Run(g_user);                                                    // not at a wall mount
    CHECK(g_asked == g_user && g_sheathes == 1 && g_creature == g_holder && g_next == 0 && g_ticks == 100 && g_mounts == 0);
    CHECK(g_set == 1 && g_setOn == g_holder && g_setAction == g_action && g_sheatheDtors == 1);
    g_aimed = true; Run(g_user);                                    // a live user at a wall mount
    CHECK(g_mounts == 1 && g_creature == g_user && g_object == g_holder && g_set == 2 && g_setOn == g_user && g_setAction == g_action);
    CHECK(g_pointerDtors == 1 && g_actionDtors == 1 && g_sheathes == 1);
    g_user[0x91] = 1; Run(g_user);                                  // a dead user
    CHECK(g_mounts == 1 && g_set == 2 && g_sheathes == 1);
    Run(0);
    CHECK(g_mounts == 1 && g_set == 2 && g_sheathes == 1);
    std::printf(g_failed ? "007edcd0_TEST FAIL\n" : "007edcd0_TEST PASS\n");
    return g_failed;
}
