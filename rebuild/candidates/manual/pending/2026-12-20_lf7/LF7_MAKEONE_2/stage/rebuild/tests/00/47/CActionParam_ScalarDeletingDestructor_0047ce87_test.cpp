// Behaviour test for 0x0047CE87 ??_GCActionParamState@NUISystem@@UAEPAXI@Z: the row's MakeOne builds a CActionParamState(0); deleting it
// through the virtual (scalar deleting) dtor frees it.
#include <cstdio>
#define FABLE_RETAIL_CACTIONPARAMSTATE
#define FABLE_RETAIL_CACTIONPARAMSTATE_INLINE_DTOR
#include "engine/NUISystem_CActionParamState.h"
// LF7 (LF7_MAKEONE_2): the row's MakeOne is file-local now (anonymous namespace; it was the external ?MakeOne@@YAPAXXZ that 204
//   rows defined strongly), so this test builds the object with its own TU-local copy of the same construction (same header and
//   opt-ins as the row); the class's vtable and deleting destructor come from the header (pick-any COMDATs).
static void* MakeOne() { return new NUISystem::CActionParamState(0); }
int main()
{
    NUISystem::CActionParamState* p = static_cast<NUISystem::CActionParamState*>(MakeOne());
    if (!p || p->State != 0) { std::printf("0047ce87_TEST FAIL\n"); return 1; }
    NUISystem::CActionParam* b = p;
    delete b;
    std::printf("0047ce87_TEST PASS\n");
    return 0;
}
