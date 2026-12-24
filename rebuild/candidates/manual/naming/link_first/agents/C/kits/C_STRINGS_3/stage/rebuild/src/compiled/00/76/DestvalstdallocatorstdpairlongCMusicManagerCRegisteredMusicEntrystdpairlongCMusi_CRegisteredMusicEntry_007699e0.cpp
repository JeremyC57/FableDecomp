// std::_Destroy<ParticleAndEndPoints>(ParticleAndEndPoints*) -- destroy an element in place (STLport stl/_construct.h)
// Leaf: ??$_Destroy@UParticleAndEndPoints@@@std@@YIXPAUParticleAndEndPoints@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007699E0; no vftable store.
// Name: chain ??_G 0x007692D0, this, _Destroy of the range 0x0076AE90 of vector<ParticleAndEndPoints>.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/ParticleAndEndPoints.h"

template void __fastcall std::_Destroy<ParticleAndEndPoints >(ParticleAndEndPoints*);
