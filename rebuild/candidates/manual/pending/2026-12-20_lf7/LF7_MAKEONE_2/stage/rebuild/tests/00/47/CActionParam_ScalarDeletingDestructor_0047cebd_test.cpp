// Behaviour test for 0x0047CEBD ??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z: the row's MakeOne builds a CActionParamSLONG(0); deleting it
// through the virtual (scalar deleting) dtor frees it.
#include <cstdio>
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#include "engine/NUISystem_CActionParamSLONG.h"
// LF7 (LF7_MAKEONE_2): the row's MakeOne is file-local now (anonymous namespace; it was the external ?MakeOne@@YAPAXXZ that 204
//   rows defined strongly), so this test builds the object with its own TU-local copy of the same construction (same header and
//   opt-ins as the row); the class's vtable and deleting destructor come from the header (pick-any COMDATs).
static void* MakeOne() { return new NUISystem::CActionParamSLONG(0); }
int main()
{
    NUISystem::CActionParamSLONG* p = static_cast<NUISystem::CActionParamSLONG*>(MakeOne());
    if (!p || p->Value != 0) { std::printf("0047cebd_TEST FAIL\n"); return 1; }
    NUISystem::CActionParam* b = p;
    delete b;
    std::printf("0047cebd_TEST PASS\n");
    return 0;
}
