// Leaf: ??A?$map@W4EUsedKeys@CManager@NUISystem@@JU?$less@W4EUsedKeys@CManager@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@5@@std@@QAEAAJABW4EUsedKeys@CManager@NUISystem@@@Z
// std::map<NUISystem::CManager::EUsedKeys, long>::operator[](const NUISystem::CManager::EUsedKeys& k) -- STLport subscript: lower_bound, insert (k, long()) when absent, return the value
// Retail: Fable.exe @ 0x0042D201, 67 bytes, `ret 4`; callers 0x0041DF2E.. (NUISystem::CManager Keys map, retail +0x24); label matches.
// Body: i = lower_bound(k) (_M_lower_bound 0x0042AE0E, node pointer in eax); if (i == end() || k < (*i).first) (signed (`jge`) enum-key compare)
// i = insert(i, value_type(k, long())) (0x0042CE29; the value_type temporary in the frame, the iterator argument built in its
// slot by the STLport iterator copy constructor, the returned iterator in the dead parameter slot); return (*i).second
// (node +0x14).
// Opt: size TU with frame pointer (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include <new>
#include "engine/NUISystem_CManager.h"
template long& std::map<NUISystem::CManager::EUsedKeys, long>::operator[](const NUISystem::CManager::EUsedKeys&);
