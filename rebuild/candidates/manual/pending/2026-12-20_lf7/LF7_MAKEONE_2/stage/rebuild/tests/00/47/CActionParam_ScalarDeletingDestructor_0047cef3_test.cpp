// Behaviour test for 0x0047CEF3 ??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z: the row's MakeOne builds a CActionParamEBOOL(false); deleting it
// through the virtual (scalar deleting) dtor frees it.
#include <cstdio>
#define FABLE_RETAIL_CACTIONPARAMEBOOL
#define FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR
#include "engine/NUISystem_CActionParamEBOOL.h"
// LF7 (LF7_MAKEONE_2): the row's MakeOne is file-local now (anonymous namespace; it was the external ?MakeOne@@YAPAXXZ that 204
//   rows defined strongly), so this test builds the object with its own TU-local copy of the same construction (same header and
//   opt-ins as the row); the class's vtable and deleting destructor come from the header (pick-any COMDATs).
static void* MakeOne() { return new NUISystem::CActionParamEBOOL(false); }
int main()
{
    NUISystem::CActionParamEBOOL* p = static_cast<NUISystem::CActionParamEBOOL*>(MakeOne());
    if (!p || p->Value != false) { std::printf("0047cef3_TEST FAIL\n"); return 1; }
    NUISystem::CActionParam* b = p;
    delete b;
    std::printf("0047cef3_TEST PASS\n");
    return 0;
}
