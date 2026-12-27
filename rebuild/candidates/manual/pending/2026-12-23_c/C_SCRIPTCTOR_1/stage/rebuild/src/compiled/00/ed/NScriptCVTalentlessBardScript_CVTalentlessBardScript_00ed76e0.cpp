// NScript::CV_TalentlessBardScript::CV_TalentlessBardScript(CScriptDataBase*, CGameScriptInterfaceBase&) -- construct bard script state, strings and timers
// Leaf: ??0CV_TalentlessBardScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Naming wave 16 (c673): the PDB parameter pair (CScriptDataBase*, CGameScriptInterfaceBase&) replaces the landed (CScriptDataBase*, CGameScriptInterface*); the user ~CV_TalentlessBardScript the landed model declared is
//   dropped (retail's 0x00EDAD10 is the implicit destructor, chunk c673);
//   name-only (both are one pushed pointer: the bytes are unchanged).
// Retail0x00ED76E0,164 bytes. Historical grade count uncertain: reserve5, leaving at most5 new grades.
// CScriptBase ctor00CB8110; CBaseClass ctor0099A2D0 (RTTI1231710); CScriptThing vtable1238C8C.
// Shared CScriptThing is12 bytes; this native constructor view preserves its PImp member.
// Donor script base84 bytes is64 in retail; SongItems16->12 and SongThingAvailable20->12 explain total260->228.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CV_TALENTLESSBARDSCRIPT
#define FABLE_RETAIL_CV_TALENTLESSBARDSCRIPT_MEMBERS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
extern CGameScriptInterfaceBase* pDSTGame;               // 0x0143E8F8
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#include "engine/CV_TalentlessBardScript.h"
inline CScriptThing::CScriptThing() { }

NScript::CV_TalentlessBardScript::CV_TalentlessBardScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
