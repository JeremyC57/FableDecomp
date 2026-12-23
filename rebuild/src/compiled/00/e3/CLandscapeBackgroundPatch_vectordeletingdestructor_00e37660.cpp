// NScript::CV_ArcheryCompetitionScript::`scalar deleting destructor'(unsigned int flags) -- calls the implicit destructor 0x00E37680, then frees the object when bit 0 is set
// Leaf: ??_GCV_ArcheryCompetitionScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E37660.
// Name: slot 0 of the script class table (FableWin); the class body is the shared engine/CV_ArcheryCompetitionScript.h (C_SCRIPTNAMES_1).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CV_ArcheryCompetitionScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }   // expanded in 0x00E37680, as in its landed row

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CScriptBase* EmitScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CV_ArcheryCompetitionScript(data, game, 0);
}
}
