// NThingManager::CEntityRuntimePersistence::Clear() -- empties the two arrays of entity script records and releases their storage, then empties the map of dead entities
// Leaf: ?Clear@CEntityRuntimePersistence@NThingManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005236F0. Ego_r.pdb / FableWin.pdb name.
// Callees: __copy 0x0052BD10, __destroy_aux 0x0052BD70, CArray::DeallocateMemory 0x0052C580 (each twice), _Rb_tree::_M_erase 0x00527860.
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_LOADSCRIPT
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"

void NThingManager::CEntityRuntimePersistence::Clear()
{
    LevelPersistentEntityScripts.clear();
    LevelPersistentEntityScripts.DeallocateMemory();
    GamePersistentEntityScripts.clear();
    GamePersistentEntityScripts.DeallocateMemory();
    PersistedDeadEntities.clear();
}
