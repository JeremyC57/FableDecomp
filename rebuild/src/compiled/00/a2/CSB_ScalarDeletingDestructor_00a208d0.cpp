// CSBConstraint::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCSBConstraint@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A208D0, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0129CC64, RTTI .?AVCSBConstraint@@, the only RTTI class table that points here; the spelling is in Ego_d.pdb.
//   RTTI bases: .?AVCSBInput@@, .?AVCSB@@.
// Shape: only CSB has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0129CC1C; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ??_GCSB@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The class is abstract, so a file-local class derives from it; building one makes VC7.1 emit this row's leaf. The helper is never called.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#include "engine/CSBConstraint.h"

// Fidelity: scaffolding, not retail: the class is abstract, and only a class derived from it can be built. The name is fixed (no anonymous namespace), so its symbols do not
// depend on the compile path; the bodies are empty, so nothing stays unresolved.
class CConcrete_00a208d0 : public CSBConstraint {
public:
    virtual bool Process(const CSteeringAgent* agent) { return false; }
    virtual ESB_TYPE GetType() { return ESB_AGENTS; }
};
namespace {
void* MakeOne()
{
    return new CConcrete_00a208d0;
}
}
