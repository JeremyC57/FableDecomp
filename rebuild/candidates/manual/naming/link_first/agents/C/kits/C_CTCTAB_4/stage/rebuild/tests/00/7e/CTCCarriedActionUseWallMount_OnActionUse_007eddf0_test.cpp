// Behaviour test for 0x007EDDF0 CTCCarriedActionUseWallMount::OnActionUse: runs the row's own function. A live user gets the wall mount action; otherwise the holder's inventory item, if it has one,
// goes back into the inventory.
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
class CTCActionUseBase { public: virtual void OnActionUse(CThing& user); };
static int g_baseUses = 0; static void* g_baseUser = 0;
void CTCActionUseBase::OnActionUse(CThing& user) { ++g_baseUses; g_baseUser = &user; }
class CTCInventoryItem { public: void ReturnToInventory(); };
static int g_returned = 0; static void* g_item = 0;
void CTCInventoryItem::ReturnToInventory() { ++g_returned; g_item = this; }
class CTCCarriedActionUseWallMount { public: virtual void OnActionUse(CThing& user); };
static void Run(void* user) { ((CTCCarriedActionUseWallMount*)g_component)->CTCCarriedActionUseWallMount::OnActionUse(*(CThing*)user); }
int main()
{
    static long item[8]; struct { long type; void* component; } entries[3] = { { 3, 0 }, { 0x1a, item }, { 0x33, 0 } };
    *(void**)(g_component + 4) = g_holder;
    Run(g_user);                                                    // a live user
    CHECK(g_baseUses == 1 && g_baseUser == g_user && g_mounts == 1 && g_creature == g_user && g_object == g_holder);
    CHECK(g_set == 1 && g_setOn == g_user && g_setAction == g_action && g_pointerDtors == 1 && g_actionDtors == 1 && g_returned == 0);
    g_user[0x91] = 1; Run(g_user);                                  // a dead user, the holder is no inventory item
    CHECK(g_baseUses == 2 && g_set == 1 && g_returned == 0);
    *(unsigned long*)(g_holder + 0x20) = 1UL << 0x1a; *(void**)(g_holder + 0x44) = entries; *(void**)(g_holder + 0x48) = entries + 3;
    Run(g_user);
    CHECK(g_set == 1 && g_returned == 1 && g_item == item);
    Run(0);
    CHECK(g_baseUses == 4 && g_set == 1 && g_returned == 2);
    std::printf(g_failed ? "007eddf0_TEST FAIL\n" : "007eddf0_TEST PASS\n");
    return g_failed;
}
