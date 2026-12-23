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
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE
#include "engine/CParticleEmitterDatabase.h"

namespace NParticleEngine {
class CParticleEmitterInfo { public:
    bool GetEmitterTemplate(CCountedPointer<CParticleEmitter>& out, bool forceLoad);   // 0x00AF1480
};
class CParticleDataBank { public:
    CParticleEmitterInfo* GetParticleEmitterInfo(unsigned long index);           // 0x00AF1280
};

CParticleEmitter* CParticleEmitterDatabase::GetEmitterTemplate(long handle, bool start)
{
    if (EmitterBank.Get()) {
        if (handle) {
            CParticleEmitterInfo* info = EmitterBank->GetParticleEmitterInfo(handle);
            CCountedPointer<CParticleEmitter> emitter;
            if (info->GetEmitterTemplate(emitter, start))
                return emitter.Get();
        }
        return 0;
    }
    CVectorMap<long, CCountedPointer<CParticleEmitter>, CKeyPairCompareLess<long, CCountedPointer<CParticleEmitter> > >::iterator it = Emitters.Find(handle);
    if (it == Emitters.end())
        return 0;
    return it->second.Get();
}
}
