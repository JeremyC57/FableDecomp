// std::__uninitialized_copy for std::pair<long, CMusicManager::CRegisteredMusicEntry> -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@PAU12@@std@@YIPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BE700, length 111 bytes, `ret 8`.
// vector<pair<long, CRegisteredMusicEntry> >::_M_insert_overflow 0x006BF1A0 (its only caller). STLport's pair copy
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CMusicManager.h"
template std::pair<long, CMusicManager::CRegisteredMusicEntry>* __fastcall std::__uninitialized_copy<std::pair<long, CMusicManager::CRegisteredMusicEntry>*, std::pair<long, CMusicManager::CRegisteredMusicEntry>*>(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, std::pair<long, CMusicManager::CRegisteredMusicEntry>*, std::pair<long, CMusicManager::CRegisteredMusicEntry>*, const std::__false_type&);
