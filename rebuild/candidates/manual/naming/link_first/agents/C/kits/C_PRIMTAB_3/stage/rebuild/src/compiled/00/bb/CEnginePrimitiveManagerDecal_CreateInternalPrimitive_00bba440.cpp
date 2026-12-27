// CEnginePrimitiveManagerDecal::CreateInternalPrimitive(EEnginePrimitiveType type) -- only for the decal type (0x28): allocate and construct a decal primitive (0x94 bytes: base type 0x28, flags 0x4000); null otherwise or when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBA440, length 64 bytes.
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00 (0x28, 0x4000). Vtable 0x012A5AE4 =
// CEngineInternalPrimitiveDecal (rtti-vtables.tsv). Shape: the type test `cmp [esp+4],28h ; je` comes before `push esi` (its early `xor eax,eax ; ret 4`), the
// inlined decal constructor is the base constructor plus the vtable store; `this` is unused.
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerDecal@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerDecal); the local model
//   declares it public virtual, taking EEnginePrimitiveType (MS forward enum, as engine/CEnginePrimitive.h); the model has no data members, so nothing moves.
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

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
#include "engine/CEngineInternalPrimitiveDecal.h"

enum EEnginePrimitiveType;                         // MS forward enum (int-sized)
class CEnginePrimitiveManagerDecal { public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerDecal::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type != 0x28)
        return 0;
    return new CEngineInternalPrimitiveDecal;
}