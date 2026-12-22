// CEngineInternalPrimitiveFlareSprite::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCEngineInternalPrimitiveFlareSprite@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCE340, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A6BA4, RTTI .?AVCEngineInternalPrimitiveFlareSprite@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
//   RTTI bases: .?AVCEngineInternalPrimitiveSprite@@, .?AVCEngineInternalPrimitiveBase@@, .?AVCEnginePersistentPrimitiveBase@@, .?AVCIVCountedPointeeBase@@.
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
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_VIRTUAL_MODEL
#include "engine/CEngineInternalPrimitiveSprite.h"

// Row-local model (LOCAL_MODEL_CLEANUP.tsv): the class has no shared header yet. The overrides are those of the
// retail vftable; the members are the Ego_r.pdb type record (0x9C bytes).
class CEngineInternalPrimitiveFlareSprite : public CEngineInternalPrimitiveSprite {
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BCDFB0
private:
    float                     LightSourceRadius;           // +0x88
    float                     MinLightScale;               // +0x8c
    float                     FadeIn;                      // +0x90
    unsigned long             FlareVisibilityTestHandle;   // +0x94
    unsigned long             FlareVisibilityTestFrame;    // +0x98
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveFlareSprite) == 0x9c);

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CEngineInternalPrimitiveFlareSprite& other)
{
    return new CEngineInternalPrimitiveFlareSprite(other);
}
}
