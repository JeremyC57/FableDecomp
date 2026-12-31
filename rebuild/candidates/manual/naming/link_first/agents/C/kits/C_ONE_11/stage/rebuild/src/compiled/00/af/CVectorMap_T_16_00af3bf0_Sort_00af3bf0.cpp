// CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo>::Sort() -- sort the map's elements with its Compare and clear the Dirty flag
// Leaf: ?Sort@?$CVectorMap@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF3BF0. Name: FableWin.pdb (one PDB). std::sort of these pairs is 0x00AF3B70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"

template void CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo>::Sort();
