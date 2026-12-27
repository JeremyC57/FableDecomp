// NScript::CQ_MinionCampScript::CBriarRose::CBriarRose(CQ_MinionCampScript& parent, CScriptDataBase* data, const CScriptThing& me) -- Briar Rose's entity script in the minion-camp quest: entity-script base over the quest's interface and Me, then the scripted-thing handle, two empty script things, the speech timer, and the master data last
// Leaf: ??0CBriarRose@CQ_MinionCampScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9E930, length 143 bytes (ret 0Ch; factory 0x00D9E8B0 registered as
// "BriarRose", vtable 0x012D6D0C).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, CBaseObject::CBaseObject @ 0x0099A380 (the
// handle's base), CBaseClass::CBaseClass @ 0x0099A2D0 (each CScriptThing's base), the timer service's virtual slot 87
// (+0x15c) through the global 0x0143E8F8.
// Layout = Ego_r.pdb CBriarRose (the 80-byte one): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
// PMasterData +0x18, seh_me (CScriptGameResourceObjectScriptedThingBase) +0x1c, MyDestination +0x2c, Target +0x38,
// NumHitsBetweenForcePushes +0x44 (left uninitialised), SpeechTimer +0x48, IsPlayingChantAnim +0x4c (left
// uninitialised).
// Shape: the landed CVtable_012efee8 constructor (0x00EB2000) pattern: Game (= the quest's Game, +0x40) is the base
// constructor's first argument and a plain initialiser stored before the base vtable; ParentClass is a plain
// initialiser stored before this class's vtable; the member objects follow (their zero words share ebx); the
// timer's constructor calls the service; PMasterData is a body assignment stored last.
// Naming wave 35: identity reg 00d9e656 "BriarRose" in 00d9e5e0; Alloc 00d9e8b0; vtable 012d6d0c; called by the Alloc after operator new; PDB ??0CBriarRose@CQ_MinionCampScript@NScript@@; refs(call)=Alloc; was under-qualified CBriarRose::CBriarRose (wave3/labels_alloc.tsv); PDB ??0CBriarRose@CQ_MinionCampScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z in Ego_r.pdb / FableWin.pdb.
//   Was `??0CBriarRose@@QAE@PAUCScriptOwner@@PAXABVCScriptThing@@@Z`: the parent stand-in CScriptOwner is the PDB outer NScript::CQ_MinionCampScript and the class is nested in it with the PDB
//   parameter types (the parent by reference, as the PDB spells it; same pointer ABI); same bytes.
// Model: engine/CQ_MinionCampScript.h (its switch _CBRIARROSE_CTOR declares this constructor); every class is the shared one.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CBRIARROSE_CTOR
#include "engine/CQ_MinionCampScript.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
// Retail expands these at this row's sites: defined inline after the headers.
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
NScript::CQ_MinionCampScript::CBriarRose::CBriarRose(CQ_MinionCampScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
