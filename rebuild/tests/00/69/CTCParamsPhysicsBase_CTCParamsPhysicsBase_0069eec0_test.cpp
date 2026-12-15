// Behaviour test for 0x0069EEC0 CTCParamsPhysicsBase::~CTCParamsPhysicsBase(): the compiler-generated destructor (C3DVector and
// CRightHandedSet have none) runs only the base chain, once, on the same object (retail: `jmp ~CBaseClassNonCopyable`). Self-contained:
// the base members and the params constructor are defined here.
#include "fable_compiler.h"
#include "engine/CTCParamsPhysicsBase.h"
#include <cstdio>
static int g_base_dtors = 0; static const void* g_this = 0;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_base_dtors; g_this = this; }
CTCParamsPhysicsBase::CTCParamsPhysicsBase(const C3DVector& position, const CRightHandedSet& rhs) : Position(position), Rhs(rhs) { }
int main()
{
    const void* where = 0;
    {
        CTCParamsPhysicsBase params(C3DVector(1.0f, 2.0f, 3.0f), CRightHandedSet());
        where = &params;
        if (params.Position.X != 1.0f || params.Position.Z != 3.0f) { std::printf("0069eec0_TEST FAIL ctor\n"); return 1; }
    }
    if (g_base_dtors != 1 || g_this != where) { std::printf("0069eec0_TEST FAIL\n"); return 1; }
    std::printf("0069eec0_TEST PASS\n");
    return 0;
}
