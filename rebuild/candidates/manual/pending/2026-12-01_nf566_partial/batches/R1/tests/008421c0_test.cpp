// Behaviour test for 0x008421C0 CCreatureAction_GetOutOfBed::FinishAction (NF566 R1): the row now defines the PDB member
// ?FinishAction@CCreatureAction_GetOutOfBed@@UAEXXZ and tail-calls ?FinishAction@CCreatureActionBase@@UAEXXZ, so the test declares the two
// classes by those names, records the base call, and drives the row through a hand-laid object (vptr slot 3 = PerformAction, +0x62 the
// PerformedAction byte).
#include <stdio.h>
#include <string.h>

class CCreatureActionBase { public:
    virtual void FinishAction();
};
class CCreatureAction_GetOutOfBed { public:
    virtual void FinishAction();
};

static int g_virt = 0;
static int g_base = 0;
void CCreatureActionBase::FinishAction() { g_base++; }

static void __fastcall my_perform(void* self, void*) { g_virt++; }
static void* g_vtbl[4] = { 0, 0, 0, (void*)my_perform };

int main() {
    static unsigned char raw[0xa8];
    memset(raw, 0, sizeof(raw));
    *(void***)raw = g_vtbl;
    CCreatureAction_GetOutOfBed* obj = (CCreatureAction_GetOutOfBed*)raw;

    raw[0x62] = 0;
    obj->CCreatureAction_GetOutOfBed::FinishAction();
    if (g_virt != 1 || g_base != 1) { printf("FAIL a\n"); return 1; }

    raw[0x62] = 1;
    obj->CCreatureAction_GetOutOfBed::FinishAction();
    if (g_virt != 1 || g_base != 2) { printf("FAIL b\n"); return 1; }

    printf("OK_008421c0\n");
    return 0;
}
