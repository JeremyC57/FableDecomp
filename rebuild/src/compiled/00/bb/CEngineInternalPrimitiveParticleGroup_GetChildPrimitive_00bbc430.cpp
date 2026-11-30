// CEngineInternalPrimitiveParticleGroup::GetChildPrimitive(unsigned long id) -- the primitive behind child id `id`: the id indexes
//   PrimitiveIDToIterator (+0x4C); a valid entry's list iterator reaches the handle, whose counted Data is the primitive; null when out of
//   range or free
// Leaf: ?GetChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEPAVCEnginePersistentPrimitiveBase@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBC430, length 44 bytes (48 with padding), vtable 0x012A59D4 slot 12, `ret 4`.
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEngineInternalPrimitiveParticleGroup.h (declaration line 82, virtual,
//   opt-in _RTTI_SLOTS; the typed retail members: PrimitiveIDToIterator CArray<CPrimitiveIterator> +0x4C, CPrimitiveIterator Valid +0 /
//   Iterator +4); Ego_r.pdb / FableWin.pdb ?GetChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEPAVCEnginePersistentPrimitiveBase@@K@Z.
//   Second check: Ego_r's twin 0x00A71990 has the same range test, flag test and two loads (its array 8 bytes higher, +0x54); FableWin's
//   0x02EA4810 calls the inline HasChildPrimitive / GetChildPrimitiveHandle / GFGetPrimitiveFromHandle in that order. Was the row-local
//   non-virtual ?GetChildPrimitive@CEngineInternalPrimitiveParticleGroup@@QAEPAVCEngineInternalPrimitiveBase@@K@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_DECLS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_SLOTS
#include "engine/CEngineInternalPrimitiveParticleGroup.h"

CEnginePersistentPrimitiveBase* CEngineInternalPrimitiveParticleGroup::GetChildPrimitive(unsigned long id)
{
    if (id < PrimitiveIDToIterator.size()) {
        CPrimitiveIterator& entry = PrimitiveIDToIterator[id];
        if (entry.Valid)
            return &(*entry.Iterator).GetData();
    }
    return 0;
}
