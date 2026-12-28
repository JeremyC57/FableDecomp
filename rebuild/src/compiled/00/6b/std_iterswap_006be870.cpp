// void std::swap<std::pair<long, CMusicManager::CRegisteredMusicEntry>>(std::pair<long, CMusicManager::CRegisteredMusicEntry> &, std::pair<long, CMusicManager::CRegisteredMusicEntry> &)
// Leaf: ??$swap@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@std@@YIXAAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BE870, 185 bytes (+ int3 padding), plain `ret`.
// Callers: the sort helpers of the registered music, __unguarded_partition 0x006BED50 among them.
// Callees: CWideString copy constructor 0x0099B720, operator= 0x0099B7D0, destructor 0x0099B510.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> CMusicEntryPair;
template void __fastcall std::swap(std::pair<long, CMusicManager::CRegisteredMusicEntry> &, std::pair<long, CMusicManager::CRegisteredMusicEntry> &);
