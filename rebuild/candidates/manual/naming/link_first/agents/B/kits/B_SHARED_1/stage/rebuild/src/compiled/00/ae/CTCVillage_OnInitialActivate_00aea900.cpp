// CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter> >::Update() -- if Dirty: std::sort over the elements, then clear Dirty
// Leaf: ?Update@?$CVectorMap@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEA900; unreferenced in retail (no call, no data).
// Identity: it calls the std::sort instance 0x00AEA880, which the landed 0x00AE8C30 binds with this element.
// Twin: 0x00AEA8E0 is the Sort of the same map.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
namespace NParticleEngine { class CParticleEmitter; }
template void CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter> >::Update();
