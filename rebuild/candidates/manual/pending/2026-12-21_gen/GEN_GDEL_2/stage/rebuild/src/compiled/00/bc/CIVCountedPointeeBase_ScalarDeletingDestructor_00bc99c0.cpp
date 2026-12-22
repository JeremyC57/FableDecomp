// CEngineInternalPrimitiveLine::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCEngineInternalPrimitiveLine@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC99C0, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A68F4, RTTI .?AVCEngineInternalPrimitiveLine@@, the only RTTI class table that points here; the spelling is in Ego_d.pdb.
//   RTTI bases: .?AVCEngineInternalPrimitiveBase@@, .?AVCEnginePersistentPrimitiveBase@@, .?AVCIVCountedPointeeBase@@.
// Shape: only CIVCountedPointeeBase has a destructor body (inline, empty), so the one vftable store left is the root's, 0x012354D0; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_2): the self was ??_GCIVCountedPointeeBase@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes under the class itself; the opt-in FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29 makes the two primitive bases' destructors inline, as
//   this row proves. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; it is never called.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CEngineRenderEnums.h"

// Row-local model (LOCAL_MODEL_CLEANUP.tsv): the class has no shared header yet. The overrides are those of the
// retail vftable; the members are the Ego_r.pdb type record (0x7C bytes).
class CEngineInternalPrimitiveLine : public CEngineInternalPrimitiveBase {
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BC7F70
    virtual bool GetWorldPosition(C3DVector&);   // slot 15 0x00BC7D40
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);   // slot 18 0x00BC7DB0
private:
    C3DVector                 Start;                       // +0x48
    C3DVector                 End;                         // +0x54
    CRGBColour                Colour;                      // +0x60
    float                     Width;                       // +0x64
    unsigned long             BankIndex;                   // +0x68
    unsigned long             Frame;                       // +0x6c
    EEnginePrimitiveBlendMode BlendMode;                   // +0x70
    EEnginePrimitiveBlendOp   BlendOp;                     // +0x74
    bool                      UseZBuffer;                  // +0x78
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveLine) == 0x7c);

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CEngineInternalPrimitiveLine& other)
{
    return new CEngineInternalPrimitiveLine(other);
}
}
