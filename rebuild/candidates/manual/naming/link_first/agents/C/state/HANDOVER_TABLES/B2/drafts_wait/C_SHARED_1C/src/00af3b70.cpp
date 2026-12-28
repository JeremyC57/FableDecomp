// std::sort over the pairs of CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo > -- STLport 4.6: __introsort_loop, then the final insertion sort
// Leaf: ??$sort@PAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@0@0V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF3B70, 115 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. The constructor of NParticleEngine::CPSCManager 0x00AF2970 sorts its map with it.
// Callees: __introsort_loop 0x00AF3AA0, __insertion_sort 0x00AF3700, __unguarded_insertion_sort_aux 0x00AF3240.
// Inline-budget: /d2inlS62. Fable.exe expands the final insertion sort here. STLport has it as plain `inline` (FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_INLINE);
//    without a flag VC7.1 calls it, 70 bytes; /d2inlS61 70, /d2inlS62 115 and equal; by the other flag /d2inlT75 is not equal, /d2inlT76 is.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_INLINE
#include "fable_string.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort<std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo >*, CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo > >(std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo >*, std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo >*, CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo >);
