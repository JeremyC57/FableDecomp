// Leaf: ?insert@?$map@W4EUsedKeys@CManager@NUISystem@@JU?$less@W4EUsedKeys@CManager@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@2@@2@U32@ABU?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@2@@Z
// std::map<NUISystem::CManager::EUsedKeys, long>::insert(iterator position, const value_type& x) -- STLport 4.6 hinted insert (stlport/fable_map.h)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042CE29, 29 bytes (`ret 0Ch`: the hidden result, the position, the pair).
// Identity: map<NUISystem::CManager::EUsedKeys, long> = NUISystem::CManager::Keys (Ego_r.pdb). Caller: its operator[] 0x0042D201. Callee: _Rb_tree::insert_unique(iterator, const value_type&) 0x0042C1C1.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CManager.h"
typedef std::map<NUISystem::CManager::EUsedKeys, long> CUsedKeyMap;
template CUsedKeyMap::iterator CUsedKeyMap::insert(CUsedKeyMap::iterator, const CUsedKeyMap::value_type&);
