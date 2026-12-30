// Leaf: ??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z
// void std::sort<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>>(std::pair<long, CMusicManager::CRegisteredMusicEntry> *, std::pair<long, CMusicManager::CRegisteredMusicEntry> *, CKeyPairCompareLess<long, CMusicManager::CRegiste
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF6A0, oracle length 83 bytes.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> CMusicEntryPair;
template void __fastcall std::sort(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, std::pair<long, CMusicManager::CRegisteredMusicEntry>*, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>);
