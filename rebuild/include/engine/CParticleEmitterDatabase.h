#ifndef FABLE_ENGINE_CPARTICLEEMITTERDATABASE_H
#define FABLE_ENGINE_CPARTICLEEMITTERDATABASE_H
#include "engine/CSymbolMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
#include "fable_string.h"
// Layout: both original PDB type records and donor Update02F3F4C0;
// native B0DC20 member accesses use the original retail container sizes.
namespace NParticleEngine {
class CParticleEmitter;class CParticleDataBank;
class CParticleEmitterDatabase {
public:long GetEmitterTemplateHandleFromName(const CCharString&)const;
#ifdef FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE
 // Opt-in (chunk Q28, row 0x00AEB790): Ego_r.pdb / FableWin.pdb ?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@
 // QAEPAVCParticleEmitter@2@J_N@Z (retail 0x00AE89E0; the const overload QBEPBV..@J_N@Z also exists). Declaration only.
 CParticleEmitter* GetEmitterTemplate(long handle,bool start);   // 0x00AE89E0
#endif
#ifdef FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE_CONST
 // Opt-in (account C, 2026-12-27, row 0x00AE8A80): the const overload, Ego_r.pdb / FableWin.pdb ?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@
 // QBEPBVCParticleEmitter@2@J_N@Z; in FableWin.pdb it follows the other overload and precedes CreateEmitterTemplate, as in Fable.exe. Declaration only.
 const CParticleEmitter* GetEmitterTemplate(long handle,bool start) const;   // 0x00AE8A80
#endif
#ifdef FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DELETEEMITTERTEMPLATE
 // Opt-in (row 0x00AE8B50): ?DeleteEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEXJ@Z in Ego_r.pdb. Declaration only.
 void DeleteEmitterTemplate(long handle);                         // 0x00AE8B50
#endif
#ifdef FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL
 // NFB7 opt-in (row 0x00AECB80): Ego_r.pdb 0x00AB08C0 / FableWin.pdb 0x02EF8EB0 ??1CParticleEmitterDatabase@NParticleEngine@@QAE@XZ, out of line
 // in retail (callers: ??_G 0x00AECC10 and CCountedPointer<CParticleEmitterDatabase>::DeleteData 0x00AECCA0). Declaration only.
 ~CParticleEmitterDatabase();                                     // 0x00AECB80
#endif
protected:
 CSymbolMap SymbolMap;bool UsingSymbolMap;
 CVectorMap<long,CCountedPointer<CParticleEmitter>,CKeyPairCompareLess<long,CCountedPointer<CParticleEmitter> > > Emitters;
 CCountedPointer<CParticleDataBank> EmitterBank;long CurrentHandle;CCharString ParFilename,HeaderFilename;
};
}
#endif
