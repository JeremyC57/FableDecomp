// Behaviour test for 0x0041C88F ??_GCActionParam@NUISystem@@UAEPAXI@Z: the row's MakeOne builds a CActionParam (type NONE); deleting it
// through the virtual (scalar deleting) dtor frees it.
#include <cstdio>
#include "engine/NUISystem_CComponent.h"
// LF7 (LF7_MAKEONE_2): the row's MakeOne is file-local now (anonymous namespace; it was the external ?MakeOne@@YAPAXXZ that 204
//   rows defined strongly), so this test builds the object with its own TU-local copy of the same construction (same header and
//   opt-ins as the row); the class's vtable and deleting destructor come from the header (pick-any COMDATs).
static void* MakeOne() { return new NUISystem::CActionParam; }
int main()
{
    NUISystem::CActionParam* p = static_cast<NUISystem::CActionParam*>(MakeOne());
    if (!p || p->ActionParamType != NUISystem::UI_ACTION_PARAM_TYPE_NONE) { std::printf("0041c88f_TEST FAIL\n"); return 1; }
    delete p;
    std::printf("0041c88f_TEST PASS\n");
    return 0;
}
