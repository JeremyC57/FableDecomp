// CLandscapeBackgroundSubNodeBase::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCLandscapeBackgroundSubNodeBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE8D90, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A8014, RTTI .?AVCLandscapeBackgroundSubNodeBase@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
//   RTTI bases: .?AVCMovableResource@@.
// Shape: only CMovableResource has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0129B860; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_2): the self was ??_GCMovableResource@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The class is abstract, so a file-local class derives from it; building one makes VC7.1 emit this row's leaf. The helper is never called.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#include "engine/CLandscapeBackgroundSubNodeBase.h"

// Fidelity: scaffolding, not retail: the class is abstract, and only a class derived from it can be built. The name is fixed (no anonymous namespace), so its symbols do not
// depend on the compile path; the bodies are empty, so nothing stays unresolved.
class CConcreteSubNode_00be8d90 : public CLandscapeBackgroundSubNodeBase {
public:
    virtual void RelocateData(long, void*, void*, long) { }
    virtual bool IsPatch() { return false; }
};
namespace {
void* MakeOne()
{
    return new CConcreteSubNode_00be8d90;
}
}
