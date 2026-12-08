// NScript::CQ_BanditCampBossBattleScript::OpenGate(float delay, CCharString gate) -- the spawned gate thread: pause the script for `delay`
//   seconds, then open the door with script name `gate`
// Leaf: ?OpenGate@CQ_BanditCampBossBattleScript@NScript@@QAEXMVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D0EBC0, 139 bytes, thiscall `ret 8` (float, CCharString by value, destroyed by the callee).
// Identity: Ego_r.pdb + FableWin.pdb ?OpenGate@CQ_BanditCampBossBattleScript@NScript@@QAEXMVCCharString@@@Z (tier 1b: bound by landed callers;
//   the spawned-thread target of "ParentClass.OpenGate" in the CGate2Guard1 entity, engine/CQ_BanditCampBossBattleScript.h).
// Callees: CGameScriptInterface Pause (slot 376) / GetThingWithScriptName (slot 72) / OpenDoor (slot 425) through Game +0x40; the CScriptThing
//   temporary's destructor expanded inline (CScriptThing vtable 0x01238C8C, the PImp count block released, ~CBaseClass 0x0099A2E0); operator delete
//   0x00BFE9BC; ~CCharString 0x0099EAE0 (the by-value parameter).
// Model: engine/CQ_BanditCampBossBattleScript.h (FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GATE2GUARD1 declares OpenGate out of class);
//   engine/CScriptThing.h FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31 (the inline ~CScriptThing retail expands here).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_GATE2GUARD1
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_BanditCampBossBattleScript::OpenGate(float delay, CCharString gate)
{
    Game->Pause(delay);
    Game->OpenDoor(Game->GetThingWithScriptName(gate));
}