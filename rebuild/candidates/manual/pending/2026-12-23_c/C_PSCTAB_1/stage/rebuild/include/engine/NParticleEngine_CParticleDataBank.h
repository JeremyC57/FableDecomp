#ifndef FABLE_ENGINE_NPARTICLEENGINE_CPARTICLEDATABANK_H
#define FABLE_ENGINE_NPARTICLEENGINE_CPARTICLEDATABANK_H
// NParticleEngine::CParticleDataBank (Ego_r.pdb / FableWin.pdb, particle_data_bank.obj): the bank of particle emitters. Bases from Fable.exe:
// CBankFileAsync at +0 (table 0x0129F38C, 21 slots) and CResourceBank at +0x164 (table 0x0129F380, one slot). Members and their order from
// Ego_r.pdb; offsets as in Fable.exe (0x00AF1600 / 0x00AF1670: +0x1e0, +0x1ec, +0x210). Names, signatures and access from both PDBs.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#endif
#ifndef FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#endif
#include "engine/CBankFileAsync.h"
#include "engine/CResourceBank.h"
#include "engine/CArray.h"
#include "engine/CSymbolMap.h"
#include "engine/NParticleEngine_CParticleEmitterInfo.h"
class CBankFileDataTypeCount;
class CDataOutputStream;
namespace NParticleEngine {
class CParticleDataBank : public CBankFileAsync, public CResourceBank {
public:
    CParticleDataBank();                                                 // 0x00AF1670
    virtual ~CParticleDataBank();                                        // 0x00AF1600, slot 0 0x00AF21E0
    CParticleEmitterInfo* GetParticleEmitterInfo(unsigned long index);   // 0x00AF1280
    virtual void Close();                                                // slot 5 0x00AF15B0
protected:
    virtual unsigned long GetDataFormatVersion();                        // slot 8 0x00AF11E0
    virtual bool IsDiskFile(unsigned long, unsigned long);               // slot 17 0x00AF11F0
    virtual void NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>&);   // slot 10 0x00AF16E0
    // Slot 20: six parameters, the base's function in slot 16 has another list, so this one stands in a slot of its own.
    virtual void PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, unsigned long, CDataOutputStream&, CDataOutputStream&);   // 0x00AF1200
private:
    CArray<CParticleEmitterInfo> ParticleEmitters;                       // +0x1e0
    CSymbolMap                   GraphicSymbols;                         // +0x1ec
    CSymbolMap                   MeshSymbols;                            // +0x210
};
FABLE_STATIC_ASSERT(sizeof(CParticleDataBank) == 0x234);
}
#endif
