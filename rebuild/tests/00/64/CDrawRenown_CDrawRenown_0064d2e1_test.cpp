// Behaviour test for 0x0064D2E1 NPlayerGui::CDrawRenown::CDrawRenown (P4A_VFT1): links the row object. CDrawBase's constructor, its two virtuals and
// this class's ClearPrimitivesIfNecessary are defined here; the object is built in static storage (no destructor runs). Checks: both
// references reach CDrawBase's constructor by address, the vptr is the class's own (not CDrawBase's), and slot 0 / slot 1 call
// CDrawRenown::ClearPrimitivesIfNecessary / CDrawBase::ClearPrimitives.
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#include "engine/NPlayerGui_CDrawBase.h"
#include <stdio.h>
#include <new>
namespace NPlayerGui {
class CDrawRenown : public CDrawBase {
public:
    CDrawRenown(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);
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
void NPlayerGui::CDrawRenown::ClearPrimitivesIfNecessary() { g_slot = 3; }
static __declspec(noinline) NPlayerGui::CDrawBase* AsBase(void* p) { return (NPlayerGui::CDrawBase*)(NPlayerGui::CDrawRenown*)p; }
static double g_obj[(sizeof(NPlayerGui::CDrawRenown) + 7) / 8];
static char g_guiStore[16]; static double g_illStore[4];
int main(void)
{
    CPlayerGui& gui = *(CPlayerGui*)g_guiStore;
    std::vector<NPlayerGui::CDrawBase*>& ill = *(std::vector<NPlayerGui::CDrawBase*>*)g_illStore;
    NPlayerGui::CDrawRenown* p = new (g_obj) NPlayerGui::CDrawRenown(gui, ill);
    int ok = ((void*)p == (void*)g_obj) && g_gui == (const void*)g_guiStore && g_ill == (const void*)g_illStore;
    ok = ok && *(const void* const*)g_obj != g_baseVptr;
    NPlayerGui::CDrawBase* b = AsBase(g_obj);
    b->ClearPrimitivesIfNecessary(); ok = ok && g_slot == 3;
    b->ClearPrimitives(); ok = ok && g_slot == 2;
    if (ok) { printf("0064d2e1_TEST PASS\n"); return 0; }
    printf("0064d2e1_TEST FAIL\n");
    return 1;
}
