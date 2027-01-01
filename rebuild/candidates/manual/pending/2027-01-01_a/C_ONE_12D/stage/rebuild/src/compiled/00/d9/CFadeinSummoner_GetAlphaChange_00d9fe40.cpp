// NScript::CQ_MinionCampScript::CFadeinSummoner::GetAlphaChange() -- the alpha step of one frame: the time left of the chant times AlphaGradient plus 0.12, a flat 0.02 after the chant, 0 when the script terminates
// Leaf: ?GetAlphaChange@CFadeinSummoner@CQ_MinionCampScript@NScript@@AAEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9FE40, 112 bytes. Caller: CFadeinSummoner::PhaseMe 0x00D9FD80.
// Name: Ego_r.pdb and FableWin.pdb, private.
// Callees: slot 90 of the interface 0x0143E8F8 (GetTimer, twice), CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30. Constants: 0.0f 0x0122DEDC, 0.02f 0x012C26F8, 0.12f 0x012C26FC.
// Shape: with if / else in both arms the shared `return 0.0f` stays in the arm of the finished timer; an early return without else moves it.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CFADEINSUMMONER
#include "engine/CQ_MinionCampScript.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }

float NScript::CQ_MinionCampScript::CFadeinSummoner::GetAlphaChange()
{
    if (ParentClass.ChantTimer.GetTime() <= 0) {
        if (IsActiveThreadTerminating())
            return 0.0f;
        else
            return 0.02f;
    } else {
        if (IsActiveThreadTerminating())
            return 0.0f;
        else
            return AlphaGradient * ParentClass.ChantTimer.GetTime() + 0.12f;
    }
}
