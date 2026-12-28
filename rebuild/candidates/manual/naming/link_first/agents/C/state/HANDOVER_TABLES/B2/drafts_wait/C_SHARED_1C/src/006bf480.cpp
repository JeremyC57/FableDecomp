// std::__final_insertion_sort over the pairs of CVectorMap<long, CMusicManager::CRegisteredMusicEntry > -- STLport 4.6: the last pass of sort: insertion sort of the first 16 elements, the others one by one without a lower bound
// Leaf: ??$__final_insertion_sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF480, 81 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x006BF6A0; CMusicManager::RegisterMusic 0x006BE080 sorts its map with that.
// Callees: __insertion_sort 0x006BF2C0, __unguarded_insertion_sort_aux 0x006BEB80.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "engine/CMusicManager.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CMusicManager::CRegisteredMusicEntry > TElement;
typedef CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry > TCompare;
template void __fastcall std::__final_insertion_sort(TElement*, TElement*, TCompare);
