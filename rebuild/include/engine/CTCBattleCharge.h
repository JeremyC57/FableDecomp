#ifndef FABLE_ENGINE_CTCBATTLECHARGE_H
#define FABLE_ENGINE_CTCBATTLECHARGE_H
// CTCBattleCharge (new, chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): the hero's battle-charge
// component (TCI_BATTLE_CHARGE 168). Ego_r.pdb (struct_layouts_egor.tsv, 152 bytes there): PTarget CIntelligentPointer<CThing> +0x0C
// (12 bytes there, 8 in retail: every later member -4), PDef +0x14, PositionStartedFrom +0x18, ..., IsZTargetting (bool, 140 there;
// retail +0x88: the row tests `[eax+88h]` then compares `PTarget.GetPItem()` at +0x0C with the targeted thing). Only those two are
// modelled; the rest is opaque. Retail sizeof 0x94 (152 - 4 - 16: the one pointer and the PeopleHit vector, 16 -> 12).
// Needs FABLE_RETAIL_CTCBASE and FABLE_RETAIL_CINTELLIGENTPOINTER.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ETCInterfaceType.h"
class CThing;
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_STARTUP_PASS24
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
class CSpecialAbilitiesBattleChargeDef;
#endif
#pragma pack(push, 1)
class CTCBattleCharge : public CTCBase {
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_BATTLE_CHARGE; }
    // PLACEHOLDER accessor names (no PDB on disk lists a getter; the row reads the members as inline tests):
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_HIGHLIGHT_NAMES
    // Retail opt-in (Codex pass22): both PDB records and donor Draw calls. Pointer return is not a handle reference.
    CThing* GetPTarget() const { return PTarget.Get(); }
    bool IsBattleChargeZTargetting() const { return IsZTargetting; }
#else
    const CIntelligentPointer<CThing>& GetPTarget() const { return PTarget; }
    bool GetIsZTargetting() const { return IsZTargetting; }
#endif
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_SETPTARGET
    // Opt-in (row 0x007A7150): Ego_r.pdb and FableWin.pdb ?SetPTarget@CTCBattleCharge@@QAEXPAVCThing@@_N@Z. Declaration only, no layout change.
public:
    void SetPTarget(CThing* target, bool isZTargetting);
#endif
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_CAST_SETTERS
    // Opt-in (row 0x008CD5A0): members of FableWin.pdb that retail expands there. Needs FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN and _COPY. No layout change.
public:
    void SetDistanceToDash(float distance) { DashDistance = distance; }
    void SetAICasting(long level) { SpellLevel = level; }
    void SetPItemRemoved(CIntelligentPointer<CThing> item) { PItemRemoved = item; }
#endif
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_SETTHINGCOLLISIONPTR
    // BEH17 add-only (BEH16 HEADER_REQUESTS 2, granted rsM): FableWin.pdb ?SetThingCollisionPtr@CTCBattleCharge@@QAEXPAVCThing@@@Z
    // (one PDB set), retail 0x004CC000; stores CollidedThing (+0x24, needs _STARTUP_PASS24 + _CREATEHIT_PASS27 to define it).
    void SetThingCollisionPtr(CThing* thing);
#endif
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_VSLOTS
// agentFAM04 (2026-11-11): retail virtuals and the private cleanup they share (Ego_r.pdb / FableWin.pdb spellings;
// TLC vtable slots aligned with the Xbox 360 Test PDB order). Declarations only (no layout change).
    virtual bool HasFrameUpdate() const;                                 // slot 8, 0x007A92B0
    virtual void OnKill();                                               // slot 14, 0x007A7BD0 (tail call to FinalCleanup)
private:
    void FinalCleanup();                                                 // 0x007A75F0 ?FinalCleanup@CTCBattleCharge@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCBATTLECHARGE_VSLOTS
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_ONREMOVE
// PLAN4 P4A_R11B4H (ruling F1-H2, an override of the existing CTCBase slot 2; no new slot): Ego_r.pdb + FableWin.pdb declare a public virtual
// OnRemove in CTCBattleCharge; retail vftable 0x0126CBFC slot 2 = 0x007A7BE0 (tail call to FinalCleanup 0x007A75F0). Declaration only (no layout change).
public:
    virtual void OnRemove();                                         // slot 2, 0x007A7BE0
public:
#endif // FABLE_RETAIL_CTCBATTLECHARGE_ONREMOVE
private:
    CIntelligentPointer<CThing> PTarget;                                 // +0x0c
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_STARTUP_PASS24
    // Ego_d complete class and native reads at 0x007A7724–0x007A7755.
#ifdef FABLE_TEST_BATTLE_CHARGE_ACCESS
    friend struct ChargeTestAccess;
#endif
    void CreateStartUpEffect();
    CDefPointer<const CSpecialAbilitiesBattleChargeDef> PDef;             // +0x14
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_CREATEHIT_PASS27
    void CreateHitEffect();
    C3DVector PositionStartedFrom;
    CIntelligentPointer<CThing> CollidedThing;
    bool StartedMoving;
    bool JustReleased;
#else
    unsigned char _unmodelled_0x18[0x2E - 0x18];
#endif
    bool DirectionOverride;                                              // +0x2E
    C3DVector DirectionOverrideVector;                                   // +0x2F
#ifdef FABLE_RETAIL_BATTLE_CHARGE_RUSH_PASS29
    unsigned char _pad3b;
    float DashDistance;
    void RushForwards();
    void SetupFacingDirection(C3DVector&);
    void FinishMove(CThingCreatureBase&,bool);
#else
    unsigned char _unmodelled_0x3B[0x40 - 0x3B];
#endif
    long SpellLevel;                                                     // +0x40
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_CREATEHIT_PASS27
    CIntelligentPointer<CThing> PItemRemoved;
    float RadiusOfEffect;
#else
    unsigned char _unmodelled_0x44[0x50 - 0x44];
#endif
    CIntelligentPointer<CThing> ShieldEffect;                             // +0x50
    CIntelligentPointer<CThing> LeftFeetEffect;                           // +0x58
    CIntelligentPointer<CThing> RightFeetEffect;                          // +0x60
#ifdef FABLE_RETAIL_CTCBATTLECHARGE_CREATEHIT_PASS27
    long PoseDelay;
    bool StartPoseDelay;
    bool HitSomething;
    unsigned char _pad_0x6e[2];
    std::vector<CIntelligentPointer<CThing> > PeopleHit;
    C3DVector DisplacementVector;
#else
    unsigned char _unmodelled_0x68[0x88 - 0x68];
#endif
#else
    unsigned char _unmodelled_0x14[0x88 - 0x14];                         // +0x14 PDef .. PeopleHit (not modelled)
#endif
    bool IsZTargetting;                                                  // +0x88
#ifdef FABLE_RETAIL_BATTLE_CHARGE_RUSH_PASS29
    bool FakeCollideWithSomething;
    unsigned char _pad8a[2];
    long ChargeDelayFrameCount;
    bool CompletedExitModes;
    unsigned char _pad91[3];
#else
    unsigned char _unmodelled_0x89[0x94 - 0x89];
#endif                         // +0x89 .. +0x93
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(38, sizeof(CTCBattleCharge) == 0x94);
// IsZTargetting at +0x88: 0x0C + 8 (PTarget) + (0x88 - 0x14) (opaque run); private, so no offsetof assert (VC7.1 refuses it).
#endif
