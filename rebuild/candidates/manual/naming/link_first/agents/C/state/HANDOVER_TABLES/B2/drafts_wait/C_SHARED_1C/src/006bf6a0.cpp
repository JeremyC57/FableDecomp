// std::sort over the pairs of CVectorMap<long, CMusicManager::CRegisteredMusicEntry > -- STLport 4.6: __introsort_loop, then the final insertion sort
// Leaf: ??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF6A0, 83 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. CMusicManager::RegisterMusic 0x006BE080 sorts its map with it.
// Callees: __introsort_loop 0x006BF570, __final_insertion_sort 0x006BF480.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "engine/CMusicManager.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort<std::pair<long, CMusicManager::CRegisteredMusicEntry >*, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry > >(std::pair<long, CMusicManager::CRegisteredMusicEntry >*, std::pair<long, CMusicManager::CRegisteredMusicEntry >*, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry >);
