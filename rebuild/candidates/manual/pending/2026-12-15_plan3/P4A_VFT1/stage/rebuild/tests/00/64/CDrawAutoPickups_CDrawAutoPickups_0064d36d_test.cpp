// Behaviour test for 0x0064D36D NPlayerGui::CDrawAutoPickups::CDrawAutoPickups (P4A_VFT1): links the row object. CDrawBase's constructor, its two virtuals and
// this class's ClearPrimitivesIfNecessary are defined here; the object is built in static storage (no destructor runs). Checks: both
// references reach CDrawBase's constructor by address, the vptr is the class's own (not CDrawBase's), and slot 0 / slot 1 call
// CDrawAutoPickups::ClearPrimitivesIfNecessary / CDrawBase::ClearPrimitives.
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#include "engine/NPlayerGui_CDrawBase.h"
#include <stdio.h>
#include <new>
namespace NPlayerGui {
class CDrawAutoPickups : public CDrawBase {
public:
    CDrawAutoPickups(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);
    virtual void ClearPrimitivesIfNecessary();
};
}
static const void* g_gui = 0; static const void* g_ill = 0; static int g_slot = 0; static const void* g_baseVptr = 0;
NPlayerGui::CDrawBase::CDrawBase(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
{
    g_gui = &playerGui; g_ill = &illustrators; g_baseVptr = *(const void* const*)this;
}
void NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary() { g_slot = 1; }
void NPlayerGui::CDrawBase::ClearPrimitives() { g_slot = 2; }
void NPlayerGui::CDrawAutoPickups::ClearPrimitivesIfNecessary() { g_slot = 3; }
static __declspec(noinline) NPlayerGui::CDrawBase* AsBase(void* p) { return (NPlayerGui::CDrawBase*)(NPlayerGui::CDrawAutoPickups*)p; }
static double g_obj[(sizeof(NPlayerGui::CDrawAutoPickups) + 7) / 8];
static char g_guiStore[16]; static double g_illStore[4];
int main(void)
{
    CPlayerGui& gui = *(CPlayerGui*)g_guiStore;
    std::vector<NPlayerGui::CDrawBase*>& ill = *(std::vector<NPlayerGui::CDrawBase*>*)g_illStore;
    NPlayerGui::CDrawAutoPickups* p = new (g_obj) NPlayerGui::CDrawAutoPickups(gui, ill);
    int ok = ((void*)p == (void*)g_obj) && g_gui == (const void*)g_guiStore && g_ill == (const void*)g_illStore;
    ok = ok && *(const void* const*)g_obj != g_baseVptr;
    NPlayerGui::CDrawBase* b = AsBase(g_obj);
    b->ClearPrimitivesIfNecessary(); ok = ok && g_slot == 3;
    b->ClearPrimitives(); ok = ok && g_slot == 2;
    if (ok) { printf("0064d36d_TEST PASS\n"); return 0; }
    printf("0064d36d_TEST FAIL\n");
    return 1;
}
