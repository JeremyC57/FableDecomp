// Leaf: ?ClearChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEXK@Z
// CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive(unsigned long id) -- frees child id `id`: erases its handle node from the primitive list, marks the id slot unused and returns the id to the free list (removed first, then appended)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBCE10, length 154 bytes (`ret 4`); vtable 0x012A59D4 slot 10.
// Callees: the handle's virtual destructor (slot 0 with 0: STLport list::erase's _Destroy), free @ 0x00BFEA14,
//   list<long>::remove(const long&) @ 0x0084ACE0 (Ego_r.pdb FreePrimitiveIDs is list<long>), malloc @ 0x00BFEA0E (push_back node:
//   placement value with the null test, linked before the sentinel).
// Names (wfr3 C07): moved off the row-local CEngineInternalPrimitiveParticleGroup / CHandleList / CIdList / CIteratorArray models
//   onto engine/CEngineInternalPrimitiveParticleGroup.h (the sibling rows' define set: Ego_r members Primitives +0x48,
//   PrimitiveIDToIterator +0x4c, FreePrimitiveIDs +0x58, slot 10 ClearChildPrimitive) and stlport/fable_containers.h
//   (FABLE_RETAIL_STLP_LIST erase(iterator), FABLE_RETAIL_STLP_LIST_REMOVE_DECL: remove declared only, as retail calls 0x0084ACE0;
//   the opt-in names this row), so the call binds ?remove@?$list@JV?$allocator@J@std@@@std@@QAEXABJ@Z (was ?remove@CIdList@@QAEXABJ@Z).
// Shape: the iterator slot is reset from a local CPrimitiveIterator whose Valid byte alone is cleared (the iterator word is copied
//   uninitialised from the frame); each PrimitiveIDToIterator[id] use re-forms the scaled index; the unsigned id binds
//   remove()/push_back()'s `const long&` through a converted temporary, so push_back stores the id straight from edi.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_DECLS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_SLOTS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#include "engine/CEngineInternalPrimitiveParticleGroup.h"

void CEngineInternalPrimitiveParticleGroup::ClearChildPrimitive(unsigned long id)
{
    if (id < PrimitiveIDToIterator.size()) {
        if (PrimitiveIDToIterator[id].Valid) {
            Primitives.erase(PrimitiveIDToIterator[id].Iterator);
            CPrimitiveIterator cleared;
            cleared.Valid = false;
            PrimitiveIDToIterator[id] = cleared;
            FreePrimitiveIDs.remove(id);
            FreePrimitiveIDs.push_back(id);
        }
    }
}
