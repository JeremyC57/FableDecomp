// Behaviour test for 005bc6d6 NInventory::CTCInventoryBase::RenderUIBackdropQuad(float): linked with the row object, the profile manager
// singleton stubbed so the forwarded alpha and the target object are observable. The member never reads `this`, so it is called on
// untyped storage of the class's size (the class has no default constructor).
#include <cstdio>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_UIBACKGROUND
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CUserProfileManager.h"
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)
static char g_mgr_storage[sizeof(CUserProfileManager)];
static int g_calls = 0; static float g_alpha = -1.0f; static CUserProfileManager* g_target = 0;
CUserProfileManager& __fastcall CUserProfileManager::Get() { return *static_cast<CUserProfileManager*>(static_cast<void*>(g_mgr_storage)); }
void CUserProfileManager::RenderUIBackground(float alpha) { ++g_calls; g_alpha = alpha; g_target = this; }
static double g_base_storage[sizeof(NInventory::CTCInventoryBase) / sizeof(double) + 1];
int main()
{
    NInventory::CTCInventoryBase* owner = static_cast<NInventory::CTCInventoryBase*>(static_cast<void*>(g_base_storage));
    CUserProfileManager* mgr = &CUserProfileManager::Get();
    owner->RenderUIBackdropQuad(0.75f);
    CHECK(g_calls == 1 && g_alpha == 0.75f && g_target == mgr);
    owner->RenderUIBackdropQuad(0.123456789f);
    CHECK(g_calls == 2 && g_alpha == 0.123456789f);
    owner->RenderUIBackdropQuad(0.0f);
    CHECK(g_calls == 3 && g_alpha == 0.0f);
    if (fails == 0) printf("005bc6d6_TEST PASS\n"); else printf("005bc6d6_TEST FAIL\n");
    return fails;
}
