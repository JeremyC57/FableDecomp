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
typedef NParticleEngine::CParticleEmitter CEmitter;
typedef CCountedPointer<CEmitter> CEmitterPointer;                       // destructor 0x00AE94A0
struct CBankPointer {                                // CCountedPointer<CParticleDataBank>
    NParticleEngine::CParticleDataBank* Object;
    void* Block;
    NParticleEngine::CParticleDataBank* operator->() const { return Object; }
};
struct SEmitterEntry {                               // pair<long, CCountedPointer<CParticleEmitter>>
    long            first;
    CEmitterPointer second;
};
struct CEmitterVectorMap {                           // CVectorMap<long, CCountedPointer<CParticleEmitter>>
    SEmitterEntry* m_first;
    SEmitterEntry* m_last;
    SEmitterEntry* m_end;
    unsigned char  Compare;
    bool           Dirty;
    SEmitterEntry* LowerBound(const long* key);      // 0x00AE9520
    SEmitterEntry* end() { return m_last; }
    SEmitterEntry* Find(const long* key)
    {
        SEmitterEntry* it = LowerBound(key);
        return (it == m_last || *key < it->first) ? m_last : it;
    }
};
namespace NParticleEngine {
class CParticleEmitterDatabase { public:
    CSymbolMap        SymbolMap;                     // +0x00
    bool              UsingSymbolMap;                // +0x24
    CEmitterVectorMap Emitters;                      // +0x28
    CBankPointer      EmitterBank;                   // +0x38
    CEmitter* GetEmitterTemplate(long handle, bool index);
};
}
CEmitter* NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate(long handle, bool index)
{
    if (EmitterBank.Object) {
        if (handle) {
            NParticleEngine::CParticleEmitterInfo* info = EmitterBank->GetParticleEmitterInfo(handle);
            CEmitterPointer emitter;
            if (info->GetEmitterTemplate(emitter, index))
                return emitter.Data;
        }
        return 0;
    }
    SEmitterEntry* it = Emitters.Find(&handle);
    if (it == Emitters.end())
        return 0;
    return it->second.Data;
}