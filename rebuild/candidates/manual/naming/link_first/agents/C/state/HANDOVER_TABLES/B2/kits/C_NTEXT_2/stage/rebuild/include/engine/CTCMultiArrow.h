#ifndef FABLE_ENGINE_CTCMULTIARROW_H
#define FABLE_ENGINE_CTCMULTIARROW_H
// CTCMultiArrow (new shared header, chunk 1004, row 0x005CA68E CTCInventoryWeapons::SetupActiveWeaponsOnCarrier): the multi-arrow
// spell component over FABLE_RETAIL_CTCBASE. Ego_r.pdb members (struct_layouts_egor.tsv, sizeof 0x4C): PDef +0x0C
// (CDefPointer<const CSpecialAbilitiesMultiArrowDef>), NumberOfShots +0x10, NumberInVolley +0x14 .. CutSceneCancelled +0x48; only the
// first two are laid out (PDef opaque), the rest are not modelled. FableWin.pdb ?GetShotsRemaining@CTCMultiArrow@@QBEHXZ is inline in
// retail (`cmp dword ptr [edi+10h],ebx ; jle`, 0x005CAC43). StatGetInterfaceType: TCI_MULTI_ARROW (136; `mov edi,88h`, 0x005CA730).
// Out-of-line methods (Ego_r.pdb + FableWin.pdb spellings): ?ApplyEffectOnWeapon@CTCMultiArrow@@QAEXPAVCThing@@@Z (retail 0x007CC060)
// and ?RemoveEffectOnWeapon@CTCMultiArrow@@QAEXPAVCThing@@@Z (0x007CC120). Declarations only.
#ifdef FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
// agentFAM05 (2026-11-11): the member types of the retail layout block below.
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#endif // FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CThing;
#ifdef FABLE_RETAIL_CTCMULTIARROW_INIT
#include "engine/CDefPointer.h"
class CSpecialAbilitiesMultiArrowDef;
#endif
class CTCMultiArrow : public CTCBase {
public:
#ifdef FABLE_RETAIL_CTCMULTIARROW_CANCELMOVE
    // Opt-in (PLAN7 Q2, row 0x007CBEE0): Ego_r.pdb / FableWin.pdb ?CancelMove@CTCMultiArrow@@QAEXXZ (public, non-virtual; retail
    // 0x007CBEE0 forwards to CThing::RemoveTC with 88h on ParentThing). Declaration only: no layout change.
    void CancelMove();                                       // 0x007CBEE0
#endif
#ifdef FABLE_RETAIL_MISSILE_COMPONENT_LIFETIMES_PASS31
    // Matching CThing-reference constructors in Ego_r and FableWin.
    CTCMultiArrow(CThing&);
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_MULTI_ARROW; }
    void ApplyEffectOnWeapon(CThing* weapon);                // 0x007CC060
    void RemoveEffectOnWeapon(CThing* weapon);               // 0x007CC120
    int GetShotsRemaining() const { return NumberOfShots; }
#ifdef FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
    int GetNumberInVolley() const { return NumberInVolley; }
#endif
    // Public as the other partial retail models (CTCHero): the layout is asserted below.
#ifdef FABLE_RETAIL_CTCMULTIARROW_INIT
    // Opt-in (row 0x007CC4D0; needs _VSLOTS3): PDef in its Ego_r.pdb type and ?Init@CTCMultiArrow@@QAEXXZ of all three PDBs. No layout change.
    void Init();                                             // 0x007CC4D0
    CDefPointer<const CSpecialAbilitiesMultiArrowDef> PDef;  // +0x0C
#else
    unsigned char PDef[4];                                   // +0x0C CDefPointer<const CSpecialAbilitiesMultiArrowDef>
#endif
    long NumberOfShots;                                      // +0x10
#ifdef FABLE_RETAIL_CTCMULTIARROW_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x007CC980
public:
#endif
#ifdef FABLE_RETAIL_CTCMULTIARROW_VSLOTS2
// agentFAM04 (2026-11-11): retail virtuals and the non-virtual they call (Ego_r.pdb / FableWin.pdb spellings; TLC vtable slots aligned with the Xbox 360 Test PDB order). Declarations only (no layout change).
public:
    virtual void OnRemove();                                             // slot 2, 0x007CC480 (tail call to FinalCleanup)
    virtual void OnKill();                                               // slot 14, 0x007CC470 (tail call to FinalCleanup)
protected:
    void FinalCleanup();                                                 // 0x007CC410 ?FinalCleanup@CTCMultiArrow@@IAEXXZ
public:
#endif // FABLE_RETAIL_CTCMULTIARROW_VSLOTS2
#ifdef FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
// agentFAM05 (2026-11-11): retail FrameUpdate (slot 9; agentFAM03 proof, re-verified by agentFAM05), the protected CreateAmmoEffect it tail-calls
// (Ego_r.pdb ?CreateAmmoEffect@CTCMultiArrow@@IAEXXZ, 0x007CC2B0) and the members after NumberOfShots (Ego_r.pdb names; retail
// offsets: the STLport vector is 12 bytes, so BowEffect is +0x3C and CutSceneCancelled +0x44, `mov al,[ecx+44h]` at 0x007CC497).
public:
    virtual void FrameUpdate();                              // slot 9, 0x007CC490
protected:
    void CreateAmmoEffect();                                 // 0x007CC2B0
public:
    long NumberInVolley;                                     // +0x14
    long NumOfVolleys;                                       // +0x18
    long SpellLevel;                                         // +0x1c
    bool RemovedEffect;                                      // +0x20
    long CreateAmmoEffectCount;                              // +0x24
    long CreateAmmoEffectDelay;                              // +0x28
    long CreateAmmoEffectTimer;                              // +0x2c
    std::vector<CIntelligentPointer<CThing> > AmmoEffects;   // +0x30
    CIntelligentPointer<CThing> BowEffect;                   // +0x3c
    bool CutSceneCancelled;                                  // +0x44
#endif // FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
#ifdef FABLE_RETAIL_CTCMULTIARROW_RELEASESHOT
// chunkQ29 (2026-11-12): Ego_r.pdb ?ReleaseShot@CTCMultiArrow@@QAEXXZ (retail 0x007CC710). Declaration only.
public:
    void ReleaseShot();                                      // 0x007CC710
#endif // FABLE_RETAIL_CTCMULTIARROW_RELEASESHOT
};
FABLE_STATIC_ASSERT_AT(74, offsetof(CTCMultiArrow, NumberOfShots) == 0x10);
#endif // FABLE_ENGINE_CTCMULTIARROW_H
