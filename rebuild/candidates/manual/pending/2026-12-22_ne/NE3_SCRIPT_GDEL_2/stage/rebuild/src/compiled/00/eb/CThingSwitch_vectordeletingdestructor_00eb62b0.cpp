// NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the object when bit 0 is set
// Leaf: ??_GCMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB62B0.
// Identity: slot 0 of the class table 0x012EFA0C that the landed constructor 0x00EAED90 stores; the PDB name sets list the spelling.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_SHERIFFS_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }

namespace {
// Fidelity: scaffolding, not retail -- makes the unit emit the vftable and with it the deleting destructor. File-local; never called.
void* EmitScript(CGameScriptInterfaceBase& game, const CScriptThing& me)
{
    return new NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff(game, me, 0);
}
}
