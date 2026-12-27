#ifndef FABLE_ENGINE_NPARTICLEENGINE_CPARTICLEEMITTERINFO_H
#define FABLE_ENGINE_NPARTICLEENGINE_CPARTICLEEMITTERINFO_H
// NParticleEngine::CParticleEmitterInfo (Ego_r.pdb, 12 bytes) and its nested CEmitterData (Ego_r.pdb / FableWin.pdb; RTTI base CResource;
// retail table 0x0129F354). Members, order and access from Ego_r.pdb; retail offsets from the landed rows 0x00AF1D90 (reads Data), 0x00AF16E0
// (writes Bank and Index) and 0x00AF19A0 (stores FileData, EmitterTemplate and Owner). Functions declared only.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CResource.h"
#include "engine/CCountedPointer.h"
#include "engine/CIVCountedPointer.h"
class CBankFileAsyncData;
namespace NParticleEngine {
class CParticleDataBank;
class CParticleEmitter;
class CParticleEmitterInfo {
public:
    class CEmitterData : public CResource {
    public:
        CEmitterData(CParticleEmitterInfo& owner);                       // 0x00AF19A0
#ifdef FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE   // opt-in (account C, 2026-12-27, row 0x00AF1480): declarations only, names from both PDBs
        void BeginLoading();                                             // 0x00AF1360
        void BuildEmitterTemplate();                                     // 0x00AF12A0
#endif
        // The destructor is the compiler's own (??_G 0x00AF1BD0, slot 0).
        virtual bool UnloadResource();                                   // slot 2 0x00AF1440
        CCountedPointer<CBankFileAsyncData> FileData;                    // +0x1c
        CCountedPointer<CParticleEmitter>   EmitterTemplate;             // +0x24
        CParticleEmitterInfo*               Owner;                       // +0x2c
    };
    CParticleEmitterInfo() : Bank(0), Index(0) { }
#ifdef FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE
    bool GetEmitterTemplate(CCountedPointer<CParticleEmitter>& emitter_template, bool force_load);   // 0x00AF1480
    void BeginLoading();                                                 // 0x00AF1550
#endif
    CIVCountedPointer<CEmitterData> Data;                                // +0x00
    CParticleDataBank*              Bank;                                // +0x04
    unsigned long                   Index;                               // +0x08
};
FABLE_STATIC_ASSERT_AT(33, sizeof(CParticleEmitterInfo) == 0xc);
FABLE_STATIC_ASSERT_AT(34, sizeof(CParticleEmitterInfo::CEmitterData) == 0x30);
}
#endif
