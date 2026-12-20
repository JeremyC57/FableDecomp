// std::list<CQuestManager::CBoast>::push_back(const CQuestManager::CBoast&) -- append a copy of the boast at the end
// Leaf: ?push_back@?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXABVCBoast@CQuestManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BA550, 51 bytes, thiscall, `ret 4`.
// Name (LF6 link-first, 2026-12-19): the Ego_r.pdb + FableWin.pdb spelling above; the retail caller 0x004B05C0 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x004B05C0). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; its inline callees (insert, end, _M_create_node) stay pick-any COMDATs of this TU.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CQuestManager.h"

template void std::list<CQuestManager::CBoast>::push_back(const CQuestManager::CBoast&);
