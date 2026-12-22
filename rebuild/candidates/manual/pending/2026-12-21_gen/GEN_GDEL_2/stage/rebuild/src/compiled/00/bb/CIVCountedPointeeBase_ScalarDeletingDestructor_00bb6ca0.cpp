// CEngineInternalPrimitiveWeatherMask::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCEngineInternalPrimitiveWeatherMask@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BB6CA0, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A570C, RTTI .?AVCEngineInternalPrimitiveWeatherMask@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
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
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CMatrix3x4.h"

// Row-local model (LOCAL_MODEL_CLEANUP.tsv): the class has only a flattened layout under engine/_quarantine, which cannot give a class table. The overrides are those of the
// retail vftable; the members are the Ego_r.pdb type record (0xA8 bytes).
class CEngineInternalPrimitiveWeatherMask : public CEngineInternalPrimitiveBase {
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BB6980
private:
    C3DBoundingSphere         BSphere;                     // +0x48
    C3DBoundingBox            BBox;                        // +0x58
    CMatrix3x4                InvTransform;                // +0x70
    float                     Scale;                       // +0xa0
    unsigned long             Flags;                       // +0xa4
};
FABLE_STATIC_ASSERT(sizeof(CEngineInternalPrimitiveWeatherMask) == 0xa8);

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CEngineInternalPrimitiveWeatherMask& other)
{
    return new CEngineInternalPrimitiveWeatherMask(other);
}
}
