// void std::__adjust_heap<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, int, std::pair<long, CMusicManager::CRegisteredMusicEntry>, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>>(std::pair<long, CMusicManager::CRegisteredMusicEntry> *, int, int, std::pair<long, CMusicManag
// Leaf: ??$__adjust_heap@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@HU12@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@HHU10@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BEBF0.
// Flags: /O2 /Oy /W3 /Gr
// Layout: PDB19267-19276 CRegisteredMusicEntry20 has two WideStrings0/4, Gain8, Offset12, CacheToHD16; pair24 places it at4. Retail99b758/99b7f5 increments shared DWORD+12.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> CMusicEntryPair;
template void __fastcall std::__adjust_heap(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, int, int, std::pair<long, CMusicManager::CRegisteredMusicEntry>, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>);
