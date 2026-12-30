// std::vector<pair<long,CRegisteredMusicEntry>>::push_back(const value_type& x) -- STLport push_back: copy-construct x at the end, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BF410, 105 bytes (+ int3 padding), thiscall `ret 4`.
// Callers: CMusicManager::RegisterMusic 0x006BE080 (through the expanded CVectorMap::Insert).
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720 (twice, SrcFileName and DstFileName),
//   vector<pair<long, CRegisteredMusicEntry>>::_M_insert_overflow(pos, x, const __false_type&, 1, true) @ 0x006BF1A0 (landed).
// Layout: STLport vector {_M_start, _M_finish, _M_end_of_storage} (12 bytes); pair<long, CRegisteredMusicEntry> is
//   24 bytes: first +0, SrcFileName +4, DstFileName +8, Gain +0xC, Offset +0x10, CacheToHD +0x14 (Ego_r.pdb).
// Shape: STLport 4.6 vector::push_back; the implicit pair and entry copy constructors are expanded under the placement null test, and the empty
//   tag temporary takes the `x` argument slot.
// Name: Ego_r.pdb lists the CArray member (?push_back@?$CArray@..), which is a call of this one; the callers in Fable.exe reach the vector member.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

template void std::vector<std::pair<long, CMusicManager::CRegisteredMusicEntry> >::push_back(const std::pair<long, CMusicManager::CRegisteredMusicEntry>&);
