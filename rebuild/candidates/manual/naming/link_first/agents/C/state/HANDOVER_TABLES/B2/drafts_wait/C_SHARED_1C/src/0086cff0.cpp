// std::__final_insertion_sort over the pairs of CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph > -- STLport 4.6: the last pass of sort: insertion sort of the first 16 elements, the others one by one without a lower bound
// Leaf: ??$__final_insertion_sort@PAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086CFF0, 80 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x0086DD20; CRandomAppearanceMorph::TransferBinaryOut 0x0086B6D0 sorts its map with that.
// Callees: __insertion_sort 0x0086C7B0, __unguarded_insertion_sort_aux 0x0086AEA0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph > TElement;
typedef CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph > TCompare;
template void __fastcall std::__final_insertion_sort(TElement*, TElement*, TCompare);
