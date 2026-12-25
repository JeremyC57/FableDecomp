#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEGUILDMASTERPOWERUPSHIELD_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEGUILDMASTERPOWERUPSHIELD_H
// New header (chunk Q3, rows 0x008E20F0 Shield / 0x008E24F0 Speed FrameUpdate): NCreatureMode::CModeGuildmasterPowerUpShield and
// CModeGuildmasterPowerUpSpeed : CModeStandBase (Ego_r.pdb layout, ghidra_out/struct_layouts_egor.tsv: base 0x68, Filter +0x68,
// Timer +0x74, LightningBeamParticleEmitters +0x78, then with the retail 12-byte STLport vector Guards +0x84; sizeof 0x90).
// Member functions: Ego_r.pdb spellings (?FrameUpdate@CModeGuildmasterPowerUpShield@NCreatureMode@@UAEXXZ, slot 3, Shield vtable
// 0x012685F0 cell 0x012685FC; Speed vtable cell 0x01268630). Needs FABLE_RETAIL_CMODEBASE_VIRTUALS, FABLE_RETAIL_CMODESTANDBASE and
// FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingAICreature;
namespace NCreatureMode {
class CModeGuildmasterPowerUpShield : public CModeStandBase {
public:
#ifdef FABLE_RETAIL_NCREATUREMODE_ALLOC
    // Opt-in (row 0x0073B130 CTCCreatureModeManager::RegisterModes): FableWin.pdb ?Alloc@CModeGuildmasterPowerUpShield@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z.
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& owner);
#endif
    CModeGuildmasterPowerUpShield(CThing& thing);
    CModeGuildmasterPowerUpShield(CThing& thing, float time);
#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSHIELD_PASS22_IMPLICIT_DTOR
    // Retail opt-in (Codex pass22): no leading vptr store at00743600; implicit destructor.
    // Native012685F0 slot4 / FableWin024BEBF0 prove this filter override.
    virtual const CAnimFilterBase& GetAnimFilter() const;
#else
    virtual ~CModeGuildmasterPowerUpShield();
#endif
    virtual unsigned long GetType() const;
    virtual void FrameUpdate();                                          // 0x008E20F0
    virtual void OnActivate();                                           // 0x008E0060
    virtual void OnDeactivate();                                         // 0x008D7A90
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    long Timer;                                                          // +0x74
    std::vector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters;   // +0x78
    std::vector<CIntelligentPointer<CThingAICreature> > Guards;          // +0x84
    static void CheckRetailLayout();
};
inline void CModeGuildmasterPowerUpShield::CheckRetailLayout() {
    FABLE_STATIC_ASSERT_AT(37, sizeof(CModeGuildmasterPowerUpShield) == 0x90);
    FABLE_STATIC_ASSERT_AT(38, offsetof(CModeGuildmasterPowerUpShield, Timer) == 0x74);
    FABLE_STATIC_ASSERT_AT(39, offsetof(CModeGuildmasterPowerUpShield, Guards) == 0x84);
}
class CModeGuildmasterPowerUpSpeed : public CModeStandBase {
public:
#ifdef FABLE_RETAIL_NCREATUREMODE_ALLOC
    // Opt-in (row 0x0073B130 CTCCreatureModeManager::RegisterModes): FableWin.pdb ?Alloc@CModeGuildmasterPowerUpSpeed@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z.
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& owner);
#endif
    CModeGuildmasterPowerUpSpeed(CThing& thing);
    CModeGuildmasterPowerUpSpeed(CThing& thing, float time);
#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSPEED_IMPLICIT_DTOR
    // Opt-in (account C, 2026-12-24, row 0x00742E60, which emits the class table 0x01268624): slot 4 0x00742F10 (Ego_r.pdb + FableWin.pdb), and no user-declared destructor, as for the Shield class above. Same layout.
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00742F10
#else
    virtual ~CModeGuildmasterPowerUpSpeed();
#endif
    virtual unsigned long GetType() const;
    virtual void FrameUpdate();                                          // 0x008E24F0
    virtual void OnActivate();
    virtual void OnDeactivate();                                         // 0x008D7B20
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    long Timer;                                                          // +0x74
    std::vector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters;   // +0x78
    std::vector<CIntelligentPointer<CThingAICreature> > Guards;          // +0x84
    static void CheckRetailLayout();
};
inline void CModeGuildmasterPowerUpSpeed::CheckRetailLayout() {
    FABLE_STATIC_ASSERT_AT(62, sizeof(CModeGuildmasterPowerUpSpeed) == 0x90);
    FABLE_STATIC_ASSERT_AT(63, offsetof(CModeGuildmasterPowerUpSpeed, Guards) == 0x84);
}
}
#endif
