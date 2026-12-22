// CEnginePersistentPrimitiveBase::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8FFE0, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A3D60, RTTI .?AVCEnginePersistentPrimitiveBase@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
//   RTTI bases: .?AVCIVCountedPointeeBase@@.
// Shape: only CIVCountedPointeeBase has a destructor body (inline, empty), so the one vftable store left is the root's, 0x012354D0; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_2): the self was ??_GCIVCountedPointeeBase@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes; the opt-in FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29 makes the primitive bases' destructors inline, as this row proves.
//   The class is abstract, so a file-local class derives from it; building one makes VC7.1 emit this row's leaf. The helper is never called.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CEnginePersistentPrimitiveBase.h"

// Fidelity: scaffolding, not retail: the class is abstract, and only a class derived from it can be built. The name is fixed (no anonymous namespace), so its symbols do not
// depend on the compile path; the bodies are empty, so nothing stays unresolved.
class CConcretePrimitive_00b8ffe0 : public CEnginePersistentPrimitiveBase {
public:
    virtual void CollectStats(std::map<unsigned long, unsigned long, std::less<unsigned long>,
        std::allocator<std::pair<const unsigned long, unsigned long> > >&, EEnginePrimitiveStatIndex, unsigned long) const { }
};
namespace {
void* MakeOne(const CConcretePrimitive_00b8ffe0& other)
{
    return new CConcretePrimitive_00b8ffe0(other);
}
}
