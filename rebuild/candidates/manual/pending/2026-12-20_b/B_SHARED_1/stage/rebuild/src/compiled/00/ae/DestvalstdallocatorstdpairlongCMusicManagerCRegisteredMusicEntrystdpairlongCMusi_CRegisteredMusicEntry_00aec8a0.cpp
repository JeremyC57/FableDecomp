// std::_Destroy(std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo>*) -- STLport 4.6 _construct.h: p->~T() expanded
// Leaf: ??$_Destroy@U?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEC8A0; unreferenced in retail (no call, no data).
// Identity: same body as 0x00AEC550; the higher one of the two is _Destroy. The name is in FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"
typedef std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo> Value;
template void __fastcall std::_Destroy(Value*);
