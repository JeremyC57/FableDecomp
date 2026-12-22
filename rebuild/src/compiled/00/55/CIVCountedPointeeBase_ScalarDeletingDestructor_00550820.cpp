// C3DAnimationStateBase::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GC3DAnimationStateBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550820, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x01249F34, RTTI .?AVC3DAnimationStateBase@@, the only RTTI class table that points here; the spelling is in Ego_d.pdb.
//   RTTI bases: .?AVCIVCountedPointeeBase@@.
// Shape: only CIVCountedPointeeBase has a destructor body (inline, empty), so the one vftable store left is the root's, 0x012354D0; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ??_GCIVCountedPointeeBase@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The class is abstract, so a file-local class derives from it; building one makes VC7.1 emit this row's leaf. The helper is never called.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#include "engine/C3DAnimationState.h"

// Fidelity: scaffolding, not retail: the class is abstract, and only a class derived from it can be built. The name is fixed (no anonymous namespace), so its symbols do not
// depend on the compile path; the bodies are empty, so nothing stays unresolved.
class CConcreteState_00550820 : public C3DAnimationStateBase {
public:
    virtual EType GetType() const { return (EType)0; }
    virtual const C3DAnimationState& FindFirstAnimation() const { return *(const C3DAnimationState*)0; }
    virtual const C3DAnimationState& FindDominantAnimation() const { return *(const C3DAnimationState*)0; }
    virtual void Validate() { }
};
namespace {
void* MakeOne(const CConcreteState_00550820& other)
{
    return new CConcreteState_00550820(other);
}
}
