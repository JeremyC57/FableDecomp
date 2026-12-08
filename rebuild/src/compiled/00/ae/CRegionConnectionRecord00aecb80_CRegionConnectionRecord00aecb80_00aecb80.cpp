// NParticleEngine::CParticleEmitterDatabase::~CParticleEmitterDatabase() -- destroy the emitter database: its two file names, its emitter-bank pointer, its emitter map, then its symbol map
// Leaf: ??1CParticleEmitterDatabase@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AECB80, length 111 bytes (+ int3), plain `ret`.
// Name (NFB7 2026-12-08, run ondie): Ego_r.pdb 0x00AB08C0 + FableWin.pdb 0x02EF8EB0 ??1CParticleEmitterDatabase@NParticleEngine@@QAE@XZ; was the
//   made-up CRegionConnectionRecord_00aecb80 (class "not recoverable"). Identity: its callers are the ??_G 0x00AECC10 and DeleteData 0x00AECCA0,
//   whose Reset 0x00AECCC0 is called once, by NParticleEngine::Initialise 0x00AEBE20 after `new` 0x4C + the CParticleEmitterDatabase ctor
//   0x00AE8BF0, on the global 0x013D2E14 (Ego_d NParticleEngine::PEmitterDatabase, a CCountedPointer<CParticleEmitterDatabase>); its member
//   destruction order is engine/CParticleEmitterDatabase.h's layout (SymbolMap +0x00, Emitters +0x28, EmitterBank +0x38, ParFilename +0x44,
//   HeaderFilename +0x48; sizeof 0x4C = the `new`).
// Callees: CCharString::~CCharString @ 0x0099EAE0 (x2), the count block's DeleteFunc, operator delete @ 0x00BFE9BC (the block), the element
//   destroy std::__destroy_aux<pair<long,CCountedPointer<CParticleEmitter> >*> 0x00AE9D50, free @ 0x00BFEA14, CSymbolMap::~CSymbolMap 0x006FD040.
// Shape: the implicit member destruction of the shared class, written out of line (FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL
#include "engine/CParticleEmitterDatabase.h"

NParticleEngine::CParticleEmitterDatabase::~CParticleEmitterDatabase()
{
}
