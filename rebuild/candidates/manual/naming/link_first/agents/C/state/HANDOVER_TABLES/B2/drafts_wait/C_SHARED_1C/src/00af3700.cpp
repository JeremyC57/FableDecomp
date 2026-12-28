// std::__insertion_sort over the pairs of CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo > -- STLport 4.6: insertion sort with a lower bound
// Leaf: ??$__insertion_sort@PAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@0@0V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF3700, 100 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x00AF3B70; the constructor of NParticleEngine::CPSCManager 0x00AF2970 sorts its map with that.
// Callees: the constructor CCharString 0x0099EC30, __linear_insert 0x00AF35A0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "fable_string.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"
#include "engine/CVectorMap.h"
typedef std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo > TElement;
typedef CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo > TCompare;
template void __fastcall std::__insertion_sort(TElement*, TElement*, TCompare);
