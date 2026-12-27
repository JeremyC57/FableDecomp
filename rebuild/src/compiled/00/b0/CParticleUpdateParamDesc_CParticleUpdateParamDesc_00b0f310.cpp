// NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>::CParticleUpdateParamDesc(CParticleUpdateParamCallback<unsigned long, unsigned long>* callback, unsigned long index) -- a parameter description with its callback and index
// Leaf: ??0?$CParticleUpdateParamDesc@KK@NParticleEngine@@QAE@PAV?$CParticleUpdateParamCallback@KK@1@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B0F310, length 34 bytes, `ret 8`.
// Callees: CBaseClass::CBaseClass() 0x0099A2D0. Class table 0x0125FEE4 (RTTI .?AV?$CParticleUpdateParamDesc@KK@NParticleEngine@@; one slot, the deleting destructor 0x006E1AD0).
// Model: engine/CPSCBase.h, FABLE_RETAIL_ORBIT_UPDATE_PARAMS_PASS30 (the constructor in the class). Name: FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_ORBIT_UPDATE_PARAMS_PASS30
#include "engine/CPSCBase.h"
// The explicit instantiation of the one member makes the unit write it (pick-any).
template NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>::CParticleUpdateParamDesc(NParticleEngine::CParticleUpdateParamCallback<unsigned long, unsigned long>* callback, unsigned long index);
