// Leaf: ?LowerBound@?$CVectorMap@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@@@@QAEPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@ABVCCharString@@@Z
// public: struct std::pair<class CCharString, class NParticleEngine::CRegisteredPSCInfo> * __thiscall CVectorMap<class CCharString, class NParticleEngine::CRegisteredPSCInfo, class CKeyPairCompareLess<class CCharString, class NParticleEngine::CRegisteredPSCInfo>>::LowerBound(class CCharString const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF3000.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPSCBase.h"
namespace NParticleEngine {
class CRegisteredPSCInfo {
public:
    CPSCBase* (__cdecl* AllocFunc)();
    EPSCType ComponentType;
    CCharString GUIName;
};
}
#include "engine/CVectorMap.h"
template std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo> * CVectorMap<CCharString, NParticleEngine::CRegisteredPSCInfo, CKeyPairCompareLess<CCharString, NParticleEngine::CRegisteredPSCInfo> >::LowerBound(CCharString const &);
