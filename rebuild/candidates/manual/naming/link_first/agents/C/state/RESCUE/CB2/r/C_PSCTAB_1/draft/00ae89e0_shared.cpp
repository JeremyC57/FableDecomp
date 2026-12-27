// CParticleEmitterDatabase::GetEmitterTemplate(long, long) -- with an emitter bank: ask the bank's emitter info for the template at `index` (null for handle 0); without one: look the handle up in the emitter map
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE89E0, length 145 bytes (padded to 160).
// Leaf: ?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEPAVCParticleEmitter@2@J_N@Z
// Callees: the data bank's emitter-info getter @ 0x00AF1280 (manifest label "CTCInventoryBase::GetCategoryWithIndex" is
// propagated), CParticleEmitterInfo::GetEmitterTemplate(CCountedPointer&, long) @ 0x00AF1480, the counted pointer's out-of-line
// destructor @ 0x00AE94A0, CVectorMap<long, CCountedPointer<CParticleEmitter>>::LowerBound(const long*) @ 0x00AE9520.
// Layout (as the landed ctor 0x00AE8BF0): Emitters +0x28 (16-byte CVectorMap, 12-byte records), EmitterBank +0x38.
// Shape: the info pointer is a NAMED local taken before the counted-pointer local is constructed (so the call precedes the
// zero stores and the index push; esi carries the zero across it); the template pointer is read before the local's
// destructor; the map path is the inline Find ternary over LowerBound(&handle) (the handle compared from its own argument
// slot, `end` re-read for the caller's test) returning the entry's object pointer.
// Account C (2026-12-27): the two local models of CParticleEmitterInfo and CParticleDataBank are gone; both come from their shared headers. The call of 0x00AF1280 is
//   ?GetParticleEmitterInfo@CParticleDataBank@NParticleEngine@@QAEPAVCParticleEmitterInfo@2@K@Z (Ego_r.pdb, FableWin.pdb, Ego_d.pdb); it was GetEmitterInfo here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE
#include "engine/CCountedPointer.h"
#include "engine/NParticleEngine_CParticleDataBank.h"
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE
#include "engine/CParticleEmitterDatabase.h"
NParticleEngine::CParticleEmitter* NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate(long handle, bool index)
{
    if (EmitterBank.Data) {
        if (handle) {
            CParticleEmitterInfo* info = EmitterBank.Data->GetParticleEmitterInfo(handle);
            CCountedPointer<CParticleEmitter> emitter;
            if (info->GetEmitterTemplate(emitter, index))
                return emitter.Data;
        }
        return 0;
    }
    CVectorMap<long, CCountedPointer<CParticleEmitter> >::iterator it = Emitters.Find(handle);
    if (it == Emitters.end())
        return 0;
    return it->second.Data;
}
