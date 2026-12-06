#ifndef FABLE_RETAIL_ASSASSIN_DEF_H
#define FABLE_RETAIL_ASSASSIN_DEF_H
#include "engine/CParentDefClassBase.h"
class CSpecialAbilitiesAssassinRushDef : public CParentDefClassBase {
public:
    float         DistanceAwayFromtargetToAssassinRushTo;    // +0x3c
    float         SafeCollideRadiusPercentage;               // +0x40
    float         DistFromFloor;                             // +0x44
    float         AssassinStartSeconds;                      // +0x48
    float         AssassinEndSeconds;                        // +0x4c
    float         AssassinThreshold;                         // +0x50
    float         AssassinLength;                            // +0x54
    float         AssassinIntensity;                         // +0x58
    float         AssassinFade;                              // +0x5c
    float         AssassinRange;                             // +0x60
    float         AssassinTwist;                             // +0x64
    float         RunSpeed;                                  // +0x68
    float         TrailDelaySecs;                            // +0x6c
    float         SlowTimeLength;                            // +0x70
    long          AssassinAlpha;                             // +0x74
    long          SlowTimeMultiplier;                        // +0x78
    float         RushDelay;                                 // +0x7c
    std::vector<float> DashDistance;
#ifdef FABLE_RETAIL_CSPECIALABILITIESASSASSINRUSHDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0045F617 CSpecialAbilitiesAssassinRushDef::Alloc): the static allocator ?Alloc@CSpecialAbilitiesAssassinRushDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESASSASSINRUSHDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045F617 CSpecialAbilitiesAssassinRushDef::Alloc): declarations only, no layout change.
    // ??0CSpecialAbilitiesAssassinRushDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00457073; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CSpecialAbilitiesAssassinRushDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CSpecialAbilitiesAssassinRushDef@@UAEXAAVCPersistContext@@@Z 0x00464BE9 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CSpecialAbilitiesAssassinRushDef@@UAEXPBVCDefClassBase@@@Z 0x0045F585 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CSpecialAbilitiesAssassinRushDef@@UAEKXZ 0x00457095 (FableWin.pdb name set only: one PDB)
public:
    CSpecialAbilitiesAssassinRushDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(25, sizeof(CSpecialAbilitiesAssassinRushDef)==0x8c);
#endif
