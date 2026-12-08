#ifndef FABLE_ENGINE_CTIMER_H
#define FABLE_ENGINE_CTIMER_H
// Retail model (hand-written 2026-10-29, wave 1 class-model migration): a 4-byte non-polymorphic handle (Ego_r.pdb CTimer
// {long TimerIndex}; ??1CTimer@@QAE@XZ is non-virtual). Ctor 0x00CD4450 = TimerIndex = interface slot 87 RegisterTimer();
// dtor 0x00CD4470 = interface slot 88 DeregisterTimer(TimerIndex) (both through the global interface pointer 0x0143E8F8).
// The operators are the Ego_r.pdb set; retail expands operator= inline (slot 89 SetTimer): a row that needs the inline body
// defines it out of class after the include.
// Wave 8 (family TIMER, 185 rows): rows whose retail expands the ctor (RegisterTimer), the dtor (DeregisterTimer),
// GetTime (GetTimer) or operator= (SetTimer) define exactly those inline after the include; the invented setters
// SetTime / Set are this operator= (Ego_r.pdb ??4CTimer@@QAEAAV0@J@Z; no SetTime / Set in either PDB).
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CTimer.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"

#ifdef FABLE_RETAIL_BREAK_SIEGE_TIMER_PASS29
class CGameScriptInterfaceBase;
extern CGameScriptInterfaceBase* pDSTGame; // Ego_r and FableWin S_PUB32; native pointer 0143e8f8.
#endif

#ifdef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;
#endif

class CTimer {
public:
    CTimer();                                                            // 0x00CD4450
#ifdef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
    ~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }                     // 0x00CD4470
#else
    ~CTimer();                                                           // 0x00CD4470
#endif
    CTimer& operator=(long);
    bool operator==(long) const;
    bool operator!=(long) const;
    bool operator<(long) const;
    bool operator>(long) const;
    bool operator<=(long) const;
    bool operator>=(long) const;
    long GetTime() const;
    long GetIndex() const;
    void Pause();
    void Unpause();
#ifdef FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
private:
#endif
    long TimerIndex;                                                     // +0x00
};
FABLE_STATIC_ASSERT_AT(36, sizeof(CTimer) == 0x4);
#ifdef FABLE_RETAIL_CTIMER_FORCEINLINE_SET_GET
// Retail opt-in (AUTH12 2026-11-22, first user 0x00CF4EC0 CFanMarker::Main): operator= (slot 89 SetTimer) and GetTime (slot 90
// GetTimer) expanded at every site, forced (plain inline leaves 21 ??4CTimer calls in that 6 KB Main; retail calls neither).
// The same two bodies 98 landed rows define row-locally with FABLE_FORCEINLINE (wave 8 contract above); this is the shared-header
// home the 2026-11-21 advisor ruling (a) asks for. Add-only: the default path is unchanged.
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;                               // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#endif

#ifdef FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "fable_compiler.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;

inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) {}
#ifndef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#endif
// Inline-budget: both original assignments expand the SetTimer call in the farmer.
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) {
    pDSTGame->SetTimer(TimerIndex, time);
    return *this;
}
#ifdef FABLE_RETAIL_BANDIT_FORGER_TIMER_PASS31
// Inline-budget: the timer comparison in CBanditForger::Main expands the virtual GetTimer call at 00D0C6EE.
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline bool CTimer::operator<=(long seconds) const { return GetTime() <= seconds; }
#else
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#endif
#endif

#endif // FABLE_RETAIL_NSCRIPT
#ifdef FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline CTimer& CTimer::operator=(long time)
{
    pDSTGame->SetTimer(TimerIndex, time);
    return *this;
}
#endif
#ifdef FABLE_RETAIL_SCYTHE_INFO_PASS30
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline bool CTimer::operator==(long seconds) const { return GetTime() == seconds; }
#endif
#ifdef FABLE_RETAIL_HERO_SOULS_ARENA_TIMER_CTOR_PASS31
// The original timer uses interface slot 87 in this quest allocation; its destructor is a separate call.
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
#endif
#ifdef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
// Row 0x00DA71E0 CQ_MinionClifftopChaseScript::GuardChatter: the guard-comment timer expands RegisterTimer (slot 87),
// DeregisterTimer (slot 88), SetTimer (slot 89) and GetTimer (slot 90) inline; operator== compares GetTime.
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline CTimer::CTimer() { TimerIndex=pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long value) { pDSTGame->SetTimer(TimerIndex,value); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline bool CTimer::operator==(long value) const { return GetTime()==value; }
#endif
#endif // FABLE_ENGINE_CTIMER_H
