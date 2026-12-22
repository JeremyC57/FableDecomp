// NScript::CQ_HeroSoulsNostroScript::CSUMMONED_CREATURE::OnPredicateFail() -- a summoned undead died: one fewer alive for the Nostro script, and if Nostro's vulnerability timer is below the def threshold it gets the def bonus time added
// Leaf: ?OnPredicateFail@CSUMMONED_CREATURE@CQ_HeroSoulsNostroScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D89160, length 107 bytes (+5 int3 padding).
// Which CSUMMONED_CREATURE: the PDB has two (CQ_ArenaScript's and CQ_HeroSoulsNostroScript's); the counter at
// ParentClass+0x50 and the CTimer at +0x54 are CQ_HeroSoulsNostroScript::UndeadAlive / NostroVulnerableTimer
// (PDB 100 / 104, retail 0x14 lower like the other Hero Souls scripts); the arena script has CCharString tags there.
// Callees: the global CGameScriptInterface @ 0x0143E8F8, slots 90 GetTimer(long) (+0x168, twice) and 89
// SetTimer(long, long) (+0x164). Data: the script def @ 0x0143E90C, threshold +0xC88 and bonus +0xC8C.
// Shape: CTimer's inline GetTime/SetTime accessors forward the TimerIndex to the global interface; the def global
// is read through an inline accessor GetScriptDef(), so VC evaluates it (edi) BEFORE each GetTimer call and reads
// the field after it (a plain `pGlobalScriptDef->Field` loads the pointer after the call); `this->ParentClass` is re-read
// for every access.
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
// Identity: slot 5 of the class table 0x012D4F34, which the class's own Alloc 0x00D890A0 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)

// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: NostroVulnerableTimerThreshold -> HS_TimePerUndeadKilled (+0xc88), NostroVulnerableTimerBonus -> HS_MaxTimeNostroExposed (+0xc8c).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
inline const CScriptDef* GetScriptDef() { return pGlobalScriptDef.Get(); }

// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }

#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

namespace NScript {

class CQ_SunnyvaleMasterData;

class CQ_HeroSoulsNostroScript { public:
    unsigned char _pad[0x50];
    long          UndeadAlive;                         // +0x50
    CTimer        NostroVulnerableTimer;               // +0x54

    class CSUMMONED_CREATURE {
    public:
        CGameScriptInterface*     Game;                // +0x04
        CScriptThing              Me;                  // +0x08
        CQ_HeroSoulsNostroScript* ParentClass;         // +0x14
        CQ_SunnyvaleMasterData*   PMasterData;         // +0x18
    private:
        virtual void OnPredicateFail();
    };
};

void CQ_HeroSoulsNostroScript::CSUMMONED_CREATURE::OnPredicateFail()
{
    --ParentClass->UndeadAlive;
    if (ParentClass->NostroVulnerableTimer.GetTime() < GetScriptDef()->HS_TimePerUndeadKilled)
        ParentClass->NostroVulnerableTimer = ParentClass->NostroVulnerableTimer.GetTime() + GetScriptDef()->HS_MaxTimeNostroExposed;
}

} // namespace NScript