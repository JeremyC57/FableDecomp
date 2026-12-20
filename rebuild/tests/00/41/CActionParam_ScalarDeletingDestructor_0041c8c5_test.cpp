// Behaviour test for 0x0041C8C5 ??_GCActionParamULONG@NUISystem@@UAEPAXI@Z: the row's MakeOne builds a CActionParamULONG(0); deleting it
// through the virtual (scalar deleting) dtor frees it.
#include <cstdio>
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR
#include "engine/NUISystem_CActionParamULONG.h"
// LF7 (LF7_MAKEONE_2): the row's MakeOne is file-local now (anonymous namespace; it was the external ?MakeOne@@YAPAXXZ that 204
//   rows defined strongly), so this test builds the object with its own TU-local copy of the same construction (same header and
//   opt-ins as the row); the class's vtable and deleting destructor come from the header (pick-any COMDATs).
static void* MakeOne() { return new NUISystem::CActionParamULONG(0); }
int main()
{
    NUISystem::CActionParamULONG* p = static_cast<NUISystem::CActionParamULONG*>(MakeOne());
    if (!p || p->Value != 0) { std::printf("0041c8c5_TEST FAIL\n"); return 1; }
    NUISystem::CActionParam* b = p;
    delete b;
    std::printf("0041c8c5_TEST PASS\n");
    return 0;
}
