// CEnginePrimitiveManagerWeatherMask::CreateInternalPrimitive(EEnginePrimitiveType type) -- only for type 0x1f: allocate and construct a weathermask primitive (0xa8 bytes: base type 0x1f, flags 0x200000, the words at +0x48..+0x54 cleared); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB6A50.
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00 (0x1f, 0x200000). Vtable 0x012A570C =
// CEngineInternalPrimitiveWeatherMask (rtti-vtables.tsv). Shape: the type test `cmp [esp+4],0x1f ; je` precedes `push esi` (an early `xor eax,eax ; ret 4`); the zero register edi clears the words after the base constructor; `this` is unused.
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerWeatherMask@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerWeatherMask); the local model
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
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#include "engine/CEngineInternalPrimitiveWeatherMask.h"

enum EEnginePrimitiveType;                         // MS forward enum (int-sized)
class CEnginePrimitiveManagerWeatherMask { public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerWeatherMask::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type != 0x1f)
        return 0;
    return new CEngineInternalPrimitiveWeatherMask;
}