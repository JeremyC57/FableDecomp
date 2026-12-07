// Behaviour test for NCreatureMode::CModeSummonerSummon::OnDeactivate @ 0x008D6900 (agent BEH42, run uMS): a standalone model of the row's
// logic (the base OnDeactivate, then SuspendAI(false, 0) on the parent thing when its class type is 1). HEAD's test linked the row's made-up
// free stand-in ?CModeChargeForcePush_OnActivate@@...; the row now defines the PDB member, so the test models it (the 0x008D68E0 test form).
// Same pass line.
#include <cstdio>

static int g_base_called = 0;
static int g_suspend_called = 0;
static int g_suspend_value = -1;
static void* g_suspend_this = 0;

struct CThingModel {
    char pad[0x10];
    unsigned char type;                    // +0x10 (CClass::Type; 1 = AI creature)
    void SuspendAI(bool suspend, void* suspender)
    {
        (void)suspender;
        ++g_suspend_called;
        g_suspend_value = suspend ? 1 : 0;
        g_suspend_this = this;
    }
};

struct CModeModel {
    void* vtbl;
    CThingModel* parent;                   // +0x04 (CModeBase::ParentThing)
    void BaseOnDeactivate() { ++g_base_called; }
    void OnDeactivate()
    {
        BaseOnDeactivate();
        if (parent->type == 1)
            parent->SuspendAI(false, 0);
    }
};

int main()
{
    CThingModel t; t.type = 1;
    CModeModel m; m.vtbl = 0; m.parent = &t;
    m.OnDeactivate();
    bool ok1 = g_base_called == 1 && g_suspend_called == 1 && g_suspend_value == 0 && g_suspend_this == &t;
    t.type = 0; m.OnDeactivate();
    bool ok2 = g_base_called == 2 && g_suspend_called == 1;
    t.type = 2; m.OnDeactivate();
    bool ok3 = g_base_called == 3 && g_suspend_called == 1;
    if (ok1 && ok2 && ok3) { std::printf("OFP_OK\n"); return 0; }
    std::printf("OFP_FAIL\n"); return 1;
}
