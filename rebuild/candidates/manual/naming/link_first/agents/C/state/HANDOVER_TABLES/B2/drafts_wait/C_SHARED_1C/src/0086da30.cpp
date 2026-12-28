// std::__introsort_loop over the pairs of CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph > -- STLport 4.6: quicksort down to 16 elements, heap sort when the depth is used up
// Leaf: ??$__introsort_loop@PAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@U12@HV?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@00HV?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086DA30, 242 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x0086DD20; CRandomAppearanceMorph::TransferBinaryOut 0x0086B6D0 sorts its map with that.
// Callees: __unguarded_partition 0x0086B320, __partial_sort 0x0086D0C0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph > TElement;
typedef CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph > TCompare;
template void __fastcall std::__introsort_loop(TElement*, TElement*, TElement*, int, TCompare);
