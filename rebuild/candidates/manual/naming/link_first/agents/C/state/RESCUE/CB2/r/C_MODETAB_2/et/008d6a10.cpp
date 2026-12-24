#include <cstdio>

struct CModeDragonRearUp;

struct ParentThingModel {
    char pad[0x10];
    unsigned char ThingType;   // +0x10
    void SuspendAI(int a, CModeDragonRearUp* self);
};

struct CModeDragonRearUp {
    void* vfptr;
    ParentThingModel* ParentThing;
    void OnDeactivate();
};

static int g_helper_called = 0;
static int g_base_called = 0;

void ParentThingModel::SuspendAI(int a, CModeDragonRearUp* self)
{
    (void)a; (void)self;
    g_helper_called++;
}

void __fastcall CModeStandBase_OnDeactivate(CModeDragonRearUp* self)
{
    (void)self;
    g_base_called++;
}

void CModeDragonRearUp::OnDeactivate()
{
    ParentThingModel* s = this->ParentThing;
    if (s->ThingType == 1)
        s->SuspendAI(0, this);
    CModeStandBase_OnDeactivate(this);
}

int main()
{
    ParentThingModel s1; s1.ThingType = 1;
    ParentThingModel s0; s0.ThingType = 0;

    CModeDragonRearUp a; a.ParentThing = &s1;
    CModeDragonRearUp b; b.ParentThing = &s0;

    g_helper_called = 0; g_base_called = 0;
    a.OnDeactivate();
    bool ok1 = (g_helper_called == 1 && g_base_called == 1);

    g_helper_called = 0; g_base_called = 0;
    b.OnDeactivate();
    bool ok2 = (g_helper_called == 0 && g_base_called == 1);

    if (ok1 && ok2) { printf("REARUP_DEACT_OK\n"); return 0; }
    printf("FAIL h=%d b=%d\n", g_helper_called, g_base_called);
    return 1;
}