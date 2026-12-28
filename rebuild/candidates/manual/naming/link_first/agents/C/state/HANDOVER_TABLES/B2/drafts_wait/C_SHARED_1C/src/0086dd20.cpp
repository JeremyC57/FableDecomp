// std::sort over the pairs of CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph > -- STLport 4.6: __introsort_loop, then the final insertion sort
// Leaf: ??$sort@PAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086DD20, 82 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. CRandomAppearanceMorph::TransferBinaryOut 0x0086B6D0 sorts its map with it.
// Callees: __introsort_loop 0x0086DA30, __final_insertion_sort 0x0086CFF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph >*, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph > >(std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph >*, std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph >*, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph >);
