#ifndef FABLE_ENGINE_CAPPEARANCEMODIFIERDEF_H
#define FABLE_ENGINE_CAPPEARANCEMODIFIERDEF_H
#include "engine/CSubDefClassBase.h"
#ifdef FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CAppearanceModifierGraphics.h"
#endif
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_containers.h"
class CAppearanceModifierScalingDef;
#ifdef FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#include "fable_string.h"
#endif
class CAppearanceModifierDef:public CSubDefClassBase {
public:
#ifdef FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
    // Per-TU opt-in (agentCLO 2026-11-10, row 0x005B8743): FableWin.pdb ?StatGetTypeName@CAppearanceModifierDef@@SI?AVCCharString@@XZ,
    // inline in the release build; the "CAppearanceModifierDef" literal the landed GetSubDef<CAppearanceModifierDef> 0x0057FF92 passes.
    static CCharString __fastcall StatGetTypeName() { return CCharString("CAppearanceModifierDef", -1); }
#endif
#ifdef FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#ifdef FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN
    CAppearanceModifierDef& operator=(const CAppearanceModifierDef&);
#endif
#if defined(FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN) || defined(FABLE_RETAIL_HERO_HIDDEN_MATERIALS)
    std::vector<CCharString> HideMaterials;
#else
    unsigned char HideMaterials[12];
#endif
    CAppearanceModifierGraphics MorphGraphics;long CoversBodyAreaFlags;bool IsRemoveable;long HeroSuit;EClothingSuitPart SuitPart;long AppearanceType;
#else
    unsigned char HideMaterials[12],MorphGraphics[12];long CoversBodyAreaFlags;bool IsRemoveable;long HeroSuit;EClothingSuitPart SuitPart;long AppearanceType;
#endif
    float SoundRadiusMultiplier,VisibilityMultiplier;long ArmourDefIndex;float OveralProtectionWeighting,Scariness,Attractiveness,Goodstrength;
    float GetTypeBalancedAttractiveness(const std::vector<CAppearanceModifierScalingDef>&)const;
    float GetTypeBalancedScariness(const std::vector<CAppearanceModifierScalingDef>&)const;
    float GetTypeBalancedGoodstrength(const std::vector<CAppearanceModifierScalingDef>&)const;
#ifdef FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CAppearanceModifierDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004563E8 CAppearanceModifierDef::Alloc): declarations only, no layout change.
    // ??0CAppearanceModifierDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004546AF; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CAppearanceModifierDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CAppearanceModifierDef@@UAEXAAVCPersistContext@@@Z 0x0046FC51 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CAppearanceModifierDef@@UAEXPBVCDefClassBase@@@Z 0x0045CBFF (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CAppearanceModifierDef@@UAEKXZ 0x004546D5 (FableWin.pdb name set only: one PDB)
public:
    CAppearanceModifierDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CAppearanceModifierDef)==0x70);
FABLE_STATIC_ASSERT_AT(24, offsetof(CAppearanceModifierDef,SuitPart)==0x4c);
#endif
