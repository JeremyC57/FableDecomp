#ifndef FABLE_ENGINE_CTCNYMPH_H
#define FABLE_ENGINE_CTCNYMPH_H

#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CNymphDef.h"
#include "engine/CCardinalSpline.h"

class CThing;
class CThingCreatureBase;
#ifdef FABLE_RETAIL_CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP
class CTCTrapBase;
#endif

// Ego_r CTCNymph, 116 bytes with a debug array in FlightSpline. The
// retail spline's twelve-byte array moves the tail four bytes earlier.
class CTCNymph : public CTCBase {
public:
    CTCNymph(CThing& thing);
#ifdef FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
    void StopFlyingAround(long frames);
#endif
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_NYMPH; }
#ifdef FABLE_RETAIL_CTCNYMPH_LIFETIME
    // Opt-in (rows 0x004E3325 0x004E33BB 0x004E339F 0x004E3FEF 0x004E3386 0x004E338C 0x004E339C 0x004D617B 0x0080FD90): the factory, the class name and the overrides of the class table 0x01242AD4, by
    // Ego_r.pdb and FableWin.pdb. The destructor 0x004E33BB is the compiler's own (both PDBs), so it is not declared. No layout change.
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                 // 0x004E3FEF
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCNymph", -1); }   // 0x004D617B
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21 0x004E3386
    virtual CCharString GetClassTypeName() const;                        // slot 22 0x004E338C
    virtual void OnInitialActivate();                                    // slot 6 0x0080FD90
    virtual void FrameUpdate();                                          // slot 9 0x0080FAD0
    virtual bool HasFrameUpdate() const;                                 // slot 8 0x004E339C
#endif
#ifdef FABLE_RETAIL_CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP
    // Opt-in (kit C_SHOTTAB_1): public static, __fastcall, in Ego_r.pdb and FableWin.pdb.
    static void FABLE_FASTCALL MakeSummonedCreaturesImmuneToTrap(CTCTrapBase* trap);   // 0x0080F240
#endif
    CThingCreatureBase* GetTarget() const { return PTarget.Get(); }
    bool GetShouldSummon();
    bool IsDecentAttackRange(const C3DVector& pos) const;
    bool HasBeenHit() const { return BeenHit; }
    void SetIsReadyToSummon(bool ready) { ReadyToSummon = ready; }
    const CNymphDef& GetNymphDef() const { return *PDef; }
    void ClearReadyToAttackFlags();
#ifdef FABLE_RETAIL_CTCNYMPH_FLOATAROUND
    // Opt-in (account C, 2026-12-26, row 0x0091C3D0 CAIStateGroup_NymphFloatAround::Update): public members of both PDBs. Out of line in retail:
    // ?CheckIfCanAttack@CTCNymph@@QAEXJ@Z and ?StartFlyingAround@CTCNymph@@QAEXJ@Z. Expanded there: ?IsFlyingAround@CTCNymph@@QBE_NXZ,
    // ?IsReadyToAttack@CTCNymph@@QBE_NXZ, ?GetHasBeenInLimbo@CTCNymph@@QBE_NXZ and ?ClearTarget@CTCNymph@@QAEXXZ. No layout change.
    void CheckIfCanAttack(long frame);                                   // 0x0080F210
    void StartFlyingAround(long frames);                                 // 0x0080F5E0
#ifndef FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
    void StopFlyingAround(long frames);                                  // 0x0080F870
#endif
    bool IsFlyingAround() const { return FlyingAround; }
    bool IsReadyToAttack() const { return ReadyToAttack; }
    bool GetHasBeenInLimbo() const { return HasBeenInLimbo; }
#endif
#ifdef FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS
    // Opt-in (agent DEF72, 2026-12-09, row 0x0080F270): declarations only, no layout change, non-virtual. Ego_r.pdb + FableWin.pdb
    // ?PickNewTargetPos@CTCNymph@@IAEXXZ (0x0080F270) and ?GetRandomFlightHeight@CTCNymph@@IAEMXZ (0x0080F130), both protected.
protected:
    float GetRandomFlightHeight();                                       // 0x0080F130
    void PickNewTargetPos();                                             // 0x0080F270
#endif
private:
    CDefPointer<const CNymphDef> PDef;
    C3DVector PointToFlyAround;
    float EffectHeightOffset;
    C3DVector InitialPos;
    CCardinalSpline FlightSpline;
    bool FlyingAround;
    CIntelligentPointer<CThing> PEffect;
    CIntelligentPointer<CThing> POldEffect;
    unsigned long LastTargetTick;
    bool CanAttack;
    bool ReadyToAttack;
    bool ReadyToSummon;
    bool HasBeenInLimbo;
    bool HasSpline;
    bool BeenHit;
    long FadeCounter;
    long TotalFadeTime;
    CIntelligentPointer<CThingCreatureBase> PTarget;
};
FABLE_STATIC_ASSERT_AT(54, sizeof(CTCNymph) == 0x70);

#endif
