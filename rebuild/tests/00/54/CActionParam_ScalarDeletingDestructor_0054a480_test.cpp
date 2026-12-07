// Behaviour test for 0x0054A480 ??_GCActionParamFloat@NUISystem@@UAEPAXI@Z: the row's MakeOne builds a CActionParamFloat(0.0f); deleting it
// through the virtual (scalar deleting) dtor frees it.
#include <cstdio>
#define FABLE_RETAIL_CACTIONPARAMFLOAT_INLINE_DTOR
#include "engine/NUISystem_CActionParamFloat.h"
void* MakeOne();
int main()
{
    NUISystem::CActionParamFloat* p = static_cast<NUISystem::CActionParamFloat*>(MakeOne());
    if (!p || p->Value != 0.0f) { std::printf("0054a480_TEST FAIL\n"); return 1; }
    NUISystem::CActionParam* b = p;
    delete b;
    std::printf("0054a480_TEST PASS\n");
    return 0;
}
