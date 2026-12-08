// CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::DeleteData(void* data) -- the counted pointer's per-type deleter for the particle emitter database: destroy it and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@SIXPAX@Z
// Retail 0x00AECCA0, static __fastcall (the object in ecx), plain `ret`.
// Name: Ego_r.pdb 0x00AB0A00 and FableWin.pdb 0x02EF8C10 `?DeleteData@?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@SIXPAX@Z`
//   (one name per address in each PDB; the body calls ~CParticleEmitterDatabase 0x00AECB80, whose only other caller is the ??_G 0x00AECC10:
//   not an ICF fold). NFB7 (2026-12-08, run ondie) respelt the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` (a local CTCMapwho stand-in) to this name.
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x00AECCA0` in Reset 0x00AECCC0 (the count block's DeleteFunc), called once by
//   NParticleEngine::Initialise 0x00AEBE20 on the global PEmitterDatabase 0x013D2E14 after `new` 0x4C + the database ctor 0x00AE8BF0.
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)`; FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL declares
//   the destructor out of line so it is called, then operator delete 0x00BFE9BC; explicit instantiation of the member alone (0x00443500 form).
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL
#include "engine/CParticleEmitterDatabase.h"

template void FABLE_FASTCALL CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::DeleteData(void*);
