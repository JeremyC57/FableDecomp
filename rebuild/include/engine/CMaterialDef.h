#ifndef FABLE_ENGINE_CMATERIALDEF_H
#define FABLE_ENGINE_CMATERIALDEF_H
// Original classes/signatures: both PDB type records in evidence/00839940.
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CBlendedParticleEffectSet;
class CMaterialDef:public CParentDefClassBase {public:
 static CCharString FABLE_FASTCALL StatGetTypeName();
 long FirstHitSound,LastHitSound;
 float OnHitRumbleLevel,OnHitRumbleFalloff;
 bool DeflectAllHits,IsDiggable;
 std::vector<long> SlideFootParticleEffect,SwordHitParticleEffect,KnockdownHitFloorParticleEffect,WindBlowDustEffect,BerserkedSwordHitParticleEffect;
 std::map<long,CBlendedParticleEffectSet> BlendedSwordHitEffects;
#ifdef FABLE_RETAIL_CMATERIALDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CMaterialDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CMATERIALDEF_SWORDHITEFFECTS
// AUTH24 opt-in (2026-11-22, row 0x00839420 NThingHelpers::CreateEffectOnHit): Ego_r.pdb + FableWin.pdb
// ?GetBlendedSwordHitEffect@CMaterialDef@@QBE_NJMAAJ0AAM@Z (retail 0x008EE790, landed), ?GetRandomBerserkedSwordHitParticleEffect@CMaterialDef@@QBEJXZ
// (0x008EE720, landed) and ?GetRandomSwordHitParticleEffect@CMaterialDef@@QBEJXZ (0x008EE600, landed). Declarations only; no layout change.
public: bool GetBlendedSwordHitEffect(long region_def_index, float delta_health, long& from_effect_id, long& to_effect_id, float& interpolate) const;
public: long GetRandomBerserkedSwordHitParticleEffect() const;
public: long GetRandomSwordHitParticleEffect() const;
#endif
#ifdef FABLE_RETAIL_CMATERIALDEF_GETRANDOMSLIDEFOOTPARTICLEEFFECT
// NF49 opt-in (2026-11-17, row 0x008F7950 NCombatActionHelpers::CreateDustEffectForCreature): Ego_r.pdb
// ?GetRandomSlideFootParticleEffect@CMaterialDef@@QBEJXZ (retail 0x008EE5A0, landed; labels_familypass6 L093). Declaration only; no layout change.
public: long GetRandomSlideFootParticleEffect() const;
#endif
#ifdef FABLE_RETAIL_CMATERIALDEF_GETRANDOMWINDBLOWINGDUSTEFFECT
// MC2 opt-in (2026-12-19, row 0x007A56B0 CTCForcePushPower::FrameUpdate): Ego_r.pdb + FableWin.pdb ?GetRandomWindBlowingDustEffect@CMaterialDef@@QBEJXZ
// (retail 0x008EE6C0, landed). Declaration only; no layout change.
public: long GetRandomWindBlowingDustEffect() const;
#endif
#ifdef FABLE_RETAIL_CMATERIALDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00455D22: ?GetSizeofClass@CMaterialDef@@UAEKXZ (Ego_r.pdb + FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CMATERIALDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045C2CA CMaterialDef::Alloc): declarations only, no layout change.
    // ??0CMaterialDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00455CD1; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CMaterialDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CMaterialDef@@UAEXAAVCPersistContext@@@Z 0x0046923D (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CMaterialDef@@UAEXPBVCDefClassBase@@@Z 0x0045C10D (Ego_r.pdb + FableWin.pdb)
public:
#ifndef FABLE_RETAIL_CMATERIALDEF_IMPLICIT_CTOR
    CMaterialDef();
#endif
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
// Layout: original parent base, native OnHit reads +44/+48; six STL containers contract by4bytes.
FABLE_STATIC_ASSERT_AT(17, offsetof(CMaterialDef,OnHitRumbleLevel)==0x44);
FABLE_STATIC_ASSERT_AT(18, sizeof(CMaterialDef)==0x98);
#endif
