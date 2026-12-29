// CVectorMap<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>::LowerBound(const unsigned __int64& key) const -- binary search of the sorted 24-byte entries for the first entry whose key is not below `key`
// Leaf: ?LowerBound@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QBEPBU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@AB_K@Z
// Retail: Fable.exe @ 0x00CB97B0, 104 bytes, `ret 4`, no callees. The non-const twin (equal bytes) is 0x00CB9740.
// Identity: 0x00CB7C00 and CScriptBase::LoadEntityScript 0x00CB7EE0 call it: GetEntityPersistScript and its expanded copy, which Ego_r.pdb and FableWin.pdb give as const; FableWin.pdb has
//   both LowerBound overloads of this map. The iterator is a plain pointer in the retail STLport.
// Body: the shared engine/CVectorMap.h, explicitly instantiated.
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/CRuntimeScriptedEntityPersist.h"
#include "engine/CVectorMap.h"
typedef NScript::CRuntimeScriptedEntityPersist::CPersistInfo TPersistInfo;
template const std::pair<unsigned __int64, TPersistInfo>* CVectorMap<unsigned __int64, TPersistInfo>::LowerBound(const unsigned __int64&) const;
