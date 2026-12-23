// std::vector<std::pair<long, CMusicManager::CRegisteredMusicEntry>>::_M_insert_overflow -- STLport 4.6
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@IAEXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF1A0. Callees: __uninitialized_copy 0x006BE700, __uninitialized_fill_n 0x006BE770.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (opt-ins taken from the callees retail reaches).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CMusicManager.h"
template void std::vector<std::pair<long, CMusicManager::CRegisteredMusicEntry> >::_M_insert_overflow(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, const std::pair<long, CMusicManager::CRegisteredMusicEntry>&, const std::__false_type&, unsigned int, bool);
