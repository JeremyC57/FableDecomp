// CLocalDetailPrimitiveBase::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor
// Leaf: ??_GCLocalDetailPrimitiveBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDF720, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A7DB0, RTTI .?AVCLocalDetailPrimitiveBase@@, the only RTTI class table that points here; the spelling is in FableWin.pdb (Ego_d.pdb has the ??_E alias).
//   RTTI bases: .?AVCMovableResource@@.
// Shape: the one vftable store left is the root's, 0x0129B860; then the flag test and operator delete 0x00BFE9BC. FableWin.pdb marks ~CLocalDetailPrimitiveBase as written; it has no
//   out-of-line copy here, and an empty inline body gives the same bytes as the shared class, which declares none.
// Naming (2026-12-22, kit B_DELDTOR_1): the self was ??_GCMovableResource@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes, the form of the landed 0x00BE8D90. The class is abstract, so a file-local class derives from it; building one makes VC7.1 emit this row's leaf.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_RELOCATE_SLOTS
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"

// Fidelity: scaffolding, not retail: only a class derived from the abstract one can be built. The name is fixed (no anonymous namespace), so its symbols do not
// depend on the compile path; the bodies are empty, so nothing stays unresolved.
class CConcretePrimitive_00bdf720 : public CLocalDetailPrimitiveBase {
public:
    virtual void AddObjectsToPrimitiveRenderer() { }
    virtual bool Load(CDataInputStream&) { return false; }
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const { return (LOCAL_DETAIL_PRIMITIVE_TYPE)0; }
};
namespace {
void* MakeOne()
{
    return new CConcretePrimitive_00bdf720;
}
}
