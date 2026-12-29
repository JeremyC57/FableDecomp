// CVectorMap<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>::DeallocateMemory() -- erase every entry, give the storage back by swapping with an empty vector, clear Dirty
// Leaf: ?DeallocateMemory@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBC660, 86 bytes. Callers: CRuntimeScriptedEntityPersist::Clear 0x00CB80F0 (tail jump) and
//   CRuntimeScriptedEntityPersist::LoadFromGameStateScript 0x00CB8440.
// Identity: Ego_r.pdb and FableWin.pdb have this member for exactly this map, and no Clear.
// Callees: vector::erase(first, last) 0x00CBBDA0, ~CCharString 0x0099EAE0 (per element, PersistScript at +0x10), free 0x00BFEA14.
// Shape: the body of the landed row 0x004BB6B0: clear(), an empty vector, swap, Dirty = false, then the empty vector's destructor frees the old storage.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE       // 0x00CBBDA0
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CRuntimeScriptedEntityPersist.h"

template <class K, class V, class CompareType> void CVectorMap<K, V, CompareType>::DeallocateMemory()
{
    this->clear();
    std::vector<value_type> empty;
    this->swap(empty);
    Dirty = false;
}
typedef NScript::CRuntimeScriptedEntityPersist::CPersistInfo TPersistInfo;
template void CVectorMap<unsigned __int64, TPersistInfo>::DeallocateMemory();
