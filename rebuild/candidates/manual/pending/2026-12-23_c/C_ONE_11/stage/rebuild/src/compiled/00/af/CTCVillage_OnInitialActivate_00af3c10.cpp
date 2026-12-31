// Leaf: ?Update@?$CVectorMap@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@@QAEXXZ
// CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo, CKeyPairCompareLess<...> >::Update() -- when Dirty, sort the entries and clear Dirty.
// Identity: FableWin.pdb has the name; it stands directly behind Sort 0x00AF3BF0, and its callee 0x00AF3B70 is the std::sort of the same map. The body is Update of engine/CVectorMap.h with Sort expanded.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"

template void CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo, CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo> >::Update();
