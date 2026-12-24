#ifndef FABLE_ENGINE_CHEROEXPERIENCEDEF_H
#define FABLE_ENGINE_CHEROEXPERIENCEDEF_H
// Retail opt-in (Codex pass 17): raw Ego_r class has eleven STLport containers, each four bytes smaller in retail.
#include "engine/CSubDefClassBase.h"
#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#include "engine/CHeroStatIncreaseData.h"
#include "engine/EDamageAttribute.h"
#endif
#ifdef FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#include "engine/CHeroStatIncreaseData.h"
#include "engine/EDamageAttribute.h"
#include "engine/CDefString.h"
#include "engine/CComboMultiplierData.h"
#include "engine/CAttackHistoryCombo.h"
#include "stlport/fable_containers.h"
class CPersistContext;
#endif
class CHeroExperienceDef:public CSubDefClassBase {public:
#ifdef FABLE_RETAIL_CHEROEXPERIENCEDEF_STATGETTYPENAME
 // Opt-in (B24B5, row 0x00839940 CThingGameObject::OnHit): ?StatGetTypeName@CHeroExperienceDef@@SI?AVCCharString@@XZ, the class literal
 // GetSubDef<CHeroExperienceDef> (Ego_r 0x0058AB00, retail 0x006DAA90) builds. No layout change.
 static CCharString __fastcall StatGetTypeName() { return CCharString("CHeroExperienceDef", -1); }
#endif
#if defined(FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER)
 // Retail opt-in (wf16 row 0x006D8F10 CHeroExperienceDef::Transfer): the real STLport member types (Ego_r.pdb) and the slot-18 override
 // ?Transfer@CHeroExperienceDef@@UAEXAAVCPersistContext@@@Z (Ego_r.pdb / FableWin.pdb, vtable 0x0124390C slot 18).
 std::vector<long> ExperienceLevelThresholds,HeroLevelTitles,FallbackMultipliers;
 std::map<long,CDefString> SoundIntensityThresholds;
 std::map<long,CComboMultiplierData> ComboMultiplierMap;
 float ExperienceMultiplierParamPerUnitComboMultiplier,ExperienceMultiplierRegionChangeMultiplier;
 std::map<long,CDefString> ComboMultiplierIncrease,ComboMultiplierLock,ComboMultiplierLost,ComboMultiplierRunningHitsIncrease;
 std::map<EDamageAttribute,CHeroStatIncreaseData> StatIncreasePerHitType;
 std::vector<CAttackHistoryCombo> AttackHistoryCombos;
 virtual void Transfer(CPersistContext&);
#elif defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT)
 // Retail opt-in (Codex pass21): original map type proven by both PDBs and native OnHit accesses.
 unsigned char ExperienceLevelThresholds[12],HeroLevelTitles[12],FallbackMultipliers[12];
 unsigned char SoundIntensityThresholds[12],ComboMultiplierMap[12];
 float ExperienceMultiplierParamPerUnitComboMultiplier,ExperienceMultiplierRegionChangeMultiplier;
 unsigned char ComboMultiplierIncrease[12],ComboMultiplierLock[12],ComboMultiplierLost[12],ComboMultiplierRunningHitsIncrease[12];
 std::map<EDamageAttribute,CHeroStatIncreaseData> StatIncreasePerHitType;
 unsigned char AttackHistoryCombos[12];
#elif defined(FABLE_RETAIL_CHEROEXPERIENCEDEF_LEVELTITLES)
 // Opt-in (ED2, 2026-12-23, row 0x006D7960 CTCHeroExperience::GetFullHeroTitle): the three leading std::vector<long> of the TRANSFER
 // variant (Ego_r.pdb); the rest as in the default. Same size. Needs stlport/fable_containers.h.
 std::vector<long> ExperienceLevelThresholds,HeroLevelTitles,FallbackMultipliers;
 unsigned char SoundIntensityThresholds[12],ComboMultiplierMap[12];
 float ExperienceMultiplierParamPerUnitComboMultiplier,ExperienceMultiplierRegionChangeMultiplier;
 unsigned char ComboMultiplierIncrease[12],ComboMultiplierLock[12],ComboMultiplierLost[12],ComboMultiplierRunningHitsIncrease[12],StatIncreasePerHitType[12],AttackHistoryCombos[12];
#else
 unsigned char ExperienceLevelThresholds[12],HeroLevelTitles[12],FallbackMultipliers[12];
 unsigned char SoundIntensityThresholds[12],ComboMultiplierMap[12];
 float ExperienceMultiplierParamPerUnitComboMultiplier,ExperienceMultiplierRegionChangeMultiplier;
 unsigned char ComboMultiplierIncrease[12],ComboMultiplierLock[12],ComboMultiplierLost[12],ComboMultiplierRunningHitsIncrease[12],StatIncreasePerHitType[12],AttackHistoryCombos[12];
#endif
#ifdef FABLE_RETAIL_CHEROEXPERIENCEDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x004EBA68: ?GetSizeofClass@CHeroExperienceDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CHEROEXPERIENCEDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004EBAE7 CHeroExperienceDef::Alloc): the static allocator ?Alloc@CHeroExperienceDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CHEROEXPERIENCEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004EBAE7 CHeroExperienceDef::Alloc): declarations only, no layout change.
    // ??0CHeroExperienceDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004EB9E8; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CHeroExperienceDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Copy@CHeroExperienceDef@@UAEXPBVCDefClassBase@@@Z 0x004F9145 (Ego_r.pdb + FableWin.pdb)
public:
    CHeroExperienceDef();
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(45, sizeof(CHeroExperienceDef)==0xb4);
#endif
