// std::__uninitialized_fill_n for std::pair<long, CMusicManager::CRegisteredMusicEntry> -- STLport 4.6
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@IU12@@std@@YIPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x006BE770, 99 bytes, `ret 8`: __fastcall (first ecx -> ebx, n edx -- kept in the `push ecx` frame
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720 (twice).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CMusicManager.h"
template std::pair<long, CMusicManager::CRegisteredMusicEntry>* __fastcall std::__uninitialized_fill_n<std::pair<long, CMusicManager::CRegisteredMusicEntry>*, unsigned int, std::pair<long, CMusicManager::CRegisteredMusicEntry> >(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, unsigned int, const std::pair<long, CMusicManager::CRegisteredMusicEntry>&, const std::__false_type&);
