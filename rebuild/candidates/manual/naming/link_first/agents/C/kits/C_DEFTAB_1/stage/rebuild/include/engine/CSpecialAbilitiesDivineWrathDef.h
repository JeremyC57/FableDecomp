#ifndef FABLE_ENGINE_CSPECIALABILITIESDIVINEWRATHDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESDIVINEWRATHDEF_H
// NEW shared header (chunk 1008b, row 0x005EE49A CTCInventoryAbilities::IsAbleToUseAbility): the retail CSpecialAbilitiesDivineWrathDef.
// Ego_r.pdb gives it the same 22 members, in the same order and spelling and at the same offsets, as CSpecialAbilitiesUnholyPowerDef
// (ghidra_out/struct_layouts_egor.tsv, size 312 for both), so it is laid out as engine/CSpecialAbilitiesUnholyPowerDef.h (retail 0x100,
// 12-byte STLport vectors). The row reads EnvChangeSecs +0xB8 and StaminaCostPerSec +0xDC (0x005EE607..0x005EE625) under the def name
// "SPECIAL_ABILITIES_DIVINE_WRATH_DEF", exactly as it reads them from the unholy-power def.
// Needs FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_CCHARSTRING (engine/CDefString.h).
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesDivineWrathDef : public CParentDefClassBase {
public:
    std::vector<CDefString,std::allocator<CDefString> > StartPowerupSound;       // +0x3C
    std::vector<CDefString,std::allocator<CDefString> > LoopingPowerupSound;     // +0x48
    std::vector<CDefString,std::allocator<CDefString> > ReleaseSound;            // +0x54
    std::vector<CDefString,std::allocator<CDefString> > ReleaseLoopSound;        // +0x60
    std::vector<CDefString,std::allocator<CDefString> > FinishSound;             // +0x6C
    std::vector<CDefString,std::allocator<CDefString> > CancelSound;             // +0x78
    float RandomFactorForNumSecsBetweenDamageHit;                                  // +0x84
    std::vector<float,std::allocator<float> > NumSecsBetweenDamageHit;           // +0x88
    std::vector<float,std::allocator<float> > DamagePerHit;                      // +0x94
    std::vector<float,std::allocator<float> > DurationOfSpellSecs;               // +0xA0
    std::vector<float,std::allocator<float> > RadiusOfEffect;                    // +0xAC
    std::vector<float,std::allocator<float> > EnvChangeSecs;                     // +0xB8
    std::vector<float,std::allocator<float> > EnvReturnSecs;                     // +0xC4
    bool DoLifting;                                                              // +0xD0
    float VelocityOfLift;                                                        // +0xD4
    float DistanceToLift;                                                        // +0xD8
    std::vector<float,std::allocator<float> > StaminaCostPerSec;                 // +0xDC
    std::vector<float,std::allocator<float> > DamageTakenMultiplier;             // +0xE8
    float SmallRingRadius;                                                       // +0xF4
    float LargeRingRadius;                                                       // +0xF8
#ifdef FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CSpecialAbilitiesDivineWrathDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004608A8 CSpecialAbilitiesDivineWrathDef::Alloc): declarations only, no layout change.
    // ??0CSpecialAbilitiesDivineWrathDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00458033; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CSpecialAbilitiesDivineWrathDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CSpecialAbilitiesDivineWrathDef@@UAEXAAVCPersistContext@@@Z 0x004656DF (FableWin.pdb name set only: one PDB)
    //   ?Copy@CSpecialAbilitiesDivineWrathDef@@UAEXPBVCDefClassBase@@@Z 0x00460652 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CSpecialAbilitiesDivineWrathDef@@UAEKXZ 0x004580EF (FableWin.pdb name set only: one PDB)
public:
    CSpecialAbilitiesDivineWrathDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_DTOR_DECL
    // Opt-in (row 0x00458033): the destructor ??1CSpecialAbilitiesDivineWrathDef@@UAE@XZ 0x00458111 (Ego_r.pdb 0x00462F61, FableWin.pdb 0x01947A01) stays a call in the deleting destructor, slot 0, as in Fable.exe.
    // Declaration only; slot 0 is the base's.
public:
    virtual ~CSpecialAbilitiesDivineWrathDef();
#endif
};
#endif
