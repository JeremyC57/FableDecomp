// CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo >::Update() -- sorts the pairs by key if something was put in since the last time (Dirty)
// Leaf: ?Update@?$CVectorMap@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF3C10, 32 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. Its one callee is std::sort of these pairs 0x00AF3B70; the constructor of NParticleEngine::CPSCManager 0x00AF2970 sorts its map with it.
// Callees: sort 0x00AF3B70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "fable_string.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"
#include "engine/CVectorMap.h"
template void CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo, CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo > >::Update();
