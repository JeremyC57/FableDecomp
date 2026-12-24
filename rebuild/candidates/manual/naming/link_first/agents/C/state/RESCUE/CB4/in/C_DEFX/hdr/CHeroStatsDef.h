#ifndef FABLE_ENGINE_CHEROSTATSDEF_H
#define FABLE_ENGINE_CHEROSTATSDEF_H
// CHeroStatsDef (chunk 849, row 0x0057E2F1 CTCHeroStats::OnSerialise): Ego_r.pdb members and order (struct_layouts_egor.tsv, PDB
// sizeof 0x164) on the retail containers (STLport vector 0xC) and the packed 0x39-byte CParentDefClassBase, so the first member
// lands at +0x3C and sizeof is 0x138. Retail evidence: OnSerialise reads MaximumStamina at +0x3C (0x0057E448 `mov eax,[eax+0DCh] ;
// mov eax,[eax+3Ch]`), and the landed 0x0057DE14 ApplyPenaltyForDeath reads RenownLossOnDeath +0x54 / MoneyLossOnDeath +0x58 (each
// 4 below the PDB, as here). Container members are opaque bytes with their real type in the comment.
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS   // opt-in (row 0x004560E1): every table as the STLport vector of its Ego_r.pdb type; same offsets
#define FABLE_RETAIL_CHEROSTATSDEF_APPEARANCESCALING
#define FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS
#define FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
#define FABLE_RETAIL_HUD_STAMINA_PASS30
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_APPEARANCESCALING
class CAppearanceModifierScalingDef;
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_HUD_STAMINA_PASS30
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
#include "engine/CAbilityTrackDef.h"
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS
#include "stlport/fable_containers.h"
#endif
class CHeroStatsDef : public CParentDefClassBase {
public:
    long          MaximumStamina;                                // +0x3c
    float         NumberOfSecondsAfterUseStaminaStartsRefilling; // +0x40
    float         NumberOfSecondsAfterChangeHealthStartsRefilling; // +0x44
    float         NumberOfSecondsBetweenHealthRefills;           // +0x48
    long          StaminaToRegainPerSecond;                      // +0x4c
    long          HealthToRegainPerRefill;                       // +0x50
    long          RenownLossOnDeath;                             // +0x54
    long          MoneyLossOnDeath;                              // +0x58
    long          MaximumMoney;                                  // +0x5c
    long          MaximumExpToSpend;                             // +0x60
    long          ExpToSpendAtWhichToDisplayTutorial;            // +0x64
    float         MinAge;                                        // +0x68
    float         MaxAge;                                        // +0x6c
#ifdef FABLE_RETAIL_CHEROSTATSDEF_APPEARANCESCALING
    std::vector<CAppearanceModifierScalingDef> AppearanceModifierScaling;
#else
    unsigned char AppearanceModifierScaling[0xc];                // +0x70 vector<CAppearanceModifierScalingDef>
#endif
    float         AmountFatnessIncreasesPerPointOfOverEating;    // +0x7c
    float         NumberOfMinutesBetweenFatnessReductions;       // +0x80
    float         AmountFatnessDecreasesPerReduction;            // +0x84
    float         DrinkAffectMultiplierMultiplier;               // +0x88
    long          MinVomitTime;                                  // +0x8c
    long          MaxVomitTime;                                  // +0x90
    long          MinTimeBeforeVomiting;                         // +0x94
    long          MaxTimeBeforeVomiting;                         // +0x98
    float         PintsOfSobrietyPerSecondOfPuke;                // +0x9c
    float         PintsToDrunk;                                  // +0xa0
    float         PintsToVomit;                                  // +0xa4
    float         AlcoholAbsorbtionPerSecond;                    // +0xa8
#ifdef FABLE_RETAIL_CHEROSTATSDEF_RENOWNLEVELS
    // Opt-in (kit P2_HS_2, rows 0x0057AAD9 CTCHeroStats::GetPercentageThroughRenownLevel / 0x0057AB6A GetMaxBoastingCrowdForRenownLevel):
    // the renown tables as Ego_r.pdb types them (STLport vector<long>, 0xC: size() at 0x0057AAEE `mov edx,[eax+0B0h] ; add eax,0ACh ; sub edx,[eax] ; sar edx,2`). No layout change.
    std::vector<long> RenownLevelCosts;                          // +0xac
#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS
    std::vector<long> RenownLevelMaxFollowers;
#else
    unsigned char RenownLevelMaxFollowers[0xc];                  // +0xb8 vector<long>
#endif
    std::vector<long> RenownLevelMaxBoastingCrowd;               // +0xc4
#else
    unsigned char RenownLevelCosts[0xc];                         // +0xac vector<long>
    unsigned char RenownLevelMaxFollowers[0xc];                  // +0xb8 vector<long>
    unsigned char RenownLevelMaxBoastingCrowd[0xc];              // +0xc4 vector<long>
#endif
    long          MaxMorality;                                   // +0xd0
    long          MaxMoralityAsChild;                            // +0xd4
    float         MaxExtraMaxHitPoints;                          // +0xd8
    long          MaxExtraMaxStaminaPoints;                      // +0xdc
    long          MoralityChangeOnTheftFromHome;                 // +0xe0
    long          MoralityChangeOnTheftFromShop;                 // +0xe4
    long          MoralityChangeOnPicklock;                      // +0xe8
    long          MoralityChangeOnVandalism;                     // +0xec
#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS
    std::vector<float> TradeSkillForGuileLevel;
#else
    unsigned char TradeSkillForGuileLevel[0xc];                  // +0xf0 vector<float>
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
    std::vector<CAbilityTrackDef> StatLevels;
#else
    unsigned char StatLevels[0xc];                               // +0xfc vector<CAbilityTrackDef>
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS
    std::vector<float> MaxHitPointsPerHealthLevel;
#else
    unsigned char MaxHitPointsPerHealthLevel[0xc];               // +0x108 vector<float>
#endif
#ifdef FABLE_RETAIL_HUD_STAMINA_PASS30
    std::vector<long> MaxStaminaPointsPerMagicPowerLevel;        // +0x114
#else
    unsigned char MaxStaminaPointsPerMagicPowerLevel[0xc];       // +0x114 vector<long>
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS
    std::vector<float> SoundDistanceMultiplierPerStealthLevel;
#else
    unsigned char SoundDistanceMultiplierPerStealthLevel[0xc];   // +0x120 vector<float>
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_VECTORS
    std::vector<float> VisibilityMultiplierPerStealthLevel;
#else
    unsigned char VisibilityMultiplierPerStealthLevel[0xc];      // +0x12c vector<float>
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CHeroStatsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045CBE6 CHeroStatsDef::Alloc): declarations only, no layout change.
    // ??0CHeroStatsDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004560E1; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CHeroStatsDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CHeroStatsDef@@UAEXAAVCPersistContext@@@Z 0x00479CBA (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CHeroStatsDef@@UAEXPBVCDefClassBase@@@Z 0x0047812D (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CHeroStatsDef@@UAEKXZ 0x0045617C (Ego_r.pdb + FableWin.pdb)
public:
    CHeroStatsDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CHEROSTATSDEF_DTOR_DECL
    // Opt-in (row 0x004560E1): the destructor ??1CHeroStatsDef@@UAE@XZ 0x0045619E (Ego_r.pdb 0x00472160, FableWin.pdb 0x019364FF) stays a call in the deleting destructor, slot 0, as in Fable.exe.
    // Declaration only; slot 0 is the base's.
public:
    virtual ~CHeroStatsDef();
#endif
};
FABLE_STATIC_ASSERT_AT(71, sizeof(CHeroStatsDef) == 0x138);
#endif
