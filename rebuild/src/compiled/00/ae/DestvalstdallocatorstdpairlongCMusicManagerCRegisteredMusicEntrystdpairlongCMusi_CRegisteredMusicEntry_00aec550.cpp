// std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo>::~pair() -- the implicit destructor: GUIName +0xC, then the key
// Leaf: ??1?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEC550; unreferenced in retail (no call, no data).
// Identity: the element of the component registry (landed 0x00AF2B70, 0x00AF8170); 0x00AEC6A0 is its deleting form, 0x00AEC8A0 its _Destroy.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"
typedef std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo> Value;
namespace {
// Fidelity: scaffolding, not retail: emits the implicit destructor.
void DestroyLocalInput(const Value& other) { Value input(other); }
}
