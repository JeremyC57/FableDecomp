// CEnginePrimitiveGroupManager::CreateInternalPrimitive(EEnginePrimitiveType) -- allocate and construct a group primitive (0x60 bytes: base type 1, flags 0, two cleared words, the empty handle vector, cleared primitive flags, post-render enabled); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC64F0, length 80 bytes.
// Callees: operator new @ 0x00BFEA1A (non-throwing: `cmp esi,edi ; je` on the zero register), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00
// (type 1, flags 0). Vtable 0x012A66E4 = CEngineInternalPrimitiveGroup (rtti-vtables.tsv). Shape: the inlined group constructor zeroes +0x48 and +0x4c, stores the
// vtable, zeroes the handle vector (+0x50..+0x58) and the flags (+0x5c) from edi, and ORs bit 3 into the byte at +0x34; the argument is unused.
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveGroupManager@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveGroupManager); the local model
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
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_CTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETPOSTRENDERENABLE
#include "engine/CEngineInternalPrimitiveGroup.h"

enum EEnginePrimitiveType;                         // MS forward enum (int-sized)
class CEnginePrimitiveGroupManager { public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};

CEngineInternalPrimitiveBase* CEnginePrimitiveGroupManager::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    return new CEngineInternalPrimitiveGroup;
}