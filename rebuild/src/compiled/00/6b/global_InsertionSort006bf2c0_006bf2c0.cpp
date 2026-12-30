// Leaf: ??$__insertion_sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z
// void std::__insertion_sort<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>>(std::pair<long, CMusicManager::CRegisteredMusicEntry> *, std::pair<long, CMusicManager::CRegisteredMusicEntry> *, CKeyPairCompareLess<long, CMusicManag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF2C0, length 118 bytes (`ret 4`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> CMusicEntryPair;
template void __fastcall std::__insertion_sort(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, std::pair<long, CMusicManager::CRegisteredMusicEntry>*, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>);
