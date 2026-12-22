// CEngineInternalPrimitiveDecal::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCEngineInternalPrimitiveDecal@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BBBB80, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A5AE4, RTTI .?AVCEngineInternalPrimitiveDecal@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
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
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CRightHandedSet.h"
#include "engine/CEngineRenderEnums.h"

// Row-local model (LOCAL_MODEL_CLEANUP.tsv): the class has only a flattened layout under engine/_quarantine, which cannot give a class table. The overrides are those of the
// retail vftable; the members are the Ego_r.pdb type record (0x94 bytes).
class CEngineInternalPrimitiveDecal : public CEngineInternalPrimitiveBase {
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BBA290
    virtual bool GetWorldPosition(C3DVector&);   // slot 15 0x00BBBB40
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);   // slot 18 0x00BBA3E0
    virtual unsigned long GetRenderLayerMask() const;   // slot 28 0x00BBA330
private:
    bool                      LandscapeOnlyDecal;          // +0x48
    long                      DecalIndex;                  // +0x4c
    long                      DecalFrame;                  // +0x50
    C3DVector                 WorldPos;                    // +0x54
    C2DVector                 Size;                        // +0x60
    CRGBColour                Colour;                      // +0x68
    CRightHandedSet           RHSet;                       // +0x6c
    EEnginePrimitiveBlendMode BlendMode;                   // +0x84
    EEnginePrimitiveBlendOp   BlendOp;                     // +0x88
    bool                      Lit;                         // +0x8c
    float                     StencilCubeHeight;           // +0x90
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveDecal) == 0x94);

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CEngineInternalPrimitiveDecal& other)
{
    return new CEngineInternalPrimitiveDecal(other);
}
}
