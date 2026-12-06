// Standalone behaviour test for CThingCreatureBase::GetCombatManager @ 0x00661ed0 (agent BEH30 port): links the row's
// ?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ against a stub ?GetWorld@CThing@@IAEAAVCWorld@@XZ whose world holds the
// combat manager pointer at +0x4c (CWorld::PThingCombatManager_ptr), and checks the reference returned and the `this` passed through.
#include <stdio.h>

class CWorld;
class CCombatManager;
class CThing {
protected:
    CWorld& GetWorld();
};
class CThingCreatureBase : public CThing {
public:
    CCombatManager& GetCombatManager();
};

static unsigned char g_world[0x50 + 4];
static void* g_this;
static int g_calls;

CWorld& CThing::GetWorld()
{
    ++g_calls;
    g_this = this;
    return *(CWorld*)g_world;
}

int main(void)
{
    static unsigned char thing[0x200];
    CCombatManager* sentinel = (CCombatManager*)0xDEADBEEF;
    *(CCombatManager**)(g_world + 0x4c) = sentinel;
    CCombatManager& got = ((CThingCreatureBase*)thing)->GetCombatManager();
    if (&got == sentinel && g_this == (void*)thing && g_calls == 1)
        printf("CTHINGCREATUREBASE_00661ed0_TEST PASS\n");
    else
        printf("CTHINGCREATUREBASE_00661ed0_TEST FAIL got=%p want=%p calls=%d\n", (void*)&got, (void*)sentinel, g_calls);
    return 0;
}
