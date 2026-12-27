#ifndef FABLE_ENGINE_CWILLBUTTONHELPERTIMER_H
#define FABLE_ENGINE_CWILLBUTTONHELPERTIMER_H
#include "engine/CIntelligentPointer.h"
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
class CThing;
// Layout: original Ego_r complete TPI2ed53; native008edff0 initializes all
// thirteen members in order; retail12-byte vector yields object size34.
class CWillButtonHelperTimer {
public:
    enum EButtonHeldState { BEING_HELD_DOWN,JUST_RELEASED_DELAYED,JUST_RELEASED,RELEASED };
    CWillButtonHelperTimer(EHeroAbility,CThing&);
#ifndef FABLE_RETAIL_CWILLBUTTONHELPERTIMER_IMPLICIT_DTOR   // opt-in (row 0x0078F5A0): both PDBs mark the destructor as the compiler's
    ~CWillButtonHelperTimer();
#endif
    void FrameUpdate();
#ifdef FABLE_RETAIL_CWILLBUTTONHELPERTIMER_STATE_INLINE
    // Retail opt-in (chunk H40i, row 0x0078FD60 CTCDivineWrath::FrameUpdate): FableWin.pdb 0x02682420
    // ?GetCurrentButtonHeldState@CWillButtonHelperTimer@@QBE?AW4EButtonHeldState@1@XZ, inline in Ego_r (no copy) and retail:
    // 0x0078FD91 reads CurrentState (+0x14 of the timer at CTCDivineWrath +0x1C) in place.
    EButtonHeldState GetCurrentButtonHeldState() const { return CurrentState; }
#else
    EButtonHeldState GetCurrentButtonHeldState() const;
#endif
#ifdef FABLE_RETAIL_CWILLBUTTONHELPERTIMER_SETSTATE_INLINE
    // Retail opt-in (w22 agent2027, row 0x007C6E50 CTCTurncoatSpell::FrameUpdate): FableWin.pdb 0x0271B8C0
    // ?SetCurrentButtonHeldState@CWillButtonHelperTimer@@QAEXW4EButtonHeldState@1@@Z (the debug COMDAT emitted right after
    // ?FrameUpdate@CTCTurncoatSpell@@UAEXXZ 0x0271A3A0), no Ego_r.pdb / Fable.exe copy: inline in retail, which stores the state in
    // place (`mov dword ptr [esi+20h],1`, CurrentState +0x14 of the timer at CTCTurncoatSpell +0x0C, 0x007C6E91 / 0x007C7528).
    void SetCurrentButtonHeldState(EButtonHeldState state) { CurrentState = state; }
#else
    void SetCurrentButtonHeldState(EButtonHeldState);
#endif
    long GetButtonHeldDownForTime() const;
    float GetButtonHeldDownForTimeInSecs() const;
    long GetButtonHeldDownForTimeClamped() const;
    long GetButtonHeldDownForTimeClampedInSecs() const;
    long GetWillAccumulatedLevel() const;
    float GetWillAccumulatedLevelPercentage() const;
    bool GetWillIncrementedFlag() const;
    void SetUpdateAccumulatedLevel(bool);
    void ForceToNextLevel();
#ifdef FABLE_RETAIL_CWILLBUTTONHELPERTIMER_SETAICASTING
    // chunk 770 (row 0x0079F960 CTCWillLightning::SetAICasting): inline in retail (FableWin.pdb's debug build has
    // ?SetAICasting@CWillButtonHelperTimer@@QAEXXZ out of line; Ego_r.pdb and retail have no copy, the caller stores the flag).
    void SetAICasting() { IsAICasting = true; }
#else
    void SetAICasting();
#endif
    void SetAICasting(long);
#ifdef FABLE_RETAIL_CWILLBUTTONHELPERTIMER_AI_INLINE
    // Opt-in (MC2_WL_1, row 0x007A2640 CTCWillLightning::FrameUpdate): FableWin.pdb ?SetAIHoldingDown@CWillButtonHelperTimer@@QAEX_N@Z and
    // ?QIsAICasting@CWillButtonHelperTimer@@QBE_NXZ (FableWin 0x026B7520 / 0x026B7540, called from ?FrameUpdate@CTCWillLightning@@UAEXXZ 0x026B66D0); no Ego_r.pdb /
    // Fable.exe copy: inline in retail, which tests IsAICasting (+0x2e of the timer at CTCWillLightning +0x2c) and stores IsAIHoldingDown
    // in place (0x007A26DF `mov al,[esi+5Ah]`, 0x007A26EB `mov byte ptr [esi+5Bh],0`).
    void SetAIHoldingDown(bool holding) { IsAIHoldingDown = holding; }
    bool QIsAIHoldingDown() const;
    bool QIsAICasting() const { return IsAICasting; }
#else
    void SetAIHoldingDown(bool);
    bool QIsAIHoldingDown() const;
    bool QIsAICasting() const;
#endif
private:
    long ButtonHeldDownTimer;
    long WillAccumulatedLevel;
    CIntelligentPointer<CThing> PCreature;
    EHeroAbility MyAbility;
    EButtonHeldState CurrentState;
    std::vector<float> WillPowerUpAccumulatedTimings;
    float MaxNumberLevels;
    float CurMaxLevels;
    bool WillIncrementedFlag;
    bool UpdateAccLevel;
    bool IsAICasting;
    bool IsAIHoldingDown;
    long LevelToCast;
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CWillButtonHelperTimer)==0x34);   // pinned at its old line (MC2_WL_1)
#ifdef FABLE_RETAIL_CWILLBUTTONHELPERTIMER_GET_ACCUMULATED_LEVEL_PASS26
// Both PDBs name this accessor. The checked copy reads WillAccumulatedLevel at +4.
inline long CWillButtonHelperTimer::GetWillAccumulatedLevel() const {
    return WillAccumulatedLevel;
}
#endif
#endif
