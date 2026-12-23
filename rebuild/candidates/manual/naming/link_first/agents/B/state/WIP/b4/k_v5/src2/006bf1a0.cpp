// Leaf: ?_M_insert_overflow@?$vector@V?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@V?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@IAEXPAV?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@ABV32@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CMusicManager.h"
template void std::vector<std::pair<long, CMusicManager::CRegisteredMusicEntry>, std::allocator<std::pair<long, CMusicManager::CRegisteredMusicEntry> > >::_M_insert_overflow(std::pair<long, CMusicManager::CRegisteredMusicEntry> *, std::pair<long, CMusicManager::CRegisteredMusicEntry> const &, std::__false_type const &, unsigned int, bool);
