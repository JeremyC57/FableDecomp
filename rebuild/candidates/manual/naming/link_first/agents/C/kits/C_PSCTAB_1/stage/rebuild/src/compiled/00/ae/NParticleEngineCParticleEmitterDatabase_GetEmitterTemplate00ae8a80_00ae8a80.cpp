// NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate(long handle, bool start) const -- with a particle data bank, fetch the handle's emitter info and return its template (loaded on
//   demand, the local counted pointer gives its reference back); without one, look the handle up in the emitter map. Null when there is none.
// Leaf: ?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QBEPBVCParticleEmitter@2@J_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE8A80, length 208 bytes. No direct callers or pointer refs. Name and signature: Ego_r.pdb, FableWin.pdb, Ego_d.pdb. The const overload: it calls the
//   const CVectorMap::LowerBound 0x00AE9580 (at 0x00AE8B23) where the other overload, 0x00AE89E0, calls the one that is not const, 0x00AE9520 (at 0x00AE8A4B).
// Callees: CParticleDataBank::GetParticleEmitterInfo 0x00AF1280, CParticleEmitterInfo::GetEmitterTemplate 0x00AF1480, CVectorMap<long, CCountedPointer<CParticleEmitter> >::LowerBound const 0x00AE9580,
//   operator delete 0x00BFE9BC (the count block), the count block's delete function.
// Shape: the template comes back in a counted-pointer local whose inline destructor runs on both returns (0x00AE89E0 rejects handle 0 and calls the destructor out of line).
// Account C (2026-12-27): the row had a made-up name with its address and local models of the database, the map, the counted pointer, the emitter info and the bank; all come from shared headers now.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE_CONST
#include "engine/CCountedPointer.h"
#include "engine/NParticleEngine_CParticleDataBank.h"
#include "engine/CParticleEmitterDatabase.h"

const NParticleEngine::CParticleEmitter* NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate(long handle, bool start) const
{
    if (EmitterBank.Data) {
        CParticleEmitterInfo* info = EmitterBank.Data->GetParticleEmitterInfo(handle);
        CCountedPointer<CParticleEmitter> emitter;
        if (info->GetEmitterTemplate(emitter, start))
            return emitter.Data;
        return 0;
    }
    CVectorMap<long, CCountedPointer<CParticleEmitter> >::const_iterator it = Emitters.Find(handle);
    if (it == Emitters.end())
        return 0;
    return it->second.Data;
}
