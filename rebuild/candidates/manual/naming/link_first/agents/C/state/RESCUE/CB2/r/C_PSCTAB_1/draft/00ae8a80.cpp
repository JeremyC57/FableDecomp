// NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate_00ae8a80(long, long) -- with a particle data bank, fetch the handle's emitter info and return its template (loaded on demand, forced when asked) or null; without one, look the handle up in the emitter map and return its emitter or null
// Leaf: GetEmitterTemplate_00ae8a80
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE8A80, length 208 bytes. Named apart: the manifest's
// "GetEmitterTemplate(long, bool)" is also the label of 0x00AE89E0 (the landed callers' target, which additionally
// rejects a null handle and destroys its local out of line); this twin has no direct callers or pointer refs.
// Callees: CParticleDataBank::GetEmitterInfo @ 0x00AF1280 (manifest label "CTCInventoryBase::GetCategoryWithIndex" is
//          a byte-twin), CParticleEmitterInfo::GetEmitterTemplate @ 0x00AF1480, CVectorMap<long,
//          CCountedPointer<CParticleEmitter>>::LowerBound @ 0x00AE9580, operator delete @ 0x00BFE9BC (count block),
//          the count block's destroy member-function pointer.
// Layout (PDB less the 16-byte CSymbolMap shrink): the emitter map (a sorted 12-byte vector of
// pair<long, CCountedPointer<CParticleEmitter>>, then its comparator) at +0x28, the bank counted pointer at +0x38.
// Shape: the template comes back in a counted-pointer local whose inline destructor (the count block's
// release) runs on both returns; find() is lower_bound plus the "key < found" test, compared against end().
// Account C (2026-12-27): the local CCountedPointer, CParticleEmitterInfo and CParticleDataBank models are gone; the classes come from their shared headers. The call of
//   0x00AF1280 is ?GetParticleEmitterInfo@CParticleDataBank@NParticleEngine@@QAEPAVCParticleEmitterInfo@2@K@Z (Ego_r.pdb, FableWin.pdb, Ego_d.pdb).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE
#include "engine/CCountedPointer.h"
#include "engine/NParticleEngine_CParticleDataBank.h"
typedef NParticleEngine::CParticleEmitter CEmitter;
typedef CCountedPointer<CEmitter> CEmitterPointer;

struct CBankPointer {                              // CCountedPointer<CParticleDataBank>
    NParticleEngine::CParticleDataBank* Object;
    void*                                Block;
    NParticleEngine::CParticleDataBank* operator->() const { return Object; }
};

struct SEmitterEntry {                             // pair<long, CCountedPointer<CParticleEmitter>>
    long            first;
    CEmitterPointer second;
};

struct CEmitterMap {                               // CVectorMap<long, CCountedPointer<CParticleEmitter>, ...>
    SEmitterEntry* m_first;                        // +0x00
    SEmitterEntry* m_last;                         // +0x04
    SEmitterEntry* m_end;                          // +0x08
    unsigned long  m_comp;                         // +0x0c
    SEmitterEntry* LowerBound(const long& key);    // 0x00AE9580 (the twin's map uses the sibling 0x00AE9520)
    SEmitterEntry* end() { return m_last; }
    SEmitterEntry* find(const long& key)
    {
        SEmitterEntry* it = LowerBound(key);
        SEmitterEntry* last = end();
        if (it == last || key < it->first)
            it = last;
        return it;
    }
};

struct CParticleEmitterDatabase {
    unsigned char SymbolMap[0x28];                 // +0x00 CSymbolMap + UsingSymbolMap
    CEmitterMap   Emitters;                        // +0x28
    CBankPointer  EmitterBank;                     // +0x38
    CEmitter* GetEmitterTemplate_00ae8a80(long handle, bool forceLoad);
};

CEmitter* CParticleEmitterDatabase::GetEmitterTemplate_00ae8a80(long handle, bool forceLoad)
{
    if (EmitterBank.Object) {
        NParticleEngine::CParticleEmitterInfo* info = EmitterBank->GetParticleEmitterInfo(handle);
        CEmitterPointer emitter;
        if (info->GetEmitterTemplate(emitter, forceLoad))
            return emitter.Data;
        return 0;
    }
    SEmitterEntry* it = Emitters.find(handle);
    if (it == Emitters.end())
        return 0;
    return it->second.Data;
}