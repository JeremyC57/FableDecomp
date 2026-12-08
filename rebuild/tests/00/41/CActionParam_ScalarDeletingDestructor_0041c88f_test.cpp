// Behaviour test for 0x0041C88F ??_GCActionParam@NUISystem@@UAEPAXI@Z: the row's MakeOne builds a CActionParam (type NONE); deleting it
// through the virtual (scalar deleting) dtor frees it.
#include <cstdio>
#include "engine/NUISystem_CComponent.h"
void* MakeOne();
int main()
{
    NUISystem::CActionParam* p = static_cast<NUISystem::CActionParam*>(MakeOne());
    if (!p || p->ActionParamType != NUISystem::UI_ACTION_PARAM_TYPE_NONE) { std::printf("0041c88f_TEST FAIL\n"); return 1; }
    delete p;
    std::printf("0041c88f_TEST PASS\n");
    return 0;
}
