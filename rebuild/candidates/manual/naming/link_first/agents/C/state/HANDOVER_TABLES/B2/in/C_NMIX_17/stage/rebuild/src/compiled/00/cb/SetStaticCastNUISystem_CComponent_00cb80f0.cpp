// NScript::CRuntimeScriptedEntityPersist::Clear() -- forget every persisted entity script: erase the entries, then give the map's storage back
// Leaf: ?Clear@CRuntimeScriptedEntityPersist@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB80F0, 25 bytes; no direct caller (0x00CB8440 holds the same two calls expanded).
// Identity: Ego_r.pdb and FableWin.pdb ?Clear@CRuntimeScriptedEntityPersist@NScript@@QAEXXZ; both callees belong to exactly this map. The catalog label
//   "SetStaticCast<NUISystem::CComponent>" was propagated over an equal body.
// Callees: vector<pair<unsigned __int64, CPersistInfo> >::erase(first, last) 0x00CBBDA0 (from the inline clear()), CVectorMap::DeallocateMemory 0x00CBC660 (tail jump).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_CRUNTIMESCRIPTEDENTITYPERSIST_MEMBERS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CRuntimeScriptedEntityPersist.h"

void NScript::CRuntimeScriptedEntityPersist::Clear()
{
    PersistScripts.clear();
    PersistScripts.DeallocateMemory();
}
