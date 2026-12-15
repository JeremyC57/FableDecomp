// Behaviour test for 0x0069EEB0 CTCParamsBase::~CTCParamsBase(): the compiler-generated destructor runs only the base chain, once, on the
// same object (retail: `jmp ~CBaseClassNonCopyable`). Self-contained: the base members are defined here to record the calls.
#include "fable_compiler.h"
#include "engine/CTCParamsPhysicsBase.h"
#include <cstdio>
static int g_base_dtors = 0; static const void* g_this = 0;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_base_dtors; g_this = this; }
int main()
{
    const void* where = 0;
    {
        CTCParamsBase params;
        where = &params;
    }
    if (g_base_dtors != 1 || g_this != where) { std::printf("0069eeb0_TEST FAIL\n"); return 1; }
    std::printf("0069eeb0_TEST PASS\n");
    return 0;
}
