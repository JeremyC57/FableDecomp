#ifndef FABLE_ENGINE_CSPECIALABILITIESBULLETTIMEDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESBULLETTIMEDEF_H
// Retail class (Codex pass 12 row 0x008EDFF0, header wave 2026-11-03): RTTI base CParentDefClassBase (packed, 0x39), members in
// Ego_r.pdb order and spelling (ghidra_out/struct_layouts_egor.tsv, all 42 checked) with 12-byte STLport vectors; the
// CWillButtonHelperTimer ctor 0x008EDFF0 reads LevelUpTimings through CDefinitionManager::GetDef (graded RELOCATION_MATCH).
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesBulletTimeDef : public CParentDefClassBase {
public:
    float SlowTimeDuration[4];
    long BulletTimeSlowdownMultiplier[4];
    float LevelUpTimings[3];
    float CamDist[4];
    float CamHeight[4];
    float CamFOV[4];
    float CamSwitchTime[4];
    float CastCamDist;
    float CastCamHeight;
    float CastCamFOV;
    float CastCamSwitchTime;
    CDefString ChargeSound;
    CDefString PowerUp1Sound;
    CDefString PowerUp2Sound;
    CDefString PowerUp3Sound;
    CDefString InitSound;
    CDefString LoopSound;
    CDefString EndSound;
    C3DVector RadialBlurThresholdCol;
    float RadialBlurLength;
    C3DVector RadialBlurIntensityCol;
    float RadialBlurFade;
    float RadialBlurRange;
    float RadialBlurTwist;
    float RadialBlurFadeTimeSecs;
    C3DVector DamageRadialBlurThresholdCol;
    float DamageRadialBlurLength;
    C3DVector DamageRadialBlurIntensityCol;
    float DamageRadialBlurFade;
    float DamageRadialBlurRange;
    float DamageRadialBlurTwist;
    float DamageRadialBlurFadeTimeSecs;
    float HeroCombatSlowness;
    std::vector<float,std::allocator<float> > ScreenFilterAlpha;
    std::vector<float,std::allocator<float> > ScreenFilterSaturation;
    std::vector<float,std::allocator<float> > ScreenFilterContrast;
    std::vector<float,std::allocator<float> > ScreenFilterBrightness;
    std::vector<float,std::allocator<float> > ScreenFilterTintR;
    std::vector<float,std::allocator<float> > ScreenFilterTintG;
    std::vector<float,std::allocator<float> > ScreenFilterTintB;
    float ScreenFilterFadeInSecs;
    float ScreenFilterFadeOutSecs;
#ifdef FABLE_RETAIL_CSPECIALABILITIESBULLETTIMEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CSpecialAbilitiesBulletTimeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESBULLETTIMEDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for CSpecialAbilitiesBulletTimeDef::Copy 0x0045FABC, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x0045FAC1). ?Copy@CSpecialAbilitiesBulletTimeDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x0045FABC (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4CSpecialAbilitiesBulletTimeDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x0045FAC1.
public:
    virtual void Copy(const CDefClassBase*);
    CSpecialAbilitiesBulletTimeDef& operator=(const CSpecialAbilitiesBulletTimeDef&);
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESBULLETTIMEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045FD35 CSpecialAbilitiesBulletTimeDef::Alloc): declarations only, no layout change.
    // ??0CSpecialAbilitiesBulletTimeDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00457537; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CSpecialAbilitiesBulletTimeDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CSpecialAbilitiesBulletTimeDef@@UAEXAAVCPersistContext@@@Z 0x00464DB5 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CSpecialAbilitiesBulletTimeDef@@UAEKXZ 0x004575DA (Ego_r.pdb + FableWin.pdb)
public:
    CSpecialAbilitiesBulletTimeDef();
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
