#ifndef FABLE_ENGINE_CSPECIALABILITIESBERSERKDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESBERSERKDEF_H
// Retail class (Codex pass 12 row 0x008EDFF0, header wave 2026-11-03): RTTI base CParentDefClassBase (packed, 0x39), members in
// Ego_r.pdb order and spelling (ghidra_out/struct_layouts_egor.tsv, all 47 checked) with 12-byte STLport vectors; the
// CWillButtonHelperTimer ctor 0x008EDFF0 reads LevelUpTimings through CDefinitionManager::GetDef (graded RELOCATION_MATCH).
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesBerserkDef : public CParentDefClassBase {
public:
    float SpeedMultiplier;
    long FramesToFadeOut;
    float LowerBerserkPercent;
    float TimeForThemeTransition;
    float BlurCenterFromFloor;
    float BerserkThreshold;
    float BerserkLength;
    float BerserkIntensity;
    float BerserkFade;
    float BerserkRange;
    float BerserkTwist;
    float TimeForRadialBlurToFadeOut;
    float CameraStartDist;
    float CameraEndDist;
    float CameraStartDeltaHeight;
    float CameraEndDeltaHeight;
    std::vector<float,std::allocator<float> > BerserkDuration;
    std::vector<float,std::allocator<float> > BerserkDamageToEnemyMultiplier;
    float BerserkDamageToEnemyMultiplierAdditionPerHit;
    std::vector<float,std::allocator<float> > BerserkDamageToMeMultiplier;
    std::vector<float,std::allocator<float> > MaxIncreaseInStrength;
    std::vector<float,std::allocator<float> > BerserkScale;
    float BerserkBlastRadius;
    std::vector<float,std::allocator<float> > CamDist;
    std::vector<float,std::allocator<float> > CamHeight;
    std::vector<float,std::allocator<float> > CamFOV;
    std::vector<float,std::allocator<float> > CamSwitchTime;
    std::vector<float,std::allocator<float> > RumbleLevel;
    std::vector<float,std::allocator<float> > RumbleSmoothness;
    std::vector<float,std::allocator<float> > RumbleAttack;
    std::vector<float,std::allocator<float> > RumbleDecay;
    float RumbleReleaseLevelDelta;
    float RumbleReleaseSmoothnessDelta;
    float RumbleReleaseAttackDelta;
    float RumbleReleaseDecayDelta;
    float CrazyActionRadius;
    float CrazyActionDamage;
    std::vector<float,std::allocator<float> > DecapitateMaxProb;
    float TargetNearestEnemyDistance;
    long WeaponTrailAttack;
    long WeaponTrailKnockDown;
    std::vector<float,std::allocator<float> > LevelUpTimings;
    std::vector<long,std::allocator<long> > TintColorR;
    std::vector<long,std::allocator<long> > TintColorG;
    std::vector<long,std::allocator<long> > TintColorB;
    bool CanBlockWhileBerserked;
    float CrazyIdleIntervalSecs;
#ifdef FABLE_RETAIL_CSPECIALABILITIESBERSERKDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CSpecialAbilitiesBerserkDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESBERSERKDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for CSpecialAbilitiesBerserkDef::Copy 0x0045F84F, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x0045F854). ?Copy@CSpecialAbilitiesBerserkDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x0045F84F (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4CSpecialAbilitiesBerserkDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x0045F854.
public:
    virtual void Copy(const CDefClassBase*);
    CSpecialAbilitiesBerserkDef& operator=(const CSpecialAbilitiesBerserkDef&);
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESBERSERKDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045FAA3 CSpecialAbilitiesBerserkDef::Alloc): declarations only, no layout change.
    // ??0CSpecialAbilitiesBerserkDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004572CE; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CSpecialAbilitiesBerserkDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CSpecialAbilitiesBerserkDef@@UAEXAAVCPersistContext@@@Z 0x0046A2FC (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CSpecialAbilitiesBerserkDef@@UAEKXZ 0x004573DB (Ego_r.pdb + FableWin.pdb)
public:
    CSpecialAbilitiesBerserkDef();
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
