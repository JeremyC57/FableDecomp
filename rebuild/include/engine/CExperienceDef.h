#ifndef FABLE_ENGINE_CEXPERIENCEDEF_H
#define FABLE_ENGINE_CEXPERIENCEDEF_H
#ifdef FABLE_RETAIL_CEXPERIENCEDEF_PASS22
// Retail opt-in (Codex pass22): original FableWin TPI0x30747 and native orb members+0x28..0x44.
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_map.h"
class CExperienceDef : public CSubDefClassBase {
public:
 static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CExperienceDef",-1); }
 long OrbCombiningParticleEffect;
 std::map<long,float> ParticleScalesPerExperiencePoints;
 std::map<long,long> PickupParticleEffectsPerExperiencePoints;
 std::map<long,float> LifeTimeForDistanceThresholds;
#ifdef FABLE_RETAIL_CEXPERIENCEDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E27AE CExperienceDef::Alloc): the static allocator ?Alloc@CExperienceDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CEXPERIENCEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004E27AE CExperienceDef::Alloc): declarations only, no layout change.
    // ??0CExperienceDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004E0860; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CExperienceDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CExperienceDef@@UAEXAAVCPersistContext@@@Z 0x004E5011 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CExperienceDef@@UAEXPBVCDefClassBase@@@Z 0x004E4D83 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CExperienceDef@@UAEKXZ 0x004E088A (FableWin.pdb name set only: one PDB)
public:
    CExperienceDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(16, offsetof(CExperienceDef,OrbCombiningParticleEffect)==0x28);
FABLE_STATIC_ASSERT_AT(17, offsetof(CExperienceDef,LifeTimeForDistanceThresholds)==0x44);
FABLE_STATIC_ASSERT_AT(18, sizeof(CExperienceDef)==0x50);
#endif
#endif
