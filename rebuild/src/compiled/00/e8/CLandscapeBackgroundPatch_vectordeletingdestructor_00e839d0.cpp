// NScript::CV_FisticuffsClubScript::CFisticuffsMember::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (calls the implicit destructor 0x00E839F0), then free the object when bit 0 is set
// Leaf: ??_GCFisticuffsMember@CV_FisticuffsClubScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E839D0.
// Name: slot 0 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_FisticuffsClubScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_ALLOC_INCLASS
#define FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_FisticuffsClubScript.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CEntityScriptBase* EmitScript(CGameScriptInterfaceBase& game, const CScriptThing& me)
{
    return new NScript::CV_FisticuffsClubScript::CFisticuffsMember(game, me, 0);
}
}
