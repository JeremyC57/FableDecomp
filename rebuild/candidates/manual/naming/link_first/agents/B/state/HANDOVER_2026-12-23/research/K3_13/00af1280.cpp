// NParticleEngine::CParticleDataBank::GetParticleEmitterInfo(unsigned long index) -- the emitter info record at index
// Leaf: ?GetParticleEmitterInfo@CParticleDataBank@NParticleEngine@@QAEPAVCParticleEmitterInfo@2@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1280, 19 bytes, thiscall, `ret 4`.
// Retail bytes: mov eax,[esp+4] ; mov ecx,[ecx+1E0h] ; lea eax,[eax+eax*2] ; lea eax,[ecx+eax*4] ; ret 4 -- &ParticleEmitters[index], 12-byte elements.
// Identity: PDB name; CParticleEmitterDatabase::GetEmitterTemplate 0x00AE89E0 calls it on its EmitterBank and calls
//   CParticleEmitterInfo::GetEmitterTemplate 0x00AF1480 on the result.
// Layout: Ego_r.pdb CParticleDataBank::ParticleEmitters, CArray<CParticleEmitterInfo>; retail offset +0x1E0 (PDB 0x254).
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CArray.h"
#include "engine/NParticleEngine_CParticleEmitterInfo.h"
namespace NParticleEngine {
class CParticleDataBank {
public:
    CParticleEmitterInfo* GetParticleEmitterInfo(unsigned long index);
private:
    unsigned char _pad000[0x1e0];                   // members before the emitter list
    CArray<CParticleEmitterInfo> ParticleEmitters;  // +0x1e0
};
CParticleEmitterInfo* CParticleDataBank::GetParticleEmitterInfo(unsigned long index)
{
    return &ParticleEmitters[index];
}
}
